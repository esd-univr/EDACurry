/// @file translation.hpp
/// @brief Helpers shared by the backends to write a netlist in a dialect other than
/// the one it was read from.
/// @copyright Copyright (c) 2026 Electronic Systems Design (ESD) Laboratory, University of Verona
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#pragma once

#include "edacurry/classes.hpp"

#include <memory>
#include <string>

namespace edacurry::backend::translation
{
/// @brief Returns the dialect of the circuit that contains @p object.
/// @param object any object of the tree.
/// @return The netlist type of the closest enclosing circuit that has one, net_none otherwise.
NetlistType netlist_type_of(const std::shared_ptr<const structure::Object> &object);

/// @brief Tells whether Eldo would read @p unit as a scale factor.
/// @details The frontends store numbers already scaled, with the text left after the
/// scale factor as unit: `1pF` becomes 1e-12 with unit `F`. Written back as `1e-12F`,
/// Eldo reads `F` as femto. Such units must not be printed. The letters are those the
/// Eldo frontend reads as scale factors (t g k m u n p f, `meg` and `mil` start with m),
/// so a unit it keeps, such as the `A` of `0.05A`, is written back unchanged.
/// @param unit the unit of a number.
/// @return True if the unit starts with an Eldo scale factor.
bool unit_is_eldo_scale(const std::string &unit);

/// @brief Tells whether ngspice would read @p unit as a scale factor.
/// @details As unit_is_eldo_scale(), with the scale factors of ngspice, which also
/// reads `a` as atto: `0.05A` is 0.05e-18 for ngspice.
/// @param unit the unit of a number.
/// @return True if the unit starts with an ngspice scale factor.
bool unit_is_ngspice_scale(const std::string &unit);

/// @brief Tells whether an operand of a binary operator needs parentheses.
/// @param child the operand.
/// @param parent the operator.
/// @param right_operand true for the right operand.
/// @return True if, without parentheses, the operand would bind differently.
bool needs_parentheses(const std::shared_ptr<const structure::Value> &child, Operator parent, bool right_operand);

/// @brief Returns the lower-case name of a parameter.
/// @param parameter the parameter.
/// @return The name, empty if the parameter has none.
std::string parameter_name(const std::shared_ptr<const structure::Parameter> &parameter);

/// @brief Tells whether a parameter is positional, i.e. its value is written without a name.
/// @param parameter the parameter.
/// @return True if the parameter has no name or hides it.
bool is_positional(const std::shared_ptr<const structure::Parameter> &parameter);

/// @brief Returns the name of a component as a SPICE dialect must write it.
/// @details SPICE reads the device from the first letter of the name, so the letter of
/// the device type is added in front when the name does not start with it: Spectre
/// `I0` (a subcircuit instance) becomes `XI0`, as Virtuoso writes it for HSPICE.
/// @param name the name of the component.
/// @param type the device type.
/// @return The name to write.
std::string spice_name(const std::string &name, DeviceType type);

/// @brief Tells whether every parameter of a component is written `name=value`, as in
/// Spectre (`dc=1.8 type=pulse val1=1.8`, `probe=V1 gain=2`).
/// @details A positional value (`1.8`), a keyword without value (`DC`, `AC`) or a
/// function (`PULSE(...)`) is SPICE syntax, as found in a `simulator lang=spice` block.
/// @param component the component.
/// @return True if the component has at least one parameter and all are `name=value`.
bool has_only_named_parameters(const std::shared_ptr<const structure::Component> &component);

/// @brief Tells whether the parameters of a source follow the Spectre syntax
/// (`type=pulse`, `dc=`, `mag=`, `val0=`, `wave=[...]`, ...).
/// @param component the source.
/// @return True if the source has only `name=value` parameters (see has_only_named_parameters()).
bool has_spectre_source_syntax(const std::shared_ptr<const structure::Component> &component);

/// @brief Tells whether a value is an expression that SPICE needs inside braces or quotes.
/// @param value the value.
/// @return True for expressions and function calls.
bool is_compound_value(const std::shared_ptr<const structure::Value> &value);

/// @brief Tells whether a model master is a SPICE model type (nmos, pmos, d, npn, r, ...).
/// @param master the master of a model statement.
/// @return True if the master is a SPICE model type rather than a Spectre one.
bool is_spice_model_type(const std::string &master);

} // namespace edacurry::backend::translation
