/// @file ngspice_backend.hpp
/// @author Christian Checchetti (chris22checchetti@gmail.com)
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#pragma once

#include "edacurry/features/visitable_object.hpp"
#include "edacurry/enums.hpp"
#include "edacurry/structure/value.hpp"
#include "indented_stream.hpp"
#include <vector>
#include <string>
#include <utility>

namespace edacurry::backend
{
/// @brief Writes a netlist for ngspice, whatever dialect it was read from.
/// @details A tree read from Eldo/HSPICE is written as before. A tree read from
/// Spectre is translated: SPICE letters added to the names where needed (recorded in
/// getRenames()), Spectre sources and controlled sources rewritten in SPICE syntax,
/// model types mapped; what has no ngspice counterpart becomes a comment and a warning.
class NgspiceBackend : public features::BaseVisitor {
public:
    NgspiceBackend();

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
    /// @brief Writes `name=value`. Without this override the base visitor wrote the
    /// parameters of `.param`, `.subckt` and `.model` lines without the `=`.
    int visitParameter(const std::shared_ptr<structure::Parameter> &e) override;
    int visitParameter(const std::shared_ptr<structure::Parameter> &e, std::string passive_component_type);
    int visitSubckt(const std::shared_ptr<structure::Subckt> &e) override;
    int visitString(const std::shared_ptr<structure::String> &e) override;
    int visitValuePair(const std::shared_ptr<structure::ValuePair> &e) override;
    int visitValueList(const std::shared_ptr<structure::ValueList> &e) override;
    std::vector<std::string> getWarnings() const {return warnings;}
    /// @brief Instances written under another name (original, written), e.g. (I0, XI0).
    std::vector<std::pair<std::string, std::string>> getRenames() const {return renames;}

    inline auto str() const
    {
        return ss.str();
    }

    virtual ~NgspiceBackend() = default;

private:
    IndentedStream ss;
    std::vector<std::string> warnings {};
    std::vector<std::pair<std::string, std::string>> renames {};
    /// @brief Set while writing the parameters of a component read from Spectre:
    /// a parameter name used as value (`w=wn`) must be written `w={wn}` for ngspice.
    bool brace_identifiers = false;

    void warn(const std::string &message);
    void writeValue(const std::shared_ptr<structure::Value> &value);
    void writeComment(const std::shared_ptr<structure::Object> &object, const std::string &reason);
    int writeComponentAsIs(const std::shared_ptr<structure::Component> &e);
    void writeSpectreSource(const std::shared_ptr<structure::Component> &e);
    void writeSpectreControlled(const std::shared_ptr<structure::Component> &e, DeviceType type);
    int writeSpectreAnalysis(const std::shared_ptr<structure::Analysis> &e);
    int writeSpectreModel(const std::shared_ptr<structure::Model> &e);
    int writeSpectreOptions(const std::shared_ptr<structure::Control> &e);
};

std::pair<std::string, std::vector<std::string>> write_ngspice(const std::shared_ptr<structure::Object> &object);

} // namespace edacurry::backend
