/// @file spectre_backend.hpp
/// @author Nicola Dall'Ora (nicola.dallora@outlook.com)
/// @brief Header file for the Spectre backend implementation.
/// @details This file defines the SpectreBackend class, which is responsible
/// for generating Spectre netlists from the internal representation of circuits.
/// @date 2025-04-14

#pragma once

#include "edacurry/features/visitable_object.hpp"
#include "edacurry/enums.hpp"
#include "edacurry/structure/value.hpp"
#include "indented_stream.hpp"

#include <string>
#include <vector>

namespace edacurry::backend
{

/// @brief Backend for generating Spectre netlists, whatever dialect the tree was read from.
/// @details A tree read from Eldo/HSPICE is written as native Spectre where Spectre has
/// the same construct: `simulator lang=spectre insensitive=yes` (SPICE names are
/// case-insensitive), instances as `name (nodes) master param=value` with positional
/// values named (`r=`, `c=`, `area=`), sources and controlled sources translated. SPICE
/// model cards, analyses, options, includes and devices without a Spectre counterpart
/// are written in `simulator lang=spice` blocks, which Spectre reads as SPICE.
class SpectreBackend : public features::BaseVisitor
{
public:
SpectreBackend();

int visitCircuit(const std::shared_ptr<structure::Circuit> &e) override;
int visitAnalysis(const std::shared_ptr<structure::Analysis> &e) override;
int visitComponent(const std::shared_ptr<structure::Component> &e) override;
int visitControlScope(const std::shared_ptr<structure::ControlScope> &e) override;
int visitControl(const std::shared_ptr<structure::Control> &e) override;
int visitExpressionUnary(const std::shared_ptr<structure::ExpressionUnary> &e) override;
int visitExpression(const std::shared_ptr<structure::Expression> &e) override;
int visitFunctionCall(const std::shared_ptr<structure::FunctionCall> &e) override;
int visitIdentifier(const std::shared_ptr<structure::Identifier> &e) override;
int visitInclude(const std::shared_ptr<structure::Include> &e) override;
int visitLibraryDef(const std::shared_ptr<structure::LibraryDef> &e) override;
int visitLibrary(const std::shared_ptr<structure::Library> &e) override;
int visitModel(const std::shared_ptr<structure::Model> &e) override;
int visitNode(const std::shared_ptr<structure::Node> &e) override;
int visitUnsigned(const std::shared_ptr<structure::Number<unsigned>> &e) override;
int visitInt(const std::shared_ptr<structure::Number<int>> &e) override;
int visitDouble(const std::shared_ptr<structure::Number<double>> &e) override;
int visitParameter(const std::shared_ptr<structure::Parameter> &e) override;
int visitSubckt(const std::shared_ptr<structure::Subckt> &e) override;
int visitString(const std::shared_ptr<structure::String> &e) override;
int visitValuePair(const std::shared_ptr<structure::ValuePair> &e) override;
int visitValueList(const std::shared_ptr<structure::ValueList> &e) override;

inline auto str() const
{
    return ss.str();
}

/// @brief Warnings about what could not be written as native Spectre.
std::vector<std::string> getWarnings() const
{
    return warnings;
}

private:
    /// @brief Stream serializer for generating the Spectre netlist.
    IndentedStream ss;
    /// @brief Warnings about what could not be written as native Spectre.
    std::vector<std::string> warnings;
    /// @brief The statement that switches back to Spectre after a SPICE block.
    std::string spectre_lang = "simulator lang=spectre\n";

    void warn(const std::string &message);
    bool fromSpice(const std::shared_ptr<structure::Object> &object) const;
    DeviceType deviceType(const std::shared_ptr<structure::Component> &component) const;
    bool translatable(const std::shared_ptr<structure::Component> &component, DeviceType type) const;
    bool needsSpiceBlock(const std::shared_ptr<structure::Object> &object) const;
    template <typename List>
    void writeContent(const List &content);
    void writeSpice(const std::shared_ptr<structure::Object> &object);
    void writeSpiceWrapped(const std::shared_ptr<structure::Object> &object);
    void writeValue(const std::shared_ptr<structure::Value> &value);
    void writeNamed(const std::string &name, const std::shared_ptr<structure::Value> &value);
    int writeSpiceComponent(const std::shared_ptr<structure::Component> &e, DeviceType type);
};

/// @brief Generates a Spectre netlist from the given object.
/// @param object The object to serialize.
/// @return The Spectre netlist as a string.
std::string write_spectre(const std::shared_ptr<structure::Object> &object);

} // namespace edacurry::backend
