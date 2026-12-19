# @author Christian Checchetti (chris22checchetti@gmail.com)
# Defines a Python wrapper for ngspice C functions and manage defect simulation

import os
import re
import time
import ctypes
from pathlib import Path
import threading
import signal

# ======================================================================================================================
# NGSPICE PYTHON WRAPPER (according to the ngspice manual)
# ======================================================================================================================

# SendChar receives ngspice output directed to the console
# Arguments: (char* output_line, int output_id, void* user_data)
SendCharCallback = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_char_p, ctypes.c_int, ctypes.c_void_p)

# ControlledExit is called when ngspice encounters a fatal error
# Arguments: (int exit_status, bool immediate_unloading, bool quit_requested, int exit_code, void* user_data)
ControlledExitCallback = ctypes.CFUNCTYPE(ctypes.c_int, ctypes.c_int, ctypes.c_bool, ctypes.c_bool, ctypes.c_int, ctypes.c_void_p)

class SimulatorEngine:

    # Start of the line that the watchdog appends to the partial log of a simulation it stops. The campaign director
    # recognizes a time-out from it, so the watchdog stays the only judge of a time-out.
    TIMEOUT_MARKER = "[SIMULATOR ERROR]"

    # ngspice compatibility mode for each DUT dialect
    _NGBEHAVIOR = {"eldo": "hsa", "hspice": "hsa", "pspice": "ltpsa", "ltspice": "ltpsa", "kicad": "ki"}

    _ngspice = None                                     # Shared dynamic library
    _out_log = []                                       # Output buffer to save simulation results
    _tmp_log_file = None
    _timeout_limit : int
    _sendchar_callback = None
    _exit_callback = None

    def __init__(self, lib_path : Path | str, tmp_log_file : Path | str, timeout):
        print("\n[SimulatorEngine] Simulator initialization...")
        self._tmp_log_file = tmp_log_file
        # One buffer per engine: a list defined on the class would be shared by every engine of the process
        self._out_log = []
        # True once ngspice has asked for a controlled exit: its state is then unreliable and the process that hosts
        # it should not run other simulations
        self.fatal_exit = False
        # Wall-clock duration of the last simulation, in seconds (circuit loading included)
        self.last_duration = None
        # The watchdog and the end of the simulation exclude each other: a simulation either completes or times out
        self._watchdog_lock = threading.Lock()
        self._simulation_finished = False
        try:
            self._ngspice = ctypes.CDLL(str(lib_path))
        except OSError as e:
            raise ImportError(f"[SimulatorEngine] Failed to load ngspice dynamic shared library: {e}")

        if timeout is None:
            raise ValueError(f"[SimulatorEngine] No timeout value has been provided")
        self._timeout_limit = timeout

        # ngspice C API configuration
        self._setup_c_api()

        # callback functions registration
        self._sendchar_callback = SendCharCallback(self._sendchar_handler)
        self._exit_callback = ControlledExitCallback(self._exit_handler)

        # Simulator initialization
        self._initialize()
        print("[SimulatorEngine] Simulator is ready")





    def _setup_c_api(self):
        # Define arguments type and return type for libngspice functions

        # ngSpice_Init is used to initialize ngspice
        # ngSpice_Init(SendChar*, SendStat*, ControlledExit*, SendData*, RespondToShared*, BGThreadRunning*, void*)
        self._ngspice.ngSpice_Init.argtypes = [
            SendCharCallback,                           # printf callback
            ctypes.c_void_p,                            # stat callback (null if unused)
            ControlledExitCallback,                     # exit callback
            ctypes.c_void_p,                            # data callback (null if unused)
            ctypes.c_void_p,                            # thread callback (null if unused)
            ctypes.c_void_p,                            # background running callback (null if unused)
            ctypes.c_void_p                             # user data pointer
        ]
        self._ngspice.ngSpice_Init.restype = ctypes.c_int

        # Send commands to the interactive interpreter
        # ngSpice_Command(char* command)
        self._ngspice.ngSpice_Command.argtypes = [ctypes.c_char_p]
        self._ngspice.ngSpice_Command.restype = ctypes.c_int

        # Netlist in-memory loading
        # ngSpice_Circ(char** circuit_lines)
        self._ngspice.ngSpice_Circ.argtypes = [ctypes.POINTER(ctypes.c_char_p)]
        self._ngspice.ngSpice_Circ.restype = ctypes.c_int


    def _initialize(self):
        # Initialize ngspice by passing callback functions
        if self._ngspice.ngSpice_Init(self._sendchar_callback, None, self._exit_callback, None, None, None, None) != 0:
            raise RuntimeError("[SimulatorEngine] Failed to initialize ngspice dynamic library")


    def _sendchar_handler(self, output_line, output_id, user_data) -> int:
        # Intercepts ngline output to stdout and saves it in the local output buffer
        if output_line:
            # Decoding C output
            line = output_line.decode("utf-8", errors="ignore")
            if line:
                self._out_log.append(line)
        return 0


    def _exit_handler(self, status, immediate, quit_req, exit_code, user_data) -> int:
        # Capture ngspice crashes and forced exits
        self.fatal_exit = True
        self._out_log.append(f"FATAL ERROR: ngspice encountered an error and exited with code {exit_code}")
        return 0


    # Commands that the tool sends to ngspice for every simulation, as (when, command) with when = "before_load" or
    # "after_load". They are part of what determines a simulation result, so the campaign signature includes them.
    @classmethod
    def tool_commands(cls, dialect : str) -> list:
        # One OpenMP thread per simulator instance: parallelism comes from the worker pool.
        # ngspice defaults to num_threads=2 (spinit) and ignores OMP_NUM_THREADS; oversubscription
        # makes OpenMP spin-waits slow down concurrent simulations by more than an order of magnitude.
        commands = [("before_load", "set num_threads=1")]
        # Compatibility mode according to the DUT dialect. ngspice reads it while it parses the circuit, so it is
        # sent before the circuit is loaded: sent afterwards, it had no effect on the first simulation of a process
        # (the golden one) and only took effect from the second simulation on.
        behavior = cls._NGBEHAVIOR.get(str(dialect).lower())
        if behavior:
            commands.append(("before_load", f"set ngbehavior={behavior}"))
        # Transient limit: single point iteration
        commands.append(("after_load", "option itl4=20"))
        return commands


    # Send a command and return the lines that ngspice prints in answer to it
    def query(self, command : str) -> list:
        start = len(self._out_log)
        self._ngspice.ngSpice_Command(command.encode("utf-8"))
        return list(self._out_log[start:])


    # Version of the loaded ngspice library (e.g. "ngspice-42"), or None if it cannot be read
    def get_version(self) -> str | None:
        for line in self.query("version -s"):
            match = re.search(r"ngspice-[\w.+-]+", line)
            if match:
                return match.group(0)
        return None


    # Lines printed by ngspice since the start of the last simulation
    def get_log(self) -> str:
        return "\n".join(list(self._out_log))


    # Function to be called after timeout
    def on_timeout(self):
        # The lock is never released on this path: a simulation that ends while the partial log is being written
        # cannot return a result for a run that is being stopped as a time-out
        self._watchdog_lock.acquire()
        if self._simulation_finished:
            self._watchdog_lock.release()
            return
        print(
            f"[SimulatorEngine::simulate] WARNING: {self._timeout_limit} seconds timeout limit exceeded. Partial simulation log file will be saved and simulation will be aborted...")
        current_log = "\n".join(list(self._out_log))
        current_log += f"\n{self.TIMEOUT_MARKER} {self._timeout_limit} seconds timeout exceeded."
        try:
            print(f"[SimulatorEngine::simulate] Saving simulation partial log on {self._tmp_log_file}...")
            with open(self._tmp_log_file, "w", encoding="utf8") as file:
                file.write(current_log)
                file.flush()
                os.fsync(file.fileno()) # Prevent data loss caused by os_exit(1)
            print("[SimulatorEngine::simulate] Partial simulation log file saved\n")

        except Exception as e:
            print(f"[SimulatorEngine::simulate] ERROR: Unable to write log file: {e}\n")

        finally:
            os.kill(os.getpid(), signal.SIGTERM)


    # Orchestrate the simulation
    def simulate(self, entry_point : str | Path, dialect : str) -> str:
        print("[SimulatorEngine::simulate] Running ngspice simulation...")

        # Clear output log for a new simulation
        self._out_log.clear()
        self.fatal_exit = False
        self.last_duration = None
        self._simulation_finished = False

        # Entry point file preparation as NULL terminating strings array
        #raw_netlist = netlist.splitlines()
        raw_content = None
        try:
            with open(entry_point, "r") as file:
                raw_content = file.readlines()
        except FileNotFoundError:
            raise FileNotFoundError(f"[SimulatorEngine::simulate] {entry_point} not found. Operation aborted\n")

        if not raw_content:
            raise ValueError("[SimulatorEngine::simulate] Unable to extract contents from entry point file")

        # Reproducing the netlist as a list of C-like strings
        c_content = [ctypes.c_char_p(line.encode("utf-8")) for line in raw_content]
        c_content.append(None) # NULL terminator

        # Creating a ctypes array
        #ctypes_array = ctypes.c_char_p * len(c_netlist)
        #c_array = ctypes_array(*c_netlist)
        ctypes_array = ctypes.c_char_p * len(c_content)
        c_array = ctypes_array(*c_content)

        commands = self.tool_commands(dialect)

        # Watchdog timer. It is the only judge of a time-out and measures the real duration of this simulation: it
        # starts here, before the circuit is loaded, so that a circuit that cannot be loaded in time is stopped too.
        started = time.monotonic()
        timer = threading.Timer(self._timeout_limit, self.on_timeout)
        timer.daemon = True
        timer.start()
        try:

            # Settings that ngspice reads while it loads the circuit (threads, compatibility mode)
            for when, command in commands:
                if when == "before_load":
                    self._ngspice.ngSpice_Command(command.encode("utf-8"))

            # Loading the circuit in memory
            self._ngspice.ngSpice_Circ(c_array)

            # Settings of the loaded circuit (transient limit)
            for when, command in commands:
                if when == "after_load":
                    self._ngspice.ngSpice_Command(command.encode("utf-8"))

            # Run simulation
            self._ngspice.ngSpice_Command(b"run")

            # From here on the simulation has a result: the watchdog, if it fires now, finds it finished. If the
            # watchdog fired first it holds the lock until it stops the process.
            with self._watchdog_lock:
                self._simulation_finished = True
            self.last_duration = time.monotonic() - started

            # Cleaning memory to prevet leaks during the next simulation
            self._ngspice.ngSpice_Command(b"destroy all")
            self._ngspice.ngSpice_Command(b"remcirc")

            # Return simulation log produced by ngspice
            return "\n".join(self._out_log)

        except RuntimeError as e:
            raise RuntimeError(f"[SimulatorEngine::simulate] An unexpected error occurred during ngspice simulation: {e}\n")

        finally:
            # Stop timer in case simulation succeded
            timer.cancel()
            print("[SimulatorEngine::simulate] ngspice simulation completed\n")
