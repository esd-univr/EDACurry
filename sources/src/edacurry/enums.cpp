/// @file   enums.cpp
/// @author Enrico Fraccaroli (enrico.fraccaroli@gmail.com)
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#include "edacurry/enums.hpp"

#include <algorithm>
#include <cctype>

namespace edacurry
{
namespace
{
std::string lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return s;
}

bool starts_with(const std::string &s, const char *prefix)
{
    return s.rfind(prefix, 0) == 0;
}
} // namespace

std::string device_type_to_plain_string(DeviceType e)
{
    switch (e) {
    case dev_resistor:
        return "dev_resistor";
    case dev_capacitor:
        return "dev_capacitor";
    case dev_inductor:
        return "dev_inductor";
    case dev_mutual_inductor:
        return "dev_mutual_inductor";
    case dev_vsource:
        return "dev_vsource";
    case dev_isource:
        return "dev_isource";
    case dev_vcvs:
        return "dev_vcvs";
    case dev_cccs:
        return "dev_cccs";
    case dev_vccs:
        return "dev_vccs";
    case dev_ccvs:
        return "dev_ccvs";
    case dev_diode:
        return "dev_diode";
    case dev_bjt:
        return "dev_bjt";
    case dev_jfet:
        return "dev_jfet";
    case dev_mosfet:
        return "dev_mosfet";
    case dev_subckt_instance:
        return "dev_subckt_instance";
    case dev_switch:
        return "dev_switch";
    case dev_tline:
        return "dev_tline";
    case dev_other:
        return "dev_other";
    case dev_unknown:
    default:
        return "dev_unknown";
    }
}

DeviceType plain_string_to_device_type(const std::string &s)
{
    static const DeviceType all[] = {
        dev_resistor, dev_capacitor, dev_inductor, dev_mutual_inductor, dev_vsource, dev_isource,
        dev_vcvs, dev_cccs, dev_vccs, dev_ccvs, dev_diode, dev_bjt, dev_jfet, dev_mosfet,
        dev_subckt_instance, dev_switch, dev_tline, dev_other
    };
    for (DeviceType e : all) {
        if (device_type_to_plain_string(e) == s)
            return e;
    }
    return dev_unknown;
}

char device_type_to_spice_letter(DeviceType e)
{
    switch (e) {
    case dev_resistor:
        return 'R';
    case dev_capacitor:
        return 'C';
    case dev_inductor:
        return 'L';
    case dev_mutual_inductor:
        return 'K';
    case dev_vsource:
        return 'V';
    case dev_isource:
        return 'I';
    case dev_vcvs:
        return 'E';
    case dev_cccs:
        return 'F';
    case dev_vccs:
        return 'G';
    case dev_ccvs:
        return 'H';
    case dev_diode:
        return 'D';
    case dev_bjt:
        return 'Q';
    case dev_jfet:
        return 'J';
    case dev_mosfet:
        return 'M';
    case dev_subckt_instance:
        return 'X';
    case dev_switch:
        return 'S';
    case dev_tline:
        return 'T';
    case dev_other:
    case dev_unknown:
    default:
        return '\0';
    }
}

DeviceType spice_letter_to_device_type(char l)
{
    switch (std::toupper(static_cast<unsigned char>(l))) {
    case 'R':
        return dev_resistor;
    case 'C':
        return dev_capacitor;
    case 'L':
        return dev_inductor;
    case 'K':
        return dev_mutual_inductor;
    case 'V':
        return dev_vsource;
    case 'I':
        return dev_isource;
    case 'E':
        return dev_vcvs;
    case 'F':
        return dev_cccs;
    case 'G':
        return dev_vccs;
    case 'H':
        return dev_ccvs;
    case 'D':
        return dev_diode;
    case 'Q':
        return dev_bjt;
    case 'J':
        return dev_jfet;
    case 'M':
        return dev_mosfet;
    case 'X':
        return dev_subckt_instance;
    case 'S':
        return dev_switch;
    case 'T':
        return dev_tline;
    default:
        return dev_unknown;
    }
}

std::string device_type_to_spectre_primitive(DeviceType e)
{
    switch (e) {
    case dev_resistor:
        return "resistor";
    case dev_capacitor:
        return "capacitor";
    case dev_inductor:
        return "inductor";
    case dev_mutual_inductor:
        return "mutual_inductor";
    case dev_vsource:
        return "vsource";
    case dev_isource:
        return "isource";
    case dev_vcvs:
        return "vcvs";
    case dev_cccs:
        return "cccs";
    case dev_vccs:
        return "vccs";
    case dev_ccvs:
        return "ccvs";
    case dev_tline:
        return "tline";
    default:
        return "";
    }
}

DeviceType spectre_primitive_to_device_type(const std::string &master)
{
    const std::string m = lower(master);
    if (m == "resistor")
        return dev_resistor;
    if (m == "capacitor")
        return dev_capacitor;
    if (m == "inductor")
        return dev_inductor;
    if (m == "mutual_inductor")
        return dev_mutual_inductor;
    if (m == "vsource")
        return dev_vsource;
    if (m == "isource")
        return dev_isource;
    if (m == "vcvs")
        return dev_vcvs;
    if (m == "cccs")
        return dev_cccs;
    if (m == "vccs")
        return dev_vccs;
    if (m == "ccvs")
        return dev_ccvs;
    if (m == "tline")
        return dev_tline;
    return dev_unknown;
}

DeviceType spectre_model_to_device_type(const std::string &model_master)
{
    const std::string m = lower(model_master);
    if (m.empty())
        return dev_unknown;
    // Model types that are also primitives (`model rpoly resistor r=1k`).
    DeviceType primitive = spectre_primitive_to_device_type(m);
    if (primitive != dev_unknown)
        return primitive;
    if ((m == "rdiff") || (m == "phy_res"))
        return dev_resistor;
    if ((m == "diode") || (m == "dio500") || (m == "juncap") || starts_with(m, "juncap"))
        return dev_diode;
    if (starts_with(m, "bjt") || (m == "vbic") || (m == "hbt") || starts_with(m, "mextram") || (m == "hicum") || starts_with(m, "hicum"))
        return dev_bjt;
    if (m == "jfet")
        return dev_jfet;
    if (starts_with(m, "bsim") || starts_with(m, "mos") || starts_with(m, "psp") || starts_with(m, "hisim") ||
        starts_with(m, "b3soi") || (m == "ekv") || (m == "hvmos") || (m == "btasoi") || (m == "misnan") ||
        (m == "psitft") || starts_with(m, "bsimcmg") || starts_with(m, "bsimsoi"))
        return dev_mosfet;
    return dev_unknown;
}

DeviceType spice_model_to_device_type(const std::string &model_type)
{
    const std::string m = lower(model_type);
    if ((m == "nmos") || (m == "pmos"))
        return dev_mosfet;
    if ((m == "npn") || (m == "pnp") || (m == "lpnp"))
        return dev_bjt;
    if (m == "d")
        return dev_diode;
    if ((m == "njf") || (m == "pjf"))
        return dev_jfet;
    if ((m == "r") || (m == "res"))
        return dev_resistor;
    if ((m == "c") || (m == "cap"))
        return dev_capacitor;
    if ((m == "l") || (m == "ind"))
        return dev_inductor;
    if ((m == "sw") || (m == "csw"))
        return dev_switch;
    return dev_unknown;
}

int operator_precedence(Operator e)
{
    switch (e) {
    case op_pow:
        return 12;
    case op_mult:
    case op_div:
    case op_mod:
        return 10;
    case op_plus:
    case op_minus:
        return 9;
    case op_bsl:
    case op_bsr:
        return 8;
    case op_lt:
    case op_gt:
    case op_le:
    case op_ge:
        return 7;
    case op_eq:
    case op_neq:
        return 6;
    case op_band:
        return 5;
    case op_xor:
        return 4;
    case op_bor:
        return 3;
    case op_and:
        return 2;
    case op_or:
        return 1;
    default:
        return 0;
    }
}

std::string netlist_type_to_plain_string(NetlistType e)
{
    if (e == net_spice)
        return "net_spice";
    if (e == net_spectre)
        return "net_spectre";
    if (e == net_eldo)
        return "net_eldo";
    return "net_none";
}

NetlistType plain_string_to_netlist_type(const std::string &s)
{
    if (s == "net_spice")
        return net_spice;
    if (s == "net_spectre")
        return net_spectre;
    if (s == "net_eldo")
        return net_eldo;
    return net_none;
}

std::string include_type_to_plain_string(IncludeType e)
{
    if (e == inc_standard)
        return "inc_standard";
    if (e == inc_hdl)
        return "inc_hdl";
    if (e == inc_ahdl)
        return "inc_ahdl";
    if (e == inc_cpp)
        return "inc_cpp";
    return "inc_none";
}

IncludeType plain_string_to_include_type(const std::string &s)
{
    if (s == "inc_standard")
        return inc_standard;
    if (s == "inc_hdl")
        return inc_hdl;
    if (s == "inc_ahdl")
        return inc_ahdl;
    if (s == "inc_cpp")
        return inc_cpp;
    return inc_none;
}

std::string operator_to_string(Operator e)
{
    switch (e) {
    case op_assign:
        return "=";
    case op_plus:
        return "+";
    case op_minus:
        return "-";
    case op_mult:
        return "*";
    case op_div:
        return "/";
    case op_or:
        return "||";
    case op_and:
        return "&&";
    case op_xor:
        return "^^";
    case op_not:
        return "!";
    case op_bor:
        return "|";
    case op_band:
        return "&";
    case op_bsl:
        return "<<";
    case op_bsr:
        return ">>";
    case op_eq:
        return "==";
    case op_neq:
        return "!=";
    case op_lt:
        return "<";
    case op_gt:
        return ">";
    case op_le:
        return "<=";
    case op_ge:
        return ">=";
    case op_mod:
        return "MOD";
    case op_pow:
        return "POW";
    case op_none:
    default:
        return "NONE";
    }
}

Operator string_to_operator(const std::string &s)
{
    if (s == "=")
        return op_assign;
    if (s == "+")
        return op_plus;
    if (s == "-")
        return op_minus;
    if (s == "*")
        return op_mult;
    if (s == "/")
        return op_div;
    if (s == "||")
        return op_or;
    if (s == "&&")
        return op_and;
    if (s == "^^")
        return op_xor;
    if (s == "!")
        return op_not;
    if (s == "|")
        return op_bor;
    if (s == "&")
        return op_band;
    if (s == "<<")
        return op_bsl;
    if (s == ">>")
        return op_bsr;
    if (s == "==")
        return op_eq;
    if (s == "!=")
        return op_neq;
    if (s == "<")
        return op_lt;
    if (s == ">")
        return op_gt;
    if (s == "<=")
        return op_le;
    if (s == ">=")
        return op_ge;
    if (s == "MOD")
        return op_mod;
    if (s == "POW")
        return op_pow;
    return op_none;
}

std::string operator_to_plain_string(Operator e)
{
    if (e == op_assign)
        return "op_assign";
    if (e == op_plus)
        return "op_plus";
    if (e == op_minus)
        return "op_minus";
    if (e == op_mult)
        return "op_mult";
    if (e == op_div)
        return "op_div";
    if (e == op_or)
        return "op_or";
    if (e == op_and)
        return "op_and";
    if (e == op_xor)
        return "op_xor";
    if (e == op_not)
        return "op_not";
    if (e == op_bor)
        return "op_bor";
    if (e == op_band)
        return "op_band";
    if (e == op_bsl)
        return "op_bsl";
    if (e == op_bsr)
        return "op_bsr";
    if (e == op_eq)
        return "op_eq";
    if (e == op_neq)
        return "op_neq";
    if (e == op_lt)
        return "op_lt";
    if (e == op_gt)
        return "op_gt";
    if (e == op_le)
        return "op_le";
    if (e == op_ge)
        return "op_ge";
    if (e == op_mod)
        return "op_mod";
    if (e == op_pow)
        return "op_pow";
    return "op_none";
}

Operator plain_string_to_operator(const std::string &s)
{
    if (s == "op_assign")
        return op_assign;
    if (s == "op_plus")
        return op_plus;
    if (s == "op_minus")
        return op_minus;
    if (s == "op_mult")
        return op_mult;
    if (s == "op_div")
        return op_div;
    if (s == "op_or")
        return op_or;
    if (s == "op_and")
        return op_and;
    if (s == "op_xor")
        return op_xor;
    if (s == "op_not")
        return op_not;
    if (s == "op_bor")
        return op_bor;
    if (s == "op_band")
        return op_band;
    if (s == "op_bsl")
        return op_bsl;
    if (s == "op_bsr")
        return op_bsr;
    if (s == "op_eq")
        return op_eq;
    if (s == "op_neq")
        return op_neq;
    if (s == "op_lt")
        return op_lt;
    if (s == "op_gt")
        return op_gt;
    if (s == "op_le")
        return op_le;
    if (s == "op_ge")
        return op_ge;
    if (s == "op_mod")
        return op_mod;
    if (s == "op_pow")
        return op_pow;
    return op_none;
}

std::string delimiter_type_to_plain_string(DelimiterType e)
{
    if (e == dlm_round)
        return "dlm_round";
    if (e == dlm_square)
        return "dlm_square";
    if (e == dlm_curly)
        return "dlm_curly";
    if (e == dlm_apex)
        return "dlm_apex";
    if (e == dlm_quotes)
        return "dlm_quotes";
    return "dlm_none";
}

DelimiterType plain_string_to_delimiter_type(const std::string &s)
{
    if (s == "dlm_round")
        return dlm_round;
    if (s == "dlm_square")
        return dlm_square;
    if (s == "dlm_curly")
        return dlm_curly;
    if (s == "dlm_apex")
        return dlm_apex;
    if (s == "dlm_quotes")
        return dlm_quotes;
    return dlm_none;
}

char delimiter_type_open_char(DelimiterType e)
{
    if (e == dlm_round)
        return '(';
    if (e == dlm_square)
        return '[';
    if (e == dlm_curly)
        return '{';
    if (e == dlm_apex)
        return '\'';
    if (e == dlm_quotes)
        return '\"';
    return ' ';
}

char delimiter_type_close_char(DelimiterType e)
{
    if (e == dlm_round)
        return ')';
    if (e == dlm_square)
        return ']';
    if (e == dlm_curly)
        return '}';
    if (e == dlm_apex)
        return '\'';
    if (e == dlm_quotes)
        return '\"';
    return ' ';
}

std::string siprefix_to_plain_string(SiPrefix e)
{
    if (e == si_yotta)
        return "si_yotta";
    if (e == si_zetta)
        return "si_zetta";
    if (e == si_exa)
        return "si_exa";
    if (e == si_peta)
        return "si_peta";
    if (e == si_tera)
        return "si_tera";
    if (e == si_giga)
        return "si_giga";
    if (e == si_mega)
        return "si_mega";
    if (e == si_chilo)
        return "si_chilo";
    if (e == si_milli)
        return "si_milli";
    if (e == si_micro)
        return "si_micro";
    if (e == si_nano)
        return "si_nano";
    if (e == si_pico)
        return "si_pico";
    if (e == si_femto)
        return "si_femto";
    if (e == si_atto)
        return "si_atto";
    if (e == si_zepto)
        return "si_zepto";
    if (e == si_yocto)
        return "si_yocto";
    return "si_none";
}

SiPrefix plain_string_to_siprefix(const std::string &s)
{
    if (s == "si_yotta")
        return si_yotta;
    if (s == "si_zetta")
        return si_zetta;
    if (s == "si_exa")
        return si_exa;
    if (s == "si_peta")
        return si_peta;
    if (s == "si_tera")
        return si_tera;
    if (s == "si_giga")
        return si_giga;
    if (s == "si_mega")
        return si_mega;
    if (s == "si_chilo")
        return si_chilo;
    if (s == "si_milli")
        return si_milli;
    if (s == "si_micro")
        return si_micro;
    if (s == "si_nano")
        return si_nano;
    if (s == "si_pico")
        return si_pico;
    if (s == "si_femto")
        return si_femto;
    if (s == "si_atto")
        return si_atto;
    if (s == "si_zepto")
        return si_zepto;
    if (s == "si_yocto")
        return si_yocto;
    return si_none;
}

SiPrefix letter_to_siprefix(char l)
{
    if (l == 'Y')
        return si_yotta;
    if (l == 'Z')
        return si_zetta;
    if (l == 'E')
        return si_exa;
    if (l == 'P')
        return si_peta;
    if (l == 'T')
        return si_tera;
    if (l == 'G')
        return si_giga;
    if (l == 'M')
        return si_mega;
    if (l == 'k')
        return si_chilo;
    if (l == 'm')
        return si_milli;
    if (l == 'u')
        return si_micro;
    if (l == 'n')
        return si_nano;
    if (l == 'p')
        return si_pico;
    if (l == 'f')
        return si_femto;
    if (l == 'a')
        return si_atto;
    if (l == 'z')
        return si_zepto;
    if (l == 'y')
        return si_yocto;
    return si_none;
}

char siprefix_to_letter(SiPrefix e)
{
    if (e == si_yotta)
        return 'Y';
    if (e == si_zetta)
        return 'Z';
    if (e == si_exa)
        return 'E';
    if (e == si_peta)
        return 'P';
    if (e == si_tera)
        return 'T';
    if (e == si_giga)
        return 'G';
    if (e == si_mega)
        return 'M';
    if (e == si_chilo)
        return 'k';
    if (e == si_milli)
        return 'm';
    if (e == si_micro)
        return 'u';
    if (e == si_nano)
        return 'n';
    if (e == si_pico)
        return 'p';
    if (e == si_femto)
        return 'f';
    if (e == si_atto)
        return 'a';
    if (e == si_zepto)
        return 'z';
    if (e == si_yocto)
        return 'y';
    return ' ';
}

double siprefix_to_scaling_factor(SiPrefix e)
{
    if (e == si_yotta)
        return 1e+24;
    if (e == si_zetta)
        return 1e+21;
    if (e == si_exa)
        return 1e+18;
    if (e == si_peta)
        return 1e+15;
    if (e == si_tera)
        return 1e+12;
    if (e == si_giga)
        return 1e+9;
    if (e == si_mega)
        return 1e+6;
    if (e == si_chilo)
        return 1e+3;
    if (e == si_milli)
        return 1e-3;
    if (e == si_micro)
        return 1e-6;
    if (e == si_nano)
        return 1e-9;
    if (e == si_pico)
        return 1e-12;
    if (e == si_femto)
        return 1e-15;
    if (e == si_atto)
        return 1e-18;
    if (e == si_zepto)
        return 1e-21;
    if (e == si_yocto)
        return 1e-24;
    return 1;
}

double letter_to_scaling_factor(char e)
{
    if (e == 'Y')
        return 1e+24;
    if (e == 'Z')
        return 1e+21;
    if (e == 'E')
        return 1e+18;
    if (e == 'P')
        return 1e+15;
    if (e == 'T')
        return 1e+12;
    if (e == 'G')
        return 1e+9;
    if (e == 'M')
        return 1e+6;
    if ((e == 'k') || (e == 'K'))
        return 1e+3;
    if (e == 'm')
        return 1e-3;
    if ((e == 'u') || (e == 'U'))
        return 1e-6;
    if ((e == 'n') || (e == 'N'))
        return 1e-9;
    if (e == 'p')
        return 1e-12;
    if ((e == 'f') || (e == 'F'))
        return 1e-15;
    if (e == 'a')
        return 1e-18;
    if (e == 'z')
        return 1e-21;
    if (e == 'y')
        return 1e-24;
    return 1;
}

std::string parameter_type_to_plain_string(ParameterType e)
{
    if (e == param_assign)
        return "param_assign";
    if (e == param_tabular)
        return "param_tabular";
    if (e == param_list)
        return "param_list";
    if (e == param_arithmetic)
        return "param_arithmetic";
    if (e == param_no_equal)
        return "param_no_equal";
    return "param_none";
}

ParameterType plain_string_to_parameter_type(const std::string &s)
{
    if (s == "param_assign")
        return param_assign;
    if (s == "param_tabular")
        return param_tabular;
    if (s == "param_list")
        return param_list;
    if (s == "param_arithmetic")
        return param_arithmetic;
    if (s == "param_no_equal")
        return param_no_equal;
    return param_none;
}

std::string control_type_to_plain_string(ControlType e)
{
    if (e == ctrl_alter)
        return "ctrl_alter";
    if (e == ctrl_altergroup)
        return "ctrl_altergroup";
    if (e == ctrl_save)
        return "ctrl_save";
    if (e == ctrl_option)
        return "ctrl_option";
    if (e == ctrl_nodeset)
        return "ctrl_nodeset";
    if (e == ctrl_print)
        return "ctrl_print";
    if (e == ctrl_plot)
        return "ctrl_plot";
    if (e == ctrl_chrent)
        return "ctrl_chrent";
    if (e == ctrl_defmac)
        return "ctrl_defmac";
    if (e == ctrl_temp)
        return "ctrl_temp";
    if (e == ctrl_param)
        return "ctrl_param";
    if (e == ctrl_meas)
        return "ctrl_meas";
    return "ctrl_none";
}

ControlType plain_string_to_control_type(const std::string &s)
{
    if (s == "ctrl_alter")
        return ctrl_alter;
    if (s == "ctrl_altergroup")
        return ctrl_altergroup;
    if (s == "ctrl_save")
        return ctrl_save;
    if (s == "ctrl_option")
        return ctrl_option;
    if (s == "ctrl_nodeset")
        return ctrl_nodeset;
    if (s == "ctrl_print")
        return ctrl_print;
    if (s == "ctrl_plot")
        return ctrl_plot;
    if (s == "ctrl_chrent")
        return ctrl_chrent;
    if (s == "ctrl_defmac")
        return ctrl_defmac;
    if (s == "ctrl_temp")
        return ctrl_temp;
    if (s == "ctrl_param")
        return ctrl_param;
    if (s == "ctrl_meas")
        return ctrl_meas;
    return ctrl_none;
}
} // namespace edacurry