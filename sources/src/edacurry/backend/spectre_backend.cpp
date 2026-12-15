/// @file spectre_backend.cpp
/// @brief Backend for generating SPECTRE netlists.
/// @details This file implements the SpectreBackend class, which generates
/// Spectre netlists from the internal representation of circuits.
/// @date 2025-04-14
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// @copyright Copyright (c) 2025 Electronic Systems Design (ESD) Laboratory, University of Verona
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#include "edacurry/backend/spectre_backend.hpp"
#include "edacurry/backend/eldo_backend.hpp"
#include "edacurry/backend/translation.hpp"
#include "edacurry/classes.hpp"
#include "edacurry/utility/utility.hpp"

#include <iostream>
#include <map>
#include <set>

namespace edacurry::backend
{
namespace tr = translation;

namespace
{
/// @brief The parameters of a component read from a SPICE dialect, by role.
struct SpiceParameters {
    /// Values written without a name, in order (the Eldo `PARAM:` marker excluded).
    std::vector<std::shared_ptr<structure::Value>> positional;
    /// `name=value` parameters, and parameters whose name is hidden (Lyy/Lzz of K).
    std::vector<std::shared_ptr<structure::Parameter>> named;
    /// `DC 1.8`, `AC 1` (keyword and value).
    std::vector<std::shared_ptr<structure::Parameter>> keywords;
    /// `PULSE(...)`, `SIN(...)`, ... (name and list of values).
    std::vector<std::shared_ptr<structure::Parameter>> functions;
};

SpiceParameters classify(const std::shared_ptr<structure::Component> &component)
{
    SpiceParameters result;
    for (const auto &parameter : component->parameters) {
        if (parameter->getType() == param_list) {
            result.functions.push_back(parameter);
        } else if (parameter->getType() == param_no_equal) {
            result.keywords.push_back(parameter);
        } else if (parameter->getLeft() && parameter->getHideName()) {
            result.named.push_back(parameter);
        } else if (tr::is_positional(parameter)) {
            auto identifier = std::dynamic_pointer_cast<structure::Identifier>(parameter->getRight());
            if (identifier && (utility::to_lower(identifier->getName()) == "param:"))
                continue;
            result.positional.push_back(parameter->getRight());
        } else {
            result.named.push_back(parameter);
        }
    }
    return result;
}

/// @brief Spectre names of the arguments of the SPICE source functions.
const std::map<std::string, std::vector<std::string>> &source_functions()
{
    static const std::map<std::string, std::vector<std::string>> functions = {
        { "pulse", { "val0", "val1", "delay", "rise", "fall", "width", "period" } },
        { "sin", { "sinedc", "ampl", "freq", "delay", "damp", "sinephase" } },
        { "exp", { "val0", "val1", "td1", "tau1", "td2", "tau2" } },
        { "pwl", {} }
    };
    return functions;
}

/// @brief The terminals and the model of a SPICE bipolar transistor.
struct BjtTerminals {
    std::vector<std::string> nodes;
    std::string model;
    /// The parameters read as the substrate node and the model.
    std::set<const structure::Parameter *> consumed;
    bool known = false;
};

/// @brief Reads the nodes and the model of a SPICE bipolar transistor.
/// @details The Eldo frontend puts the optional substrate node among the nodes and the
/// model in the master. A tree built otherwise (by a script, or by an older frontend) may
/// still hold collector, base and emitter as nodes and the substrate node and the model
/// name as parameters without value: `Q1 c b e s LATPNP` gives the nodes c b e and the
/// parameters `s` and `LATPNP`. The last of them is the model, the one before it the
/// substrate. The tree is left as it is.
BjtTerminals bjt_terminals(const std::shared_ptr<structure::Component> &component)
{
    BjtTerminals result;
    for (const auto &node : component->nodes)
        result.nodes.push_back(node->getName());
    if (!component->getMaster().empty()) {
        result.model = component->getMaster();
        result.known = true;
        return result;
    }
    std::vector<std::shared_ptr<structure::Parameter>> flags;
    for (const auto &parameter : component->parameters) {
        auto identifier = std::dynamic_pointer_cast<structure::Identifier>(parameter->getLeft());
        if (identifier && !parameter->getRight() && !parameter->getHideName() && (parameter->getType() == param_assign) &&
            (utility::to_lower(identifier->getName()) != "off"))
            flags.push_back(parameter);
    }
    if ((flags.size() == 2) && (result.nodes.size() == 3)) {
        result.nodes.push_back(std::dynamic_pointer_cast<structure::Identifier>(flags[0]->getLeft())->getName());
        result.consumed.insert(flags[0].get());
        flags.erase(flags.begin());
    }
    if (flags.size() == 1) {
        result.model = std::dynamic_pointer_cast<structure::Identifier>(flags[0]->getLeft())->getName();
        result.consumed.insert(flags[0].get());
        result.known = true;
    }
    return result;
}

/// @brief The DC value, AC magnitude and AC phase of a SPICE source.
struct SourceValues {
    std::shared_ptr<structure::Value> dc, mag, phase;
    /// False if a value or a keyword of the source has no Spectre counterpart.
    bool complete = true;
};

/// @brief Reads the DC and AC values of a SPICE source.
/// @details The Eldo tree holds `DC 1.8` either as the keyword `DC` without value
/// followed by `1.8` as positional value, or as the keyword with its value; `DC=1.8`
/// is a named parameter. A positional value before any keyword is the DC value, and
/// the values after `AC` are the magnitude and the phase.
SourceValues source_values(const std::shared_ptr<structure::Component> &component)
{
    enum class Next { dc, mag, phase, none };
    SourceValues result;
    Next next = Next::dc;
    for (const auto &parameter : component->parameters) {
        if (parameter->getType() == param_list)
            continue; // the transient function
        if (tr::is_positional(parameter)) {
            if ((next == Next::dc) && !result.dc) {
                result.dc = parameter->getRight();
                next      = Next::none;
            } else if (next == Next::mag) {
                result.mag = parameter->getRight();
                next       = Next::phase;
            } else if (next == Next::phase) {
                result.phase = parameter->getRight();
                next         = Next::none;
            } else {
                result.complete = false;
            }
            continue;
        }
        const std::string keyword = tr::parameter_name(parameter);
        if (keyword == "dc") {
            result.dc = parameter->getRight();
            next      = result.dc ? Next::none : Next::dc;
        } else if (keyword == "ac") {
            result.mag = parameter->getRight();
            next       = result.mag ? Next::phase : Next::mag;
        } else if ((parameter->getType() != param_assign) || !parameter->getRight()) {
            result.complete = false; // e.g. DISTOF1, NOISE
        }
    }
    return result;
}
} // namespace

SpectreBackend::SpectreBackend()
    : ss(4, ' ')
{
    // Nothing to do.
}

void SpectreBackend::warn(const std::string &message)
{
    warnings.push_back(message);
    std::cerr << message << std::endl;
}

bool SpectreBackend::fromSpice(const std::shared_ptr<structure::Object> &object) const
{
    const NetlistType type = tr::netlist_type_of(object);
    return (type == net_eldo) || (type == net_spice);
}

DeviceType SpectreBackend::deviceType(const std::shared_ptr<structure::Component> &component) const
{
    DeviceType type = component->getDeviceType();
    // A component added by a script to a SPICE netlist: SPICE reads it from the name.
    if ((type == dev_unknown) && !component->getName().empty())
        type = spice_letter_to_device_type(component->getName()[0]);
    return type;
}

bool SpectreBackend::translatable(const std::shared_ptr<structure::Component> &component, DeviceType type) const
{
    const SpiceParameters p = classify(component);
    const bool source       = (type == dev_vsource) || (type == dev_isource);
    BjtTerminals bjt;
    if (type == dev_bjt) {
        bjt = bjt_terminals(component);
        if (!bjt.known)
            return false;
    }
    // A keyword without value (OFF, a flag) has no Spectre syntax; for a source, DC
    // and AC are read by source_values(), for a bipolar transistor the substrate and
    // the model by bjt_terminals().
    for (const auto &parameter : p.named) {
        const std::string name = tr::parameter_name(parameter);
        if (!parameter->getRight() && !(source && ((name == "dc") || (name == "ac"))) && !bjt.consumed.count(parameter.get()))
            return false;
    }
    switch (type) {
    case dev_resistor:
    case dev_capacitor:
    case dev_inductor:
    case dev_diode:
    case dev_bjt:
    case dev_jfet:
        return p.positional.size() <= 1 && p.keywords.empty() && p.functions.empty();
    case dev_mosfet:
    case dev_subckt_instance:
    case dev_tline:
        return p.positional.empty() && p.keywords.empty() && p.functions.empty();
    case dev_vsource:
    case dev_isource: {
        if (p.functions.size() > 1)
            return false;
        for (const auto &function : p.functions) {
            if (!source_functions().count(tr::parameter_name(function)))
                return false;
        }
        return source_values(component).complete;
    }
    case dev_vcvs:
    case dev_vccs:
        return (p.positional.size() == 3) && p.keywords.empty() && p.functions.empty() &&
               std::dynamic_pointer_cast<structure::Identifier>(p.positional[0]) &&
               std::dynamic_pointer_cast<structure::Identifier>(p.positional[1]);
    case dev_cccs:
    case dev_ccvs:
        return (p.positional.size() == 2) && p.keywords.empty() && p.functions.empty() &&
               std::dynamic_pointer_cast<structure::Identifier>(p.positional[0]);
    case dev_mutual_inductor:
        return (p.positional.size() == 1) && (p.named.size() >= 2);
    default:
        return false;
    }
}

bool SpectreBackend::needsSpiceBlock(const std::shared_ptr<structure::Object> &object) const
{
    if (!fromSpice(object))
        return false;
    if (auto component = utility::to<structure::Component>(object))
        return !translatable(component, deviceType(component));
    if (auto subckt = utility::to<structure::Subckt>(object)) {
        // A subcircuit with anything that must stay SPICE is written whole in SPICE:
        // the language switches then stay at the top level, where the Spectre frontend
        // reads them, and a Spectre instance can use a subcircuit defined in SPICE.
        for (const auto &child : subckt->content) {
            if (needsSpiceBlock(child))
                return true;
        }
        return false;
    }
    // An `.alter` group changes the netlist for a rerun: it has no Spectre counterpart.
    if (utility::to<structure::ControlScope>(object))
        return true;
    if (auto model = utility::to<structure::Model>(object))
        return tr::is_spice_model_type(model->getMaster());
    if (auto analysis = utility::to<structure::Analysis>(object))
        return analysis->getType().empty();
    if (auto control = utility::to<structure::Control>(object))
        return control->getControlType() != ctrl_param; // `parameters` is native Spectre
    return utility::to<structure::Include>(object) || utility::to<structure::Library>(object) ||
           utility::to<structure::LibraryDef>(object);
}

void SpectreBackend::writeSpice(const std::shared_ptr<structure::Object> &object)
{
    EldoBackend eldo;
    object->accept(&eldo);
    const std::string text = eldo.str();
    ss << text;
    warn("[SpectreBackend] written in a simulator lang=spice block: " + utility::trim(text.substr(0, text.find('\n')), " "));
}

void SpectreBackend::writeSpiceWrapped(const std::shared_ptr<structure::Object> &object)
{
    ss << "simulator lang=spice\n";
    writeSpice(object);
    ss << spectre_lang;
}

template <typename List>
void SpectreBackend::writeContent(const List &content)
{
    // Consecutive SPICE statements share one `simulator lang=spice` block.
    bool in_spice = false;
    for (const auto &object : content) {
        const bool spice = needsSpiceBlock(object);
        if (spice != in_spice) {
            ss << (spice ? std::string("simulator lang=spice\n") : spectre_lang);
            in_spice = spice;
        }
        if (spice)
            writeSpice(object);
        else
            object->accept(this);
    }
    if (in_spice)
        ss << spectre_lang;
}

int SpectreBackend::visitCircuit(const std::shared_ptr<structure::Circuit> &e)
{
    const bool root = (e->getName() == "spectre_top") || e->getParent().expired();
    if (root) {
        const bool spice_origin = (e->getNetlistType() == net_eldo) || (e->getNetlistType() == net_spice);
        if (spice_origin) {
            // SPICE names are case-insensitive: so must Spectre read them. The title
            // becomes a comment.
            std::string title = utility::trim(e->getTitle(), " *\t");
            ss << "// " << (title.empty() ? std::string("Netlist translated by EDACurry") : title) << "\n";
            spectre_lang = "simulator lang=spectre insensitive=yes\n";
            ss << spectre_lang;
        } else {
            ss << "simulator lang=spectre\n";
            // If the circuit has a title, print it at top-level
            if (!e->getTitle().empty()) {
                ss << e->getTitle() << "\n";
            }
        }

        // If the circuit has global nodes, emit them
        if (!e->nodes.empty()) {
            ss << "global";
            for (auto &node : e->nodes) {
                ss << " " << node->getName();
            }
            ss << "\n";
        }

        // If the circuit has any parameters, emit them as "parameters …" (Spectre format)
        if (e->parameters) {
            ss << "parameters";
            for (auto &param : e->parameters) {
                ss << ' ';
                param->accept(this);
            }
            ss << "\n";
        }

        // Visit all child objects (subcircuits, components, analyses, etc.)
        writeContent(e->content);
        return 0;
    }

    // Otherwise, treat this circuit as a Spectre subckt (trees of older versions).
    ss << "subckt " << e->getName();
    for (auto &node : e->nodes) {
        ss << ' ';
        node->accept(this);
    }
    ss << '\n';

    ss << ind_increase;
    // If the subckt has parameters, you can emit them
    if (e->parameters) {
        ss << "parameters ";
        bool first = true;
        for (auto &param : e->parameters) {
            if (!first) ss << ' ';
            param->accept(this);
            first = false;
        }
        ss << '\n';
    }

    // Subckt internals
    writeContent(e->content);

    ss << ind_decrease;
    ss << "ends " << e->getName() << "\n";
    return 0;
}

int SpectreBackend::visitAnalysis(const std::shared_ptr<structure::Analysis> &e)
{
    std::string name = e->getName();
    std::string type = e->getType();

    // An analysis read from a SPICE dialect: Spectre reads it as SPICE.
    if (type.empty() && fromSpice(e)) {
        writeSpiceWrapped(e);
        return 0;
    }
    // Check for ELDO-style special analysis types (backward compatibility)
    if ((name == "ac_parameter_driven") || (name == "ac_data_driven") ||
        (name == "ac_list_driven") || (name == "ac_adaptive")) {
        ss << ".ac";
    } else if ((name == "tran_point_driven") || (name == "tran_parameterized") ||
               (name == "tran_data_driven")) {
        ss << ".tran";
    } else {
        // Spectre-style analysis: name type param=value ...
        // Use the stored type, or default to "info" if not set
        if (type.empty()) {
            type = "info";
        }
        // Always write both name and type for Spectre format
        // Example: "tran tran stop=10n" or "myTran tran stop=10n"
        ss << name << ' ' << type;
    }
    for (const auto &parameter : e->parameters) {
        ss << ' ';
        parameter->accept(this);
    }

    // Handle nested content for sweep/montecarlo analyses
    if (e->content.size() > 0) {
        ss << " {\n";
        ss << ind_increase;
        for (const auto &child : e->content) {
            child->accept(this);
        }
        ss << ind_decrease;
        ss << "}\n";
    } else {
        ss << '\n';
    }
    return 0;
}

void SpectreBackend::writeValue(const std::shared_ptr<structure::Value> &value)
{
    if (!value)
        return;
    // A SPICE expression in quotes or braces is a plain Spectre expression.
    if (auto list = std::dynamic_pointer_cast<structure::ValueList>(value)) {
        const DelimiterType delimiter = list->getDelimiterType();
        if (((delimiter == dlm_apex) || (delimiter == dlm_curly)) && (list->values.size() == 1)) {
            auto inner             = list->values[0];
            const bool parentheses = tr::is_compound_value(inner);
            if (parentheses)
                ss << '(';
            inner->accept(this);
            if (parentheses)
                ss << ')';
            return;
        }
    }
    value->accept(this);
}

void SpectreBackend::writeNamed(const std::string &name, const std::shared_ptr<structure::Value> &value)
{
    ss << ' ' << name << '=';
    writeValue(value);
}

int SpectreBackend::writeSpiceComponent(const std::shared_ptr<structure::Component> &e, DeviceType type)
{
    if (!translatable(e, type)) {
        writeSpiceWrapped(e);
        return 0;
    }
    const SpiceParameters p = classify(e);
    ss << e->getName();

    // Nodes: the controlling nodes of E and G are written positionally in SPICE.
    std::vector<std::string> nodes;
    for (const auto &node : e->nodes)
        nodes.push_back(node->getName());
    // The substrate node and the model of a bipolar transistor (see bjt_terminals()).
    const BjtTerminals bjt = (type == dev_bjt) ? bjt_terminals(e) : BjtTerminals();
    if (type == dev_bjt)
        nodes = bjt.nodes;
    size_t first_value = 0;
    if ((type == dev_vcvs) || (type == dev_vccs)) {
        nodes.push_back(std::dynamic_pointer_cast<structure::Identifier>(p.positional[0])->getName());
        nodes.push_back(std::dynamic_pointer_cast<structure::Identifier>(p.positional[1])->getName());
        first_value = 2;
    }
    if (type != dev_mutual_inductor) {
        ss << " (";
        for (size_t i = 0; i < nodes.size(); ++i)
            ss << (i ? " " : "") << nodes[i];
        ss << ")";
    }

    // Master: the model or subcircuit, otherwise the Spectre primitive.
    const std::string primitive = device_type_to_spectre_primitive(type);
    if (!bjt.model.empty())
        ss << ' ' << bjt.model;
    else if (!e->getMaster().empty())
        ss << ' ' << e->getMaster();
    else if (!primitive.empty())
        ss << ' ' << primitive;

    switch (type) {
    case dev_resistor:
        if (!p.positional.empty())
            writeNamed("r", p.positional[0]);
        break;
    case dev_capacitor:
        if (!p.positional.empty())
            writeNamed("c", p.positional[0]);
        break;
    case dev_inductor:
        if (!p.positional.empty())
            writeNamed("l", p.positional[0]);
        break;
    case dev_diode:
    case dev_bjt:
    case dev_jfet:
        if (!p.positional.empty())
            writeNamed("area", p.positional[0]);
        break;
    case dev_vcvs:
        writeNamed("gain", p.positional[first_value]);
        break;
    case dev_vccs:
        writeNamed("gm", p.positional[first_value]);
        break;
    case dev_cccs:
    case dev_ccvs:
        ss << " probe=" << std::dynamic_pointer_cast<structure::Identifier>(p.positional[0])->getName();
        writeNamed((type == dev_cccs) ? "gain" : "rm", p.positional[1]);
        break;
    case dev_mutual_inductor: {
        // The coupled inductors are instance names (Lyy and Lzz in the Eldo tree).
        size_t index = 1;
        for (const auto &parameter : p.named) {
            if (parameter->getHideName() && (index <= 2)) {
                auto text = std::dynamic_pointer_cast<structure::String>(parameter->getRight());
                ss << " ind" << index++ << '=';
                if (text)
                    ss << text->getString();
                else if (parameter->getRight())
                    parameter->getRight()->accept(this);
            }
        }
        writeNamed("coupling", p.positional[0]);
        break;
    }
    case dev_vsource:
    case dev_isource: {
        // [DC] value, AC mag [phase], then the transient function.
        const SourceValues values = source_values(e);
        if (values.dc)
            writeNamed("dc", values.dc);
        if (values.mag)
            writeNamed("mag", values.mag);
        if (values.phase)
            writeNamed("phase", values.phase);
        for (const auto &function : p.functions) {
            const std::string name = tr::parameter_name(function);
            auto values            = std::dynamic_pointer_cast<structure::ValueList>(function->getRight());
            if (!values)
                continue;
            ss << " type=" << ((name == "sin") ? std::string("sine") : name);
            if (name == "pwl") {
                ss << " wave=[";
                for (size_t i = 0; i < values->values.size(); ++i) {
                    if (i)
                        ss << ' ';
                    writeValue(values->values[i]);
                }
                ss << ']';
                continue;
            }
            const auto &arguments = source_functions().at(name);
            for (size_t i = 0; (i < values->values.size()) && (i < arguments.size()); ++i)
                writeNamed(arguments[i], values->values[i]);
            if (values->values.size() > arguments.size())
                warn("[SpectreBackend] source `" + e->getName() + "`: extra arguments of " + name + " dropped");
        }
        break;
    }
    default:
        break;
    }

    // The other `name=value` parameters keep their names (Spectre reads them
    // case-insensitively, as the netlist header says).
    for (const auto &parameter : p.named) {
        if (parameter->getHideName() || bjt.consumed.count(parameter.get()))
            continue;
        const std::string name = tr::parameter_name(parameter);
        if (((type == dev_vsource) || (type == dev_isource)) && ((name == "dc") || (name == "ac")))
            continue; // written above
        ss << ' ';
        parameter->accept(this);
    }
    ss << '\n';
    return 0;
}

int SpectreBackend::visitComponent(const std::shared_ptr<structure::Component> &e)
{
    if (fromSpice(e))
        return writeSpiceComponent(e, deviceType(e));

    ss << e->getName(); // Component name (e.g., r1, r2)

    if (e->nodes) {
        ss << " ("; // Start parentheses for node connections
        for (size_t i = 0; i < e->nodes.size(); ++i) {
            if (i > 0) {
                ss << " "; // Add space between nodes
            }
            e->nodes[i]->accept(this); // Visit each node
        }
        ss << ")"; // Close parentheses
    }

    // The canonical form of a primitive has no master: write the Spectre primitive.
    const std::string primitive = device_type_to_spectre_primitive(e->getDeviceType());
    if (!e->getMaster().empty()) {
        ss << " " << e->getMaster(); // Add the master name if it is defined
    } else if (!primitive.empty()) {
        ss << " " << primitive;
    }
    // Resistor handling
    else if (!e->getName().empty() && (e->getName().front() == 'r' || e->getName().front() == 'R')) {
        // If the component name starts with 'r' or 'R', treat it as a resistor
        // In this case, the master name was not specified, so we use the
        // component name to derive the component type
        ss << " resistor";
    }
    // Capacitor handling
    else if (!e->getName().empty() && (e->getName().front() == 'c' || e->getName().front() == 'C')) {
        // If the component name starts with 'c' or 'C', treat it as a resistor
        // In this case, the master name was not specified, so we use the
        // component name to derive the component type
        ss << " capacitor";
    }

    if (e->parameters) {
        for (const auto &parameter : e->parameters) {
            ss << ' ';
            parameter->accept(this);
        }
    }

    ss << '\n'; // End the line
    return 0;
}

int SpectreBackend::visitControlScope(const std::shared_ptr<structure::ControlScope> &e)
{
    if (fromSpice(e)) {
        writeSpiceWrapped(e);
        return 0;
    }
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

int SpectreBackend::visitControl(const std::shared_ptr<structure::Control> &e)
{
    if (e->getControlType() == ctrl_param) {
        // Parameters local to a SPICE subcircuit: Spectre declares the parameters of
        // a subcircuit with `parameters` (an instance may override them in Spectre).
        ss << "parameters";
        for (const auto &parameter : e->parameters) {
            ss << ' ';
            parameter->accept(this);
        }
        ss << '\n';
        return 0;
    }
    if (fromSpice(e)) {
        writeSpiceWrapped(e);
        return 0;
    }
    if (e->getControlType() == ctrl_option) {
        // Spectre format: name options param=value ...
        if (!e->getName().empty())
            ss << e->getName() << " options";
        else
            ss << "options";
    } else if (e->getControlType() == ctrl_save) {
        ss << "save";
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
    }

    for (const auto &parameter : e->parameters) {
        ss << ' ';
        parameter->accept(this);
    }
    ss << '\n';
    return 0;
}

int SpectreBackend::visitExpressionUnary(const std::shared_ptr<structure::ExpressionUnary> &e)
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

int SpectreBackend::visitExpression(const std::shared_ptr<structure::Expression> &e)
{
    const Operator op = e->getOperator();
    if (op == op_pow) {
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
    if (op == op_mod)
        ss << '%';
    else if (op == op_xor)
        ss << '^';
    else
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

int SpectreBackend::visitFunctionCall(const std::shared_ptr<structure::FunctionCall> &e)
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

int SpectreBackend::visitIdentifier(const std::shared_ptr<structure::Identifier> &e)
{
    if (!e->getName().empty())
        ss << e->getName();
    return 0;
}

int SpectreBackend::visitInclude(const std::shared_ptr<structure::Include> &e)
{
    // A file included by a SPICE netlist is SPICE: Spectre must read it as such.
    if (fromSpice(e)) {
        writeSpiceWrapped(e);
        return 0;
    }
    ss << "include \"" << e->getPath() << "\"";
    // Emit include parameters (like section=tt)
    for (const auto &param : e->parameters) {
        ss << ' ';
        param->accept(this);
    }
    ss << "\n";
    return 0;
}

int SpectreBackend::visitLibraryDef(const std::shared_ptr<structure::LibraryDef> &e)
{
    if (fromSpice(e)) {
        writeSpiceWrapped(e);
        return 0;
    }
    return features::BaseVisitor::visitLibraryDef(e);
}

int SpectreBackend::visitLibrary(const std::shared_ptr<structure::Library> &e)
{
    if (fromSpice(e)) {
        writeSpiceWrapped(e);
        return 0;
    }
    return features::BaseVisitor::visitLibrary(e);
}

int SpectreBackend::visitModel(const std::shared_ptr<structure::Model> &e)
{
    // A SPICE model card (nmos, d, npn, ...): Spectre reads it as SPICE.
    if (tr::is_spice_model_type(e->getMaster())) {
        writeSpiceWrapped(e);
        return 0;
    }
    ss << "model " << e->getName() << " " << e->getMaster();
    for (const auto &parameter : e->parameters) {
        ss << ' ';
        parameter->accept(this);
    }
    ss << "\n";
    return 0;
}

int SpectreBackend::visitNode(const std::shared_ptr<structure::Node> &e)
{
    ss << e->getName();
    return 0;
}

// Numbers are stored already scaled: units are not written, since Spectre does not
// accept them after a number and the SPICE ones would change the value.
int SpectreBackend::visitUnsigned(const std::shared_ptr<structure::Number<unsigned>> &e)
{
    ss << e->getValue();
    return 0;
}

int SpectreBackend::visitInt(const std::shared_ptr<structure::Number<int>> &e)
{
    ss << e->getValue();
    return 0;
}

int SpectreBackend::visitDouble(const std::shared_ptr<structure::Number<double>> &e)
{
    ss << utility::format_double(e->getValue());
    return 0;
}

int SpectreBackend::visitParameter(const std::shared_ptr<structure::Parameter> &e)
{
    if ((e->getType() == param_assign) || (e->getType() == param_arithmetic)) {
        if (e->getLeft() && !e->getHideName())
            e->getLeft()->accept(this);
        if (e->getRight()) {
            if (e->getLeft() && !e->getHideName())
                ss << '=';
            // Spectre has no braces: a SPICE `{expr}` is a parenthesised expression.
            const bool parentheses = (e->getType() == param_arithmetic) && tr::is_compound_value(e->getRight());
            if (parentheses)
                ss << '(';
            writeValue(e->getRight());
            if (parentheses)
                ss << ')';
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

int SpectreBackend::visitSubckt(const std::shared_ptr<structure::Subckt> &e)
{
    // “subckt” with name and node list
    ss << "subckt " << e->getName();
    for (const auto &node : e->nodes) {
        ss << ' ';
        node->accept(this);
    }
    ss << '\n';

    ss << ind_increase;

    // If the subckt has any parameters, you can emit them
    if (!e->parameters.empty()) {
        ss << "parameters ";
        bool first = true;
        for (const auto &parameter : e->parameters) {
            if (!first) ss << ' ';
            parameter->accept(this);
            first = false;
        }
        ss << '\n';
    }

    // Subckt internals
    writeContent(e->content);

    ss << ind_decrease;
    // “ends subcktName”
    ss << "ends " << e->getName() << '\n';
    return 0;
}

int SpectreBackend::visitString(const std::shared_ptr<structure::String> &e)
{
    // Add quotes around string values for Spectre format
    ss << '"' << e->getString() << '"';
    return 0;
}

int SpectreBackend::visitValuePair(const std::shared_ptr<structure::ValuePair> &e)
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

int SpectreBackend::visitValueList(const std::shared_ptr<structure::ValueList> &e)
{
    // Spectre has no quoted or braced expressions: they become parentheses.
    DelimiterType delimiter = e->getDelimiterType();
    if ((delimiter == dlm_apex) || (delimiter == dlm_curly))
        delimiter = dlm_round;
    ss << delimiter_type_open_char(delimiter);
    if (e->values) {
        size_t size = e->values.size(), i = 0;
        for (const auto &value : e->values) {
            value->accept(this);
            if (i++ < (size - 1)) {
                // In Spectre, array elements (square brackets) are space-separated
                if (delimiter == DelimiterType::dlm_square)
                    ss << " ";
                else
                    ss << ", ";
            }
        }
    }
    ss << delimiter_type_close_char(delimiter);
    return 0;
}

std::string write_spectre(const std::shared_ptr<structure::Object> &object)
{
    if (!object) {
        std::cerr << "write_spectre: provided object is null (parsing failed)" << std::endl;
        return std::string("");
    }
    edacurry::backend::SpectreBackend backend;
    object->accept(&backend);
    return backend.str();
}

} // namespace edacurry::backend
