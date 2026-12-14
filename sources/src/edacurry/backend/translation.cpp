/// @file translation.cpp
/// @brief Helpers shared by the backends to write a netlist in a dialect other than
/// the one it was read from.
/// @copyright Copyright (c) 2026 Electronic Systems Design (ESD) Laboratory, University of Verona
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#include "edacurry/backend/translation.hpp"
#include "edacurry/utility/utility.hpp"

#include <cctype>
#include <cstring>
#include <set>

namespace edacurry::backend::translation
{
NetlistType netlist_type_of(const std::shared_ptr<const structure::Object> &object)
{
    auto current = std::const_pointer_cast<structure::Object>(object);
    while (current) {
        if (auto circuit = std::dynamic_pointer_cast<structure::Circuit>(current)) {
            if (circuit->getNetlistType() != net_none)
                return circuit->getNetlistType();
        }
        current = current->getParent().lock();
    }
    return net_none;
}

namespace
{
bool unit_starts_with(const std::string &unit, const char *letters)
{
    if (unit.empty())
        return false;
    const char c = static_cast<char>(std::tolower(static_cast<unsigned char>(unit[0])));
    return std::strchr(letters, c) != nullptr;
}
} // namespace

bool unit_is_eldo_scale(const std::string &unit)
{
    return unit_starts_with(unit, "tgkmunpf");
}

bool unit_is_ngspice_scale(const std::string &unit)
{
    return unit_starts_with(unit, "tgkmunpfa");
}

bool needs_parentheses(const std::shared_ptr<const structure::Value> &child, Operator parent, bool right_operand)
{
    auto expression = std::dynamic_pointer_cast<const structure::Expression>(child);
    if (!expression)
        return false;
    const int child_precedence  = operator_precedence(expression->getOperator());
    const int parent_precedence = operator_precedence(parent);
    if (child_precedence != parent_precedence)
        return child_precedence < parent_precedence;
    // Same precedence: `**` groups from the right, the others from the left, so
    // a-(b-c) and a/(b*c) keep their parentheses, (a-b)-c does not need them.
    if (parent == op_pow)
        return !right_operand;
    return right_operand && (parent != op_plus) && (parent != op_mult);
}

std::string parameter_name(const std::shared_ptr<const structure::Parameter> &parameter)
{
    if (!parameter)
        return std::string();
    auto identifier = std::dynamic_pointer_cast<const structure::Identifier>(parameter->getLeft());
    return identifier ? utility::to_lower(identifier->getName()) : std::string();
}

bool is_positional(const std::shared_ptr<const structure::Parameter> &parameter)
{
    return parameter && (!parameter->getLeft() || parameter->getHideName());
}

std::string spice_name(const std::string &name, DeviceType type)
{
    const char letter = device_type_to_spice_letter(type);
    if (letter == '\0')
        return name;
    if (!name.empty() && (std::toupper(static_cast<unsigned char>(name[0])) == letter))
        return name;
    return std::string(1, letter) + name;
}

bool has_only_named_parameters(const std::shared_ptr<const structure::Component> &component)
{
    bool named = false;
    for (const auto &parameter : component->parameters) {
        if (is_positional(parameter) || (parameter->getType() != param_assign) || !parameter->getRight())
            return false;
        named = true;
    }
    return named;
}

bool has_spectre_source_syntax(const std::shared_ptr<const structure::Component> &component)
{
    return has_only_named_parameters(component);
}

bool is_compound_value(const std::shared_ptr<const structure::Value> &value)
{
    return std::dynamic_pointer_cast<const structure::Expression>(value) ||
           std::dynamic_pointer_cast<const structure::ExpressionUnary>(value) ||
           std::dynamic_pointer_cast<const structure::FunctionCall>(value);
}

bool is_spice_model_type(const std::string &master)
{
    static const std::set<std::string> types = {
        "nmos", "pmos", "d", "npn", "pnp", "njf", "pjf", "r", "c", "l", "sw", "csw", "nmf", "pmf",
        "lpnp", "res", "cap", "ind", "opa", "logic", "modfas"
    };
    return types.count(utility::to_lower(master)) != 0;
}

} // namespace edacurry::backend::translation
