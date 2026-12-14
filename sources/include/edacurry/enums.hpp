/// @file   enums.hpp
/// @author Enrico Fraccaroli (enrico.fraccaroli@gmail.com)
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#pragma once

#include <string>

namespace edacurry
{
/// @brief All the supported languages.
enum NetlistType {
    net_none,    ///< No netlist type.
    net_spice,   ///< A SPICE netlist.
    net_spectre, ///< A Spectre netlist.
    net_eldo     ///< An ELDO netlist.
};

/// @brief Return the string representation of the given type of netlist enum name (e.g. net_spice returns "net_spice").
/// @param e the type of netlist.
/// @return The string representation of given type of netlist.
std::string netlist_type_to_plain_string(NetlistType e);

/// @brief Return the type of netlist for given string (e.g. "net_spice" returns net_spice).
/// @param s the plain string.
/// @return The type of netlist.
NetlistType plain_string_to_netlist_type(const std::string &s);

/// @brief All the supported types of include.
enum IncludeType {
    inc_none,     ///< No include type.
    inc_standard, ///< Standard include.
    inc_hdl,      ///< Include a Hardware Description Language (HDL).
    inc_ahdl,     ///< Include an Analog Hardware Description Language (AHDL).
    inc_cpp,      ///< Include a C or C++ code.
};

/// @brief Return the string representation of the given type of include enum name (e.g. inc_standard returns "inc_standard").
/// @param e the type of include.
/// @return The string representation of given type of include.
std::string include_type_to_plain_string(IncludeType e);

/// @brief Return the type of include for given string (e.g. "inc_standard" returns inc_standard).
/// @param s the plain string.
/// @return The type of include.
IncludeType plain_string_to_include_type(const std::string &s);

/// @brief All possible operators.
enum Operator {
    op_none,   ///< No operator type.
    op_assign, ///< Assign operator.
    op_plus,   ///< Operator `+`.
    op_minus,  ///< Operator `-`.
    op_mult,   ///< Operator `*`.
    op_div,    ///< Operator `/`.
    op_or,     ///< Operator `||`.
    op_and,    ///< Operator `&&`.
    op_xor,    ///< Operator `^`.
    op_not,    ///< Operator `!`.
    op_bor,    ///< Operator `|`.
    op_band,   ///< Operator `&`.
    op_bsl,    ///< Operator `<<`.
    op_bsr,    ///< Operator `>>`.
    op_eq,     ///< Operator `==`.
    op_neq,    ///< Operator `!=`.
    op_lt,     ///< Operator `<`.
    op_gt,     ///< Operator `>`.
    op_le,     ///< Operator `<=`.
    op_ge,     ///< Operator `>=`.
    op_mod,    ///< Operator `%`.
    op_pow     ///< Operator `^`.
};

/// @brief Return string representation of given operator.
/// @param e the operator.
/// @return The string representation of given operator.
std::string operator_to_string(Operator e);

/// @brief Return the operator represented by the string.
/// @param s the string.
/// @return The operator.
Operator string_to_operator(const std::string &s);

/// @brief Return the string representation of the given operator enum name (e.g. op_and returns "op_and").
/// @param e the operator.
/// @return The string representation of given operator.
std::string operator_to_plain_string(Operator e);

/// @brief Return the operator for given string (e.g. "op_and" returns op_and).
/// @param s the plain string.
/// @return The operator.
Operator plain_string_to_operator(const std::string &s);

/// @brief Content delimiters.
enum DelimiterType {
    dlm_none,   ///< No delimiter type.
    dlm_round,  ///< Round brackets ( )
    dlm_square, ///< Square brackets [ ]
    dlm_curly,  ///< Curly brackets { }
    dlm_apex,   ///< Apex ' '
    dlm_quotes  ///< Quotes " "
};

/// @brief Return the string representation of the given type of delimiter enum name (e.g. dlm_round returns "dlm_round").
/// @param e The type of delimiter.
/// @return The string representation of given type of delimiter.
std::string delimiter_type_to_plain_string(DelimiterType e);

/// @brief Return the type of delimiter for given string (e.g. "dlm_round" returns dlm_round).
/// @param s the plain string.
/// @return The type of delimiter.
DelimiterType plain_string_to_delimiter_type(const std::string &s);

/// @brief Return the opening character for the given type of delimiter (e.g. dlm_round returns '(').
/// @param e The type of delimiter.
/// @return The opening character for the delimiter.
char delimiter_type_open_char(DelimiterType e);

/// @brief Return the closing character for the given type of delimiter (e.g. dlm_round returns '(').
/// @param e The type of delimiter.
/// @return The closing character for the delimiter.
char delimiter_type_close_char(DelimiterType e);

/// @brief International System of Units (SI)
enum SiPrefix {
    si_yotta, ///< Y  10e24
    si_zetta, ///< Z  10e21
    si_exa,   ///< E  10e18
    si_peta,  ///< P  10e15
    si_tera,  ///< T  10e12
    si_giga,  ///< G  10e9
    si_mega,  ///< M  10e6
    si_chilo, ///< k  10e3
    si_none,  ///< -  1
    si_milli, ///< m  10e-3
    si_micro, ///< u  10e-6
    si_nano,  ///< n  10e-9
    si_pico,  ///< p  10e-12
    si_femto, ///< f  10e-15
    si_atto,  ///< a  10e-18
    si_zepto, ///< z  10e-21
    si_yocto, ///< y  10e-24
};

/// @brief Return the string representation of the given type of SI unit (e.g. si_chilo returns "si_chilo").
/// @param e the type of SI unit.
/// @return The string representation of given type of SI unit.
std::string siprefix_to_plain_string(SiPrefix e);

/// @brief Return the type of SI unit for given string (e.g. "si_chilo" returns si_chilo).
/// @param s the plain string.
/// @return The type of SI unit.
SiPrefix plain_string_to_siprefix(const std::string &s);

/// @brief Return the type of SI unit for given letter (e.g. 'k' returns si_chilo).
/// @param e the letter representing the SI unit.
/// @return The type of SI unit.
SiPrefix letter_to_siprefix(char l);

/// @brief Return the letter representation of the given type of SI unit (e.g. si_chilo returns 'k').
/// @param e the type of SI unit.
/// @return The letter representation of given type of SI unit.
char siprefix_to_letter(SiPrefix e);

/// @brief Return the scaling factor of the given type of SI unit (e.g. si_chilo returns 1e03).
/// @param e the type of SI unit.
/// @return The scaling factor of given type of SI unit.
double siprefix_to_scaling_factor(SiPrefix e);

/// @brief Return the scaling factor of the given type of SI unit expressed as a letter (e.g. 'k' returns 1e03).
/// @param e the SI unit letter.
/// @return The scaling factor of given type of SI unit letter.
/// @warning This is the strict SI mapping, so it is case-sensitive and 'M' is mega
/// while 'm' is milli. Do not use it to parse netlist literals: SPICE dialects are
/// case-insensitive and read both as milli, spell mega as `meg`, and have no peta,
/// exa or atto. Each frontend implements the scale factors of its own dialect.
double letter_to_scaling_factor(char l);

/// @brief The type of paramters.
enum ParameterType {
    param_none,       ///< No type of parameter.
    param_assign,     ///< Normal parameter assign.
    param_tabular,    ///< A tabular parameter.
    param_list,       ///< A list of values.
    param_arithmetic, ///< An arithmetic expression.
    param_no_equal,   ///< A label followed by its value, without the equal sign.
};

/// @brief Return the string representation of the given type of parameter (e.g. param_assign returns "param_assign").
/// @param e The type of parameter.
/// @return The string representation of given type of parameter.
std::string parameter_type_to_plain_string(ParameterType e);

/// @brief Return the type of parameter for given string (e.g. "ctrl_alter" returns ctrl_alter).
/// @param s the plain string.
/// @return The type of parameter.
ParameterType plain_string_to_parameter_type(const std::string &s);

/// @brief The type of control statement.
enum ControlType {
    ctrl_none,       ///< No control statement.
    ctrl_alter,      ///< A single alter statement.
    ctrl_altergroup, ///< A group of alter statements.
    ctrl_save,       ///< Save statement.
    ctrl_option,     ///< Set compilers option.
    ctrl_nodeset,    ///< DC Analysis Conditions.
    // ctrl_call_tcl, ///<
    // ctrl_use_tcl, ///<
    ctrl_defmac, ///< Macro Definition
    ctrl_chrent, ///< Piece Wise Linear Source
    // ctrl_ic, ///<
    ctrl_print, ///< Print contents of a tabular listing.
    ctrl_plot,  ///< Plotting of Simulation Results
    // ctrl_ffile, ///<
    ctrl_probe, ///<
    // ctrl_defwave, ///<
    ctrl_temp, ///<
    ctrl_meas, ///<
    ctrl_param, ///< Parameters local to a subcircuit (`.param` in its body); those of its header are Subckt::parameters.
    // ctrl_connect, ///<
    // ctrl_value_access, ///<
};

/// @brief Return the string representation of the given type of control statement (e.g. ctrl_alter returns "ctrl_alter").
/// @param e The type of control statement.
/// @return The string representation of given type of control statement.
std::string control_type_to_plain_string(ControlType e);

/// @brief Return the type of control statement for given string (e.g. "ctrl_alter" returns ctrl_alter).
/// @param s the plain string.
/// @return The type of control statement.
ControlType plain_string_to_control_type(const std::string &s);

/// @brief The kind of device that a component instantiates, whatever the dialect it was read from.
/// @details SPICE dialects (Eldo, HSPICE, ngspice) encode it in the first letter of the
/// instance name, Spectre in the master. The frontends fill it in, so that every backend
/// can spell the same device in its own dialect: Spectre `I0 (a b) inv` and Eldo
/// `XI0 a b inv` are both a dev_subckt_instance.
enum DeviceType {
    dev_unknown,         ///< Not known, e.g. a component created by a script: backends print it as it is.
    dev_resistor,        ///< Resistor (SPICE `R`, Spectre `resistor`).
    dev_capacitor,       ///< Capacitor (SPICE `C`, Spectre `capacitor`).
    dev_inductor,        ///< Inductor (SPICE `L`, Spectre `inductor`).
    dev_mutual_inductor, ///< Mutual inductance (SPICE `K`, Spectre `mutual_inductor`).
    dev_vsource,         ///< Independent voltage source (SPICE `V`, Spectre `vsource`).
    dev_isource,         ///< Independent current source (SPICE `I`, Spectre `isource`).
    dev_vcvs,            ///< Voltage-controlled voltage source (SPICE `E`, Spectre `vcvs`).
    dev_cccs,            ///< Current-controlled current source (SPICE `F`, Spectre `cccs`).
    dev_vccs,            ///< Voltage-controlled current source (SPICE `G`, Spectre `vccs`).
    dev_ccvs,            ///< Current-controlled voltage source (SPICE `H`, Spectre `ccvs`).
    dev_diode,           ///< Diode (SPICE `D`, Spectre model of type `diode`).
    dev_bjt,             ///< Bipolar transistor (SPICE `Q`, Spectre model of type `bjt`, `vbic`, ...).
    dev_jfet,            ///< Junction FET (SPICE `J`, Spectre model of type `jfet`).
    dev_mosfet,          ///< MOSFET (SPICE `M`, Spectre model of a MOS type such as `bsim4`).
    dev_subckt_instance, ///< Subcircuit instance (SPICE `X`, Spectre master naming a subckt).
    dev_switch,          ///< Voltage-controlled switch (SPICE `S`).
    dev_tline,           ///< Lossless transmission line (SPICE `T`, Spectre `tline`).
    dev_other            ///< A device of one dialect that has no counterpart in the others.
};

/// @brief Return the string representation of the given device type (e.g. dev_resistor returns "dev_resistor").
/// @param e the device type.
/// @return The string representation of the device type.
std::string device_type_to_plain_string(DeviceType e);

/// @brief Return the device type for given string (e.g. "dev_resistor" returns dev_resistor).
/// @param s the plain string.
/// @return The device type, dev_unknown if the string names none.
DeviceType plain_string_to_device_type(const std::string &s);

/// @brief Return the letter that starts the name of a SPICE instance of the given device type.
/// @param e the device type.
/// @return The upper-case letter, or '\0' if the device has no SPICE letter.
char device_type_to_spice_letter(DeviceType e);

/// @brief Return the device type of a SPICE instance whose name starts with the given letter.
/// @param l the first letter of the instance name (case-insensitive).
/// @return The device type, dev_unknown if the letter is not a standard SPICE device letter.
DeviceType spice_letter_to_device_type(char l);

/// @brief Return the Spectre built-in primitive that implements the given device without a model.
/// @param e the device type.
/// @return The primitive (e.g. "resistor"), or an empty string if the device needs a model.
std::string device_type_to_spectre_primitive(DeviceType e);

/// @brief Return the device type of a Spectre built-in primitive used as master.
/// @param master the master (case-insensitive).
/// @return The device type, dev_unknown if @p master is not a primitive that needs no model.
DeviceType spectre_primitive_to_device_type(const std::string &master);

/// @brief Return the device type of a Spectre model type (e.g. "bsim4" returns dev_mosfet).
/// @param model_master the master of a Spectre `model` statement (case-insensitive).
/// @return The device type, dev_unknown if the model type is not known.
DeviceType spectre_model_to_device_type(const std::string &model_master);

/// @brief Return the device type of a SPICE model type (e.g. "nmos" returns dev_mosfet).
/// @param model_type the type of a SPICE `.model` statement (case-insensitive): nmos, pmos,
/// npn, pnp, lpnp, d, njf, pjf, r, res, c, cap, l, ind, sw, csw.
/// @return The device type, dev_unknown if the model type is not known.
DeviceType spice_model_to_device_type(const std::string &model_type);

/// @brief Return how tightly the given binary operator binds: higher values bind tighter.
/// @details The AST keeps the structure of an expression, not its parentheses, so
/// the backends use this to print the parentheses that the structure requires.
/// @param e the operator.
/// @return The precedence, 0 for operators that are not binary.
int operator_precedence(Operator e);

} // namespace edacurry