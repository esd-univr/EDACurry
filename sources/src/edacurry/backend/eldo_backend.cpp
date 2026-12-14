/// @file eldo_backend.cpp
/// @author Enrico Fraccaroli (enrico.fraccaroli@gmail.com)
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#include "edacurry/backend/eldo_backend.hpp"
#include "edacurry/backend/spectre_backend.hpp"
#include "edacurry/backend/translation.hpp"
#include "edacurry/classes.hpp"
#include "edacurry/utility/utility.hpp"

#include <cctype>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>

namespace edacurry::backend
{
namespace tr = translation;

EldoBackend::EldoBackend()
    : ss(4, ' ')
{
    // Nothing to do.
}

void EldoBackend::warn(const std::string &message)
{
    warnings.push_back(message);
    std::cerr << message << std::endl;
}

void EldoBackend::writeValue(const std::shared_ptr<structure::Value> &value)
{
    if (!value)
        return;
    // An expression is one token for a SPICE parser only inside quotes.
    const bool quotes = tr::is_compound_value(value);
    if (quotes)
        ss << '\'';
    value->accept(this);
    if (quotes)
        ss << '\'';
}

void EldoBackend::writeSourceArgument(const std::shared_ptr<structure::Value> &value)
{
    // A parameter name among the values of a source function is written `'{vsup}'`, as
    // Virtuoso writes it for HSPICE. EDACurry reads that back as an expression in braces
    // and writes `{vsup}` for ngspice, which the 2427 tool runs on this text: ngspice does
    // not read `PULSE(vsup 0 ...)`, and the Eldo grammar drops the braces of a bare
    // `{vsup}` that follows a number in a value list.
    auto name = std::dynamic_pointer_cast<structure::Identifier>(value);
    if (name && !name->getName().empty() &&
        (std::isalpha(static_cast<unsigned char>(name->getName()[0])) || (name->getName()[0] == '_'))) {
        ss << "'{" << name->getName() << "}'";
        return;
    }
    writeValue(value);
}

void EldoBackend::writeComment(const std::shared_ptr<structure::Object> &object, const std::string &reason)
{
    // Keep the original statement, so that nothing disappears without a trace.
    std::string text = write_spectre(object);
    std::istringstream lines(text);
    std::string line;
    while (std::getline(lines, line)) {
        if (!line.empty())
            ss << "* [edacurry] not translated (" << reason << "): " << line << '\n';
    }
    warn("[EldoBackend] " + reason + ": " + utility::trim(text, " \n"));
}

int EldoBackend::visitCircuit(const std::shared_ptr<structure::Circuit> &e)
{
    const bool from_spectre = (e->getNetlistType() == net_spectre);
    if (!e->getTitle().empty()) {
        ss << e->getTitle() << "\n";
    } else if (from_spectre) {
        // The first line of a SPICE netlist is its title: without one, the first
        // statement would be taken for it.
        ss << "* Netlist translated from Spectre by EDACurry\n";
    }
    if (e->nodes) {
        // Ground is global in every SPICE dialect; Spectre lists it in `global 0`.
        std::vector<std::shared_ptr<structure::Node>> globals;
        for (auto node : e->nodes) {
            if (from_spectre && (node->getName() == "0"))
                continue;
            globals.push_back(node);
        }
        if (!globals.empty()) {
            ss << ".global";
            for (const auto &node : globals) {
                ss << ' ';
                node->accept(this);
            }
            ss << '\n';
        }
    }
    if (e->parameters) {
        ss << ".param";
        for (auto parameter : e->parameters) {
            ss << ' ';
            parameter->accept(this);
        }
        ss << '\n';
    }
    for (auto it : e->content) {
        it->accept(this);
    }
    return 0;
}

int EldoBackend::visitAnalysis(const std::shared_ptr<structure::Analysis> &e)
{
    // An analysis read from Spectre carries its type (tran, dc, ac, ...).
    if (!e->getType().empty())
        return writeSpectreAnalysis(e);
    // The frontend names an analysis after the directive it came from, followed by
    // an underscore and the variant it matched: `ac_parameter_driven` came from
    // `.ac`, `dc_temperature_analysis` from `.dc`. So everything up to the first
    // underscore is the directive, and a name without one is the directive itself.
    // Listing the variants by hand covered `.ac` and `.tran` only, which silently
    // dropped the directive of the other thirty-three analyses and emitted a line
    // that no simulator can read.
    const std::string &name = e->getName();
    ss << '.' << name.substr(0, name.find('_'));
    for (const auto &parameter : e->parameters) {
        ss << ' ';
        parameter->accept(this);
    }
    ss << '\n';
    return 0;
}

int EldoBackend::writeSpectreAnalysis(const std::shared_ptr<structure::Analysis> &e)
{
    std::map<std::string, std::shared_ptr<structure::Value>> named;
    for (const auto &parameter : e->parameters) {
        if (!tr::is_positional(parameter))
            named[tr::parameter_name(parameter)] = parameter->getRight();
    }
    const std::string type = utility::to_lower(e->getType());
    if ((type == "tran") && named.count("stop")) {
        ss << ".tran ";
        if (named.count("step")) {
            writeValue(named["step"]);
        } else {
            // Spectre needs no print step; Eldo does: one thousandth of the run.
            ss << '\'';
            named["stop"]->accept(this);
            ss << "/1000'";
            warn("[EldoBackend] transient analysis `" + e->getName() + "` has no step: written with stop/1000 as print step");
        }
        ss << ' ';
        writeValue(named["stop"]);
        if (named.count("start")) {
            ss << ' ';
            writeValue(named["start"]);
        }
        ss << '\n';
        return 0;
    }
    if ((type == "dc") && !named.count("param") && !named.count("dev") && !named.count("start")) {
        ss << ".op\n";
        return 0;
    }
    if ((type == "ac") && named.count("start") && named.count("stop")) {
        const char *kinds[] = { "dec", "lin", "oct" };
        for (const char *kind : kinds) {
            if (named.count(kind)) {
                ss << ".ac " << kind << ' ';
                writeValue(named[kind]);
                ss << ' ';
                writeValue(named["start"]);
                ss << ' ';
                writeValue(named["stop"]);
                ss << '\n';
                return 0;
            }
        }
    }
    writeComment(e, "Spectre analysis without an Eldo equivalent");
    return 0;
}

int EldoBackend::writeComponentAsIs(const std::shared_ptr<structure::Component> &e)
{
    //r2 1 2 res1
    ss << e->getName();
    if (e->nodes) {
        for (const auto &node : e->nodes) {
            ss << ' ';
            node->accept(this);
        }
    }
    if (!e->getMaster().empty())
        ss << ' ' << e->getMaster();
    if (e->parameters) {
        for (const auto &parameter : e->parameters) {
            ss << ' ';
            parameter->accept(this);
        }
    }
    ss << '\n';
    return 0;
}

int EldoBackend::visitComponent(const std::shared_ptr<structure::Component> &e)
{
    const DeviceType type   = e->getDeviceType();
    const bool from_spectre = (tr::netlist_type_of(e) == net_spectre);
    // A component read from a SPICE dialect, or built without a device type (e.g. by
    // a script), is written as it is: SPICE in, SPICE out, as before translation existed.
    if (!from_spectre || (type == dev_unknown))
        return writeComponentAsIs(e);
    if (type == dev_other) {
        // A device of a `simulator lang=spice` block keeps its SPICE syntax.
        if (!tr::has_only_named_parameters(e))
            return writeComponentAsIs(e);
        writeComment(e, "Spectre device without an Eldo counterpart");
        return 0;
    }
    // The SPICE letter of the device goes in front of a name that does not start with it.
    const std::string name = tr::spice_name(e->getName(), type);
    if (name != e->getName())
        renames.emplace_back(e->getName(), name);
    ss << name;
    if (e->nodes) {
        for (const auto &node : e->nodes) {
            ss << ' ';
            node->accept(this);
        }
    }
    if (((type == dev_vsource) || (type == dev_isource)) && tr::has_spectre_source_syntax(e)) {
        writeSpectreSource(e);
        ss << '\n';
        return 0;
    }
    if (((type == dev_vcvs) || (type == dev_vccs) || (type == dev_cccs) || (type == dev_ccvs) || (type == dev_mutual_inductor)) &&
        tr::has_only_named_parameters(e)) {
        writeSpectreControlled(e, type);
        ss << '\n';
        return 0;
    }

    if (!e->getMaster().empty())
        ss << ' ' << e->getMaster();

    // The value of a resistor, capacitor or inductor read from Spectre keeps its name
    // (`r=1k`), which Eldo and HSPICE accept and Virtuoso writes for HSPICE: the 2427
    // tool finds the value of an element by that name.
    if (e->parameters) {
        for (const auto &parameter : e->parameters) {
            ss << ' ';
            quote_compound = true;
            parameter->accept(this);
            quote_compound = false;
        }
    }
    ss << '\n';
    return 0;
}

void EldoBackend::writeSpectreSource(const std::shared_ptr<structure::Component> &e)
{
    std::map<std::string, std::shared_ptr<structure::Value>> named;
    for (const auto &parameter : e->parameters) {
        if (!tr::is_positional(parameter))
            named[tr::parameter_name(parameter)] = parameter->getRight();
    }
    std::string type = "dc";
    if (named.count("type")) {
        auto identifier = std::dynamic_pointer_cast<structure::Identifier>(named["type"]);
        type = identifier ? utility::to_lower(identifier->getName()) : std::string();
    }
    if (named.count("dc")) {
        ss << " DC ";
        writeValue(named["dc"]);
    }
    if (named.count("mag")) {
        ss << " AC ";
        writeValue(named["mag"]);
        if (named.count("phase")) {
            ss << ' ';
            writeValue(named["phase"]);
        }
    }
    auto function = [&](const char *spice, std::initializer_list<const char *> arguments) {
        std::vector<const char *> list(arguments);
        size_t last = 0;
        for (size_t i = 0; i < list.size(); ++i) {
            if (named.count(list[i]))
                last = i + 1;
        }
        ss << ' ' << spice << '(';
        for (size_t i = 0; i < last; ++i) {
            if (i > 0)
                ss << ' ';
            if (named.count(list[i])) {
                writeSourceArgument(named[list[i]]);
            } else {
                ss << '0';
                warn(std::string("[EldoBackend] source `") + e->getName() + "`: `" + list[i] + "` not given, written as 0");
            }
        }
        ss << ')';
    };
    if (type == "pulse") {
        function("PULSE", { "val0", "val1", "delay", "rise", "fall", "width", "period" });
    } else if (type == "sine") {
        function("SIN", { "sinedc", "ampl", "freq", "delay", "damp", "sinephase" });
    } else if (type == "exp") {
        function("EXP", { "val0", "val1", "td1", "tau1", "td2", "tau2" });
    } else if (type == "pwl") {
        auto wave = named.count("wave") ? std::dynamic_pointer_cast<structure::ValueList>(named["wave"]) : nullptr;
        if (wave) {
            ss << " PWL(";
            for (size_t i = 0; i < wave->values.size(); ++i) {
                if (i > 0)
                    ss << ' ';
                writeSourceArgument(wave->values[i]);
            }
            ss << ')';
        } else {
            warn("[EldoBackend] source `" + e->getName() + "`: pwl without an inline `wave` list is not translated");
        }
    } else if (type != "dc") {
        warn("[EldoBackend] source `" + e->getName() + "`: Spectre waveform `" + type + "` is not translated, only its DC and AC values are");
    }
}

void EldoBackend::writeSpectreControlled(const std::shared_ptr<structure::Component> &e, DeviceType type)
{
    std::map<std::string, std::shared_ptr<structure::Value>> named;
    for (const auto &parameter : e->parameters) {
        if (!tr::is_positional(parameter))
            named[tr::parameter_name(parameter)] = parameter->getRight();
    }
    auto instance = [&](const char *key, DeviceType instance_type) {
        auto identifier = named.count(key) ? std::dynamic_pointer_cast<structure::Identifier>(named[key]) : nullptr;
        if (identifier)
            ss << ' ' << tr::spice_name(identifier->getName(), instance_type);
        else
            warn(std::string("[EldoBackend] `") + e->getName() + "`: `" + key + "` missing");
    };
    auto value = [&](std::initializer_list<const char *> keys) {
        for (const char *key : keys) {
            if (named.count(key)) {
                ss << ' ';
                writeValue(named[key]);
                return;
            }
        }
        warn("[EldoBackend] `" + e->getName() + "`: gain missing");
    };
    switch (type) {
    case dev_vcvs:
        value({ "gain" });
        break;
    case dev_vccs:
        value({ "gm" });
        break;
    case dev_cccs:
        instance("probe", dev_vsource);
        value({ "gain" });
        break;
    case dev_ccvs:
        instance("probe", dev_vsource);
        value({ "rm" });
        break;
    case dev_mutual_inductor:
        instance("ind1", dev_inductor);
        instance("ind2", dev_inductor);
        value({ "coupling", "k" });
        break;
    default:
        break;
    }
}

int EldoBackend::visitControlScope(const std::shared_ptr<structure::ControlScope> &e)
{
    if (e->getControlType() == ctrl_altergroup) {
        ss << ".alter " << e->getName() << "\n";
        ss << ind_increase;
        for (const auto &parameter : e->parameters) {
            ss << ".param ";
            parameter->accept(this);
            ss << '\n';
        }
        for (auto it : e->content) {
            it->accept(this);
        }
        ss << ind_decrease;
        ss << ".end\n";
    }
    return 0;
}

int EldoBackend::visitControl(const std::shared_ptr<structure::Control> &e) {
    if (tr::netlist_type_of(e) == net_spectre) {
        // A Spectre `options` statement always has a name; a nameless one is an Eldo
        // `.option` of a `simulator lang=spice` block, written as it is.
        if ((e->getControlType() == ctrl_option) && !e->getName().empty()) {
            // Spectre and Eldo share few option names: translate those, report the others.
            static const std::map<std::string, std::string> names = {
                { "reltol", "reltol" }, { "vabstol", "vntol" }, { "iabstol", "abstol" }, { "gmin", "gmin" },
                { "temp", "temp" }, { "tnom", "tnom" }, { "scale", "scale" }
            };
            std::vector<std::shared_ptr<structure::Parameter>> translated;
            for (const auto &parameter : e->parameters) {
                const std::string name = tr::parameter_name(parameter);
                if (names.count(name) && parameter->getRight())
                    translated.push_back(parameter);
                else
                    warn("[EldoBackend] Spectre option `" + (name.empty() ? std::string("?") : name) + "` has no Eldo counterpart: dropped");
            }
            if (!translated.empty()) {
                ss << ".option";
                for (const auto &parameter : translated) {
                    ss << ' ' << names.at(tr::parameter_name(parameter)) << '=';
                    writeValue(parameter->getRight());
                }
                ss << '\n';
            }
            return 0;
        }
        if (e->getControlType() == ctrl_none) {
            writeComment(e, "Spectre statement without an Eldo equivalent");
            return 0;
        }
    }
    if (e->getControlType() == ctrl_option) {
        ss << ".option";
    } else if (e->getControlType() == ctrl_save) {
        ss << ".save";
    } else if (e->getControlType() == ctrl_print) {
        ss << ".print";
    } else if (e->getControlType() == ctrl_plot) {
        ss << ".plot";
    } else if (e->getControlType() == ctrl_probe) {
        ss << ".probe";
    } else if (e->getControlType() == ctrl_temp) {
        ss << ".temp";
    } else if (e->getControlType() == ctrl_meas) {
        ss << ".meas";
    } else if (e->getControlType() == ctrl_param) {
        ss << ".param";
    }

    if (!e->getName().empty())
        ss << " " << e->getName();
    for (const auto &parameter : e->parameters) {
        ss << ' ';
        parameter->accept(this);
    }
    ss << '\n';
    return 0;
}

int EldoBackend::visitExpressionUnary(const std::shared_ptr<structure::ExpressionUnary> &e)
{
    ss << operator_to_string(e->getOperator());
    if (e->getValue()) {
        // -(a + b) must keep its parentheses.
        const bool parentheses = (std::dynamic_pointer_cast<const structure::Expression>(e->getValue()) != nullptr);
        if (parentheses)
            ss << '(';
        e->getValue()->accept(this);
        if (parentheses)
            ss << ')';
    }
    return 0;
}

int EldoBackend::visitExpression(const std::shared_ptr<structure::Expression> &e)
{
    const Operator op = e->getOperator();
    if (op == op_pow) {
        // `POW` is not an infix operator: use the function.
        ss << "pow(";
        if (e->getFirst())
            e->getFirst()->accept(this);
        ss << ", ";
        if (e->getSecond())
            e->getSecond()->accept(this);
        ss << ')';
        return 0;
    }
    if (e->getFirst()) {
        const bool parentheses = tr::needs_parentheses(e->getFirst(), op, false);
        if (parentheses)
            ss << '(';
        e->getFirst()->accept(this);
        if (parentheses)
            ss << ')';
        ss << ' ';
    }
    ss << operator_to_string(op);
    if (e->getSecond()) {
        ss << ' ';
        const bool parentheses = tr::needs_parentheses(e->getSecond(), op, true);
        if (parentheses)
            ss << '(';
        e->getSecond()->accept(this);
        if (parentheses)
            ss << ')';
    }
    return 0;
}

int EldoBackend::visitFunctionCall(const std::shared_ptr<structure::FunctionCall> &e)
{
    ss << e->getName() << '(';
    if (e->parameters) {
        size_t size = e->parameters.size(), i = 0;
        for (const auto &parameter : e->parameters) {
            parameter->accept(this);
            if (i++ < (size - 1))
                ss << ", ";
        }
    }
    ss << ')';
    return 0;
}

int EldoBackend::visitIdentifier(const std::shared_ptr<structure::Identifier> &e)
{
    if (!e->getName().empty())
        ss << e->getName();
    return 0;
}

// Includes and libraries are part of the netlist: the base visitor wrote nothing
// for them, so the lines vanished from the output.
int EldoBackend::visitInclude(const std::shared_ptr<structure::Include> &e)
{
    if ((e->getIncludeType() != inc_standard) && (e->getIncludeType() != inc_none)) {
        ss << "* [edacurry] not written: include of type " << include_type_to_plain_string(e->getIncludeType()) << " \"" << e->getPath() << "\"\n";
        warn("[EldoBackend] include of type " + include_type_to_plain_string(e->getIncludeType()) + " not written: " + e->getPath());
        return 0;
    }
    if (tr::netlist_type_of(e) == net_spectre)
        warn("[EldoBackend] `" + e->getPath() + "` is included by a Spectre netlist: it is probably in Spectre syntax");
    ss << ".include \"" << e->getPath() << "\"\n";
    return 0;
}

int EldoBackend::visitLibraryDef(const std::shared_ptr<structure::LibraryDef> &e)
{
    ss << ".lib " << e->getName() << '\n';
    ss << ind_increase;
    for (const auto &entry : e->content)
        entry->accept(this);
    ss << ind_decrease;
    ss << ".endl " << e->getName() << '\n';
    return 0;
}

int EldoBackend::visitLibrary(const std::shared_ptr<structure::Library> &e)
{
    ss << ".lib \"" << e->getPath() << "\"";
    if (!e->getName().empty())
        ss << ' ' << e->getName();
    ss << '\n';
    return 0;
}

int EldoBackend::writeSpectreModel(const std::shared_ptr<structure::Model> &e)
{
    const std::string master = utility::to_lower(e->getMaster());
    const DeviceType device  = spectre_model_to_device_type(master);
    std::string polarity;
    std::vector<std::shared_ptr<structure::Parameter>> parameters;
    for (const auto &parameter : e->parameters) {
        if (tr::parameter_name(parameter) == "type") {
            auto identifier = std::dynamic_pointer_cast<structure::Identifier>(parameter->getRight());
            polarity        = identifier ? utility::to_lower(identifier->getName()) : std::string();
        } else {
            parameters.push_back(parameter);
        }
    }
    std::string spice_type, level;
    if (device == dev_mosfet) {
        spice_type = (polarity == "p") ? "PMOS" : "NMOS";
        if ((master == "bsim3v3") || (master == "bsim3"))
            level = "49";
        else if (master == "bsim4")
            level = "54";
        else if ((master == "mos1") || (master == "mos2") || (master == "mos3"))
            level = master.substr(3);
        if (!level.empty())
            warn("[EldoBackend] model `" + e->getName() + "`: Spectre `" + master + "` written as LEVEL=" + level +
                 " (HSPICE numbering): check the level of your Eldo version");
    } else if (device == dev_diode) {
        spice_type = "D";
    } else if (device == dev_bjt) {
        spice_type = (polarity == "pnp") ? "PNP" : "NPN";
    } else if (device == dev_jfet) {
        spice_type = (polarity == "p") ? "PJF" : "NJF";
    } else if (device == dev_resistor) {
        spice_type = "R";
    } else if (device == dev_capacitor) {
        spice_type = "C";
    }
    if (spice_type.empty() || ((device == dev_mosfet) && level.empty())) {
        writeComment(e, "Spectre model type without an Eldo mapping");
        return 0;
    }
    ss << ".MODEL " << e->getName() << " " << spice_type << "(";
    if (!level.empty())
        ss << " LEVEL=" << level;
    for (const auto &parameter : parameters) {
        ss << ' ';
        parameter->accept(this);
    }
    ss << ")\n";
    return 0;
}

int EldoBackend::visitModel(const std::shared_ptr<structure::Model> &e)
{
    if ((tr::netlist_type_of(e) == net_spectre) && !tr::is_spice_model_type(e->getMaster()))
        return writeSpectreModel(e);
    // .MODEL pfet PMOS ( LEVEL = 8
    ss << ".MODEL " << e->getName() << " " << e->getMaster() << "(";
    for (const auto &parameter : e->parameters) {
        ss << ' ';
        parameter->accept(this);
    }
    ss << ")\n";
    return 0;
}

int EldoBackend::visitNode(const std::shared_ptr<structure::Node> &e)
{
    ss << e->getName();
    return 0;
}

int EldoBackend::visitUnsigned(const std::shared_ptr<structure::Number<unsigned>> &e)
{
    ss << e->getValue();
    if (!e->getUnit().empty() && !tr::unit_is_eldo_scale(e->getUnit()))
        ss << e->getUnit();
    return 0;
}

int EldoBackend::visitInt(const std::shared_ptr<structure::Number<int>> &e)
{
    ss << e->getValue();
    if (!e->getUnit().empty() && !tr::unit_is_eldo_scale(e->getUnit()))
        ss << e->getUnit();
    return 0;
}

int EldoBackend::visitDouble(const std::shared_ptr<structure::Number<double>> &e)
{
    ss << utility::format_double(e->getValue());
    if (!e->getUnit().empty() && !tr::unit_is_eldo_scale(e->getUnit()))
        ss << e->getUnit();
    return 0;
}

int EldoBackend::visitParameter(const std::shared_ptr<structure::Parameter> &e)
{
    // A compound value of a component parameter needs quotes; nested values do not.
    const bool quote = quote_compound;
    quote_compound   = false;
    if ((e->getType() == param_assign) || (e->getType() == param_arithmetic)) {
        if (e->getLeft() && !e->getHideName())
            e->getLeft()->accept(this);
        if (e->getRight()) {
            if (e->getLeft() && !e->getHideName())
                ss << '=';
            if (e->getType() == param_arithmetic)
                ss << '{';
            if (quote && (e->getType() != param_arithmetic))
                writeValue(e->getRight());
            else
                e->getRight()->accept(this);
            if (e->getType() == param_arithmetic)
                ss << '}';
        }
    } else if (e->getType() == param_tabular) {
        ss << "table ";
        auto table = std::dynamic_pointer_cast<const structure::ValueList>(e->getRight());
        if (table && (table->values.size() >= 2)) {
            for (size_t i = 0; i < table->values.size(); ++i) {
                table->values[i]->accept(this);
                if (i == 0)
                    ss << '=';
                else
                    ss << ' ';
            }
        }
    } else if (e->getType() == param_list) {
        if (e->getLeft())
            e->getLeft()->accept(this);
        ss << "(";
        auto table = std::dynamic_pointer_cast<const structure::ValueList>(e->getRight());
        for (size_t i = 0; table && (i < table->values.size()); ++i) {
            table->values[i]->accept(this);
            if (i < (table->values.size() - 1))
                ss << ' ';
        }
        ss << ')';
    } else if (e->getType() == param_no_equal) {
        if (e->getLeft())
            e->getLeft()->accept(this);
        if (e->getRight()) {
            if (e->getLeft())
                ss << " ";
            e->getRight()->accept(this);
        }
    }
    return 0;
}

int EldoBackend::visitSubckt(const std::shared_ptr<structure::Subckt> &e)
{
    ss << ".subckt " << e->getName();
    for (const auto &node : e->nodes) {
        ss << ' ';
        node->accept(this);
    }
    // Subcircuit parameters go on the header, after PARAM:, so that instances can
    // override them; written as `.param` lines in the body they could not be.
    if (e->parameters) {
        ss << " PARAM:";
        for (const auto &parameter : e->parameters) {
            ss << ' ';
            quote_compound = true;
            parameter->accept(this);
            quote_compound = false;
        }
    }
    ss << '\n';
    ss << ind_increase;
    for (const auto &entry : e->content) {
        entry->accept(this);
    }
    ss << ind_decrease;
    ss << ".ends " << e->getName() << '\n';
    return 0;
}

int EldoBackend::visitString(const std::shared_ptr<structure::String> &e)
{
    ss << e->getString();
    return 0;
}

int EldoBackend::visitValuePair(const std::shared_ptr<structure::ValuePair> &e)
{
    if (e->getFirst()) {
        e->getFirst()->accept(this);
    }
    ss << ',';
    if (e->getSecond()) {
        e->getSecond()->accept(this);
    }
    return 0;
}

int EldoBackend::visitValueList(const std::shared_ptr<structure::ValueList> &e)
{
    ss << delimiter_type_open_char(e->getDelimiterType());
    if (e->values) {
        size_t size = e->values.size(), i = 0;
        for (const auto &value : e->values) {
            value->accept(this);
            if (i++ < (size - 1))
                ss << ", ";
        }
    }
    ss << delimiter_type_close_char(e->getDelimiterType());
    return 0;
}

std::string write_eldo(const std::shared_ptr<structure::Object> &object)
{
    edacurry::backend::EldoBackend backend;
    object->accept(&backend);
    return backend.str();
}

} // namespace edacurry::backend
