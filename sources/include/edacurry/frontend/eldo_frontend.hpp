/// @file   eldo_frontend.hpp
/// @author Enrico Fraccaroli (enrico.fraccaroli@gmail.com), Nicola Dall'Ora (nicola.dallora@outlook.com)
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// @copyright Copyright (c) 2025 Electronic Systems Design (ESD) Laboratory, University of Verona
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
/// copy at http://opensource.org/licenses/MIT)

#pragma once

#include "antlr4-runtime.h"
#include "edacurry/structure/object.hpp"
#include "edacurry/factory.hpp"
#include "edacurry/structure/expression_unary.hpp"

#include <antlr4parser/ELDOParserBaseVisitor.h>

#include <map>
#include <set>

namespace edacurry::frontend
{
/// @brief This class is for parsing eldo netlists.
///
class ELDOFrontend : public ELDOParserBaseVisitor {
public:
    antlr4::CommonTokenStream &tokens;

    ELDOFrontend(antlr4::CommonTokenStream &_tokens)
        : tokens(_tokens),
          _stack(),
          _root(),
          _factory()
    {
    }

    ~ELDOFrontend() = default;

    antlrcpp::Any visitNetlist(ELDOParser::NetlistContext *ctx) override;

    antlrcpp::Any visitNetlist_title(ELDOParser::Netlist_titleContext *ctx) override;

    antlrcpp::Any visitInclude(ELDOParser::IncludeContext *ctx) override;

    antlrcpp::Any visitStandard_include(ELDOParser::Standard_includeContext *ctx) override;

    antlrcpp::Any visitVerilog_include(ELDOParser::Verilog_includeContext *ctx) override;

    antlrcpp::Any visitDspf_include(ELDOParser::Dspf_includeContext *ctx) override;

    antlrcpp::Any visitLibrary(ELDOParser::LibraryContext *ctx) override;

    antlrcpp::Any visitLibrary_key(ELDOParser::Library_keyContext *ctx) override;

    antlrcpp::Any visitLibrary_path(ELDOParser::Library_pathContext *ctx) override;

    antlrcpp::Any visitLibrary_name(ELDOParser::Library_nameContext *ctx) override;

    antlrcpp::Any visitLibrary_def(ELDOParser::Library_defContext *ctx) override;

    antlrcpp::Any visitLibrary_def_header(ELDOParser::Library_def_headerContext *ctx) override;

    antlrcpp::Any visitLibrary_def_content(ELDOParser::Library_def_contentContext *ctx) override;

    antlrcpp::Any visitLibrary_def_footer(ELDOParser::Library_def_footerContext *ctx) override;

    antlrcpp::Any visitSubckt(ELDOParser::SubcktContext *ctx) override;

    antlrcpp::Any visitSubckt_header(ELDOParser::Subckt_headerContext *ctx) override;

    antlrcpp::Any visitSubckt_content(ELDOParser::Subckt_contentContext *ctx) override;

    antlrcpp::Any visitSubckt_footer(ELDOParser::Subckt_footerContext *ctx) override;

    antlrcpp::Any visitAnalysis(ELDOParser::AnalysisContext *ctx) override;

    antlrcpp::Any visitAc(ELDOParser::AcContext *ctx) override;

    antlrcpp::Any visitAc_parameter_driven(ELDOParser::Ac_parameter_drivenContext *ctx) override;

    antlrcpp::Any visitAc_data_driven(ELDOParser::Ac_data_drivenContext *ctx) override;

    antlrcpp::Any visitAc_list_driven(ELDOParser::Ac_list_drivenContext *ctx) override;

    antlrcpp::Any visitAc_adaptive(ELDOParser::Ac_adaptiveContext *ctx) override;

    antlrcpp::Any visitAge(ELDOParser::AgeContext *ctx) override;

    antlrcpp::Any visitChecksoa(ELDOParser::ChecksoaContext *ctx) override;

    antlrcpp::Any visitDc(ELDOParser::DcContext *ctx) override;

    antlrcpp::Any visitDc_component_analysis(ELDOParser::Dc_component_analysisContext *ctx) override;

    antlrcpp::Any visitDc_source_analysis(ELDOParser::Dc_source_analysisContext *ctx) override;

    antlrcpp::Any visitDc_temperature_analysis(ELDOParser::Dc_temperature_analysisContext *ctx) override;

    antlrcpp::Any visitDc_parameter_analysis(ELDOParser::Dc_parameter_analysisContext *ctx) override;

    antlrcpp::Any visitDc_data_driven_analysis(ELDOParser::Dc_data_driven_analysisContext *ctx) override;

    antlrcpp::Any visitDchiz(ELDOParser::DchizContext *ctx) override;

    antlrcpp::Any visitDcmismatch(ELDOParser::DcmismatchContext *ctx) override;

    antlrcpp::Any visitDex(ELDOParser::DexContext *ctx) override;

    antlrcpp::Any visitDsp(ELDOParser::DspContext *ctx) override;

    antlrcpp::Any visitDspmod(ELDOParser::DspmodContext *ctx) override;

    antlrcpp::Any visitFour(ELDOParser::FourContext *ctx) override;

    antlrcpp::Any visitLstb(ELDOParser::LstbContext *ctx) override;

    antlrcpp::Any visitMc(ELDOParser::McContext *ctx) override;

    antlrcpp::Any visitNoise(ELDOParser::NoiseContext *ctx) override;

    antlrcpp::Any visitNoisetran(ELDOParser::NoisetranContext *ctx) override;

    antlrcpp::Any visitOp(ELDOParser::OpContext *ctx) override;

    antlrcpp::Any visitOp_selective(ELDOParser::Op_selectiveContext *ctx) override;

    antlrcpp::Any visitOp_time_based(ELDOParser::Op_time_basedContext *ctx) override;

    antlrcpp::Any visitOp_dc_based(ELDOParser::Op_dc_basedContext *ctx) override;

    antlrcpp::Any visitOptfour(ELDOParser::OptfourContext *ctx) override;

    antlrcpp::Any visitOptimize(ELDOParser::OptimizeContext *ctx) override;

    antlrcpp::Any visitOptnoise(ELDOParser::OptnoiseContext *ctx) override;

    antlrcpp::Any visitPz(ELDOParser::PzContext *ctx) override;

    antlrcpp::Any visitRamp(ELDOParser::RampContext *ctx) override;

    antlrcpp::Any visitSens(ELDOParser::SensContext *ctx) override;

    antlrcpp::Any visitSensac(ELDOParser::SensacContext *ctx) override;

    antlrcpp::Any visitSensparam(ELDOParser::SensparamContext *ctx) override;

    antlrcpp::Any visitSnf(ELDOParser::SnfContext *ctx) override;

    antlrcpp::Any visitSolve(ELDOParser::SolveContext *ctx) override;

    antlrcpp::Any visitSolve_parameter(ELDOParser::Solve_parameterContext *ctx) override;

    antlrcpp::Any visitSolve_object(ELDOParser::Solve_objectContext *ctx) override;

    antlrcpp::Any visitSolve_component(ELDOParser::Solve_componentContext *ctx) override;

    antlrcpp::Any visitTf(ELDOParser::TfContext *ctx) override;

    antlrcpp::Any visitTran(ELDOParser::TranContext *ctx) override;

    antlrcpp::Any visitTran_point_driven(ELDOParser::Tran_point_drivenContext *ctx) override;

    antlrcpp::Any visitTran_parameterized(ELDOParser::Tran_parameterizedContext *ctx) override;

    antlrcpp::Any visitTran_data_driven(ELDOParser::Tran_data_drivenContext *ctx) override;

    antlrcpp::Any visitWcase(ELDOParser::WcaseContext *ctx) override;

    antlrcpp::Any visitExtract(ELDOParser::ExtractContext *ctx) override;

    antlrcpp::Any visitGlobal(ELDOParser::GlobalContext *ctx) override;

    antlrcpp::Any visitModel(ELDOParser::ModelContext *ctx) override;

    antlrcpp::Any visitModel_lib(ELDOParser::Model_libContext *ctx) override;

    antlrcpp::Any visitModel_name(ELDOParser::Model_nameContext *ctx) override;

    antlrcpp::Any visitModel_master(ELDOParser::Model_masterContext *ctx) override;

    antlrcpp::Any visitModel_lib_type(ELDOParser::Model_lib_typeContext *ctx) override;

    antlrcpp::Any visitControl(ELDOParser::ControlContext *ctx) override;

    antlrcpp::Any visitAlter(ELDOParser::AlterContext *ctx) override;

    antlrcpp::Any visitAlter_definition(ELDOParser::Alter_definitionContext *ctx) override;

    antlrcpp::Any visitAlter_header(ELDOParser::Alter_headerContext *ctx) override;

    antlrcpp::Any visitAlter_content(ELDOParser::Alter_contentContext *ctx) override;

    antlrcpp::Any visitAlter_footer(ELDOParser::Alter_footerContext *ctx) override;

    antlrcpp::Any visitSave(ELDOParser::SaveContext *ctx) override;

    antlrcpp::Any visitSave_file(ELDOParser::Save_fileContext *ctx) override;

    antlrcpp::Any visitSave_when(ELDOParser::Save_whenContext *ctx) override;

    antlrcpp::Any visitOption(ELDOParser::OptionContext *ctx) override;

    antlrcpp::Any visitNodeset(ELDOParser::NodesetContext *ctx) override;

    antlrcpp::Any visitCall_tcl(ELDOParser::Call_tclContext *ctx) override;

    antlrcpp::Any visitCall_tcl_when(ELDOParser::Call_tcl_whenContext *ctx) override;

    antlrcpp::Any visitUse_tcl(ELDOParser::Use_tclContext *ctx) override;

    antlrcpp::Any visitDefmac(ELDOParser::DefmacContext *ctx) override;

    antlrcpp::Any visitChrent(ELDOParser::ChrentContext *ctx) override;

    antlrcpp::Any visitChrent_behaviour(ELDOParser::Chrent_behaviourContext *ctx) override;

    antlrcpp::Any visitChrent_point(ELDOParser::Chrent_pointContext *ctx) override;

    antlrcpp::Any visitChrent_pair(ELDOParser::Chrent_pairContext *ctx) override;

    antlrcpp::Any visitIc(ELDOParser::IcContext *ctx) override;

    antlrcpp::Any visitIc_content(ELDOParser::Ic_contentContext *ctx) override;

    antlrcpp::Any visitIc_subckt(ELDOParser::Ic_subcktContext *ctx) override;

    antlrcpp::Any visitPrint(ELDOParser::PrintContext *ctx) override;

    antlrcpp::Any visitPlot(ELDOParser::PlotContext *ctx) override;

    antlrcpp::Any visitFfile(ELDOParser::FfileContext *ctx) override;

    antlrcpp::Any visitFfile_tabulation(ELDOParser::Ffile_tabulationContext *ctx) override;

    antlrcpp::Any visitFfile_singleline(ELDOParser::Ffile_singlelineContext *ctx) override;

    antlrcpp::Any visitFfile_unit(ELDOParser::Ffile_unitContext *ctx) override;

    antlrcpp::Any visitFfile_storage_format(ELDOParser::Ffile_storage_formatContext *ctx) override;

    antlrcpp::Any visitProbe(ELDOParser::ProbeContext *ctx) override;

    antlrcpp::Any visitDefwave(ELDOParser::DefwaveContext *ctx) override;

    antlrcpp::Any visitTemp(ELDOParser::TempContext *ctx) override;

    antlrcpp::Any visitMeas(ELDOParser::MeasContext *ctx) override;

    antlrcpp::Any visitMeas_info(ELDOParser::Meas_infoContext *ctx) override;

    antlrcpp::Any visitMeas_vect(ELDOParser::Meas_vectContext *ctx) override;

    antlrcpp::Any visitMeas_catvect(ELDOParser::Meas_catvectContext *ctx) override;

    antlrcpp::Any visitMeas_label_name(ELDOParser::Meas_label_nameContext *ctx) override;

    antlrcpp::Any visitMeas_configuration(ELDOParser::Meas_configurationContext *ctx) override;

    antlrcpp::Any visitMeas_find(ELDOParser::Meas_findContext *ctx) override;

    antlrcpp::Any visitMeas_at(ELDOParser::Meas_atContext *ctx) override;

    antlrcpp::Any visitMeas_when(ELDOParser::Meas_whenContext *ctx) override;

    antlrcpp::Any visitMeas_derivative(ELDOParser::Meas_derivativeContext *ctx) override;

    antlrcpp::Any visitMeas_param(ELDOParser::Meas_paramContext *ctx) override;

    antlrcpp::Any visitMeas_trig(ELDOParser::Meas_trigContext *ctx) override;

    antlrcpp::Any visitMeas_targ(ELDOParser::Meas_targContext *ctx) override;

    antlrcpp::Any visitConnect(ELDOParser::ConnectContext *ctx) override;

    antlrcpp::Any visitGlobal_declarations(ELDOParser::Global_declarationsContext *ctx) override;

    antlrcpp::Any visitComponent(ELDOParser::ComponentContext *ctx) override;

    antlrcpp::Any visitComponent_type(ELDOParser::Component_typeContext *ctx) override;

    antlrcpp::Any visitComponent_attribute(ELDOParser::Component_attributeContext *ctx) override;

    antlrcpp::Any visitComponent_value(ELDOParser::Component_valueContext *ctx) override;

    antlrcpp::Any visitComponent_parameter_list(ELDOParser::Component_parameter_listContext *ctx) override;

    antlrcpp::Any visitComponent_analysis(ELDOParser::Component_analysisContext *ctx) override;

    antlrcpp::Any visitComponent_positional_keywork(ELDOParser::Component_positional_keyworkContext *ctx) override;

    antlrcpp::Any visitComponent_pin_list(ELDOParser::Component_pin_listContext *ctx) override;

    antlrcpp::Any visitComponent_port_list(ELDOParser::Component_port_listContext *ctx) override;

    antlrcpp::Any visitComponent_net_list(ELDOParser::Component_net_listContext *ctx) override;

    antlrcpp::Any visitComponent_coupling_list(ELDOParser::Component_coupling_listContext *ctx) override;

    antlrcpp::Any visitComponent_table(ELDOParser::Component_tableContext *ctx) override;

    antlrcpp::Any visitComponent_value_list(ELDOParser::Component_value_listContext *ctx) override;

    antlrcpp::Any visitInterp_type(ELDOParser::Interp_typeContext *ctx) override;

    antlrcpp::Any visitResistor(ELDOParser::ResistorContext *ctx) override;

    antlrcpp::Any visitCapacitor(ELDOParser::CapacitorContext *ctx) override;

    antlrcpp::Any visitInductor(ELDOParser::InductorContext *ctx) override;

    antlrcpp::Any visitCoupled_inductor(ELDOParser::Coupled_inductorContext *ctx) override;

    antlrcpp::Any visitDiffusion_resistor(ELDOParser::Diffusion_resistorContext *ctx) override;

    antlrcpp::Any visitTransmission_line(ELDOParser::Transmission_lineContext *ctx) override;

    antlrcpp::Any visitLossy_transmission_line(ELDOParser::Lossy_transmission_lineContext *ctx) override;

    antlrcpp::Any visitLtl_w_model(ELDOParser::Ltl_w_modelContext *ctx) override;

    antlrcpp::Any visitLtl_u_model(ELDOParser::Ltl_u_modelContext *ctx) override;

    antlrcpp::Any visitJunction_diode(ELDOParser::Junction_diodeContext *ctx) override;

    antlrcpp::Any visitBjt(ELDOParser::BjtContext *ctx) override;

    antlrcpp::Any visitJfet(ELDOParser::JfetContext *ctx) override;

    antlrcpp::Any visitMosfet(ELDOParser::MosfetContext *ctx) override;

    antlrcpp::Any visitSubckt_instance(ELDOParser::Subckt_instanceContext *ctx) override;

    antlrcpp::Any visitIvsource(ELDOParser::IvsourceContext *ctx) override;

    antlrcpp::Any visitIcsource(ELDOParser::IcsourceContext *ctx) override;

    antlrcpp::Any visitVcvs(ELDOParser::VcvsContext *ctx) override;

    antlrcpp::Any visitCccs(ELDOParser::CccsContext *ctx) override;

    antlrcpp::Any visitVccs(ELDOParser::VccsContext *ctx) override;

    antlrcpp::Any visitCcvs(ELDOParser::CcvsContext *ctx) override;

    antlrcpp::Any visitNoise_function(ELDOParser::Noise_functionContext *ctx) override;

    antlrcpp::Any visitSw(ELDOParser::SwContext *ctx) override;

    antlrcpp::Any visitOperational_amplifier(ELDOParser::Operational_amplifierContext *ctx) override;

    antlrcpp::Any visitTwo_input_gate(ELDOParser::Two_input_gateContext *ctx) override;

    antlrcpp::Any visitEnd(ELDOParser::EndContext *ctx) override;

    antlrcpp::Any visitExpression(ELDOParser::ExpressionContext *ctx) override;

    antlrcpp::Any visitExpression_unary(ELDOParser::Expression_unaryContext *ctx) override;

    antlrcpp::Any visitExpression_function_call(ELDOParser::Expression_function_callContext *ctx) override;

    antlrcpp::Any visitExpression_list(ELDOParser::Expression_listContext *ctx) override;

    antlrcpp::Any visitExpression_operator(ELDOParser::Expression_operatorContext *ctx) override;

    antlrcpp::Any visitExpression_atom(ELDOParser::Expression_atomContext *ctx) override;

    antlrcpp::Any visitNode_mapping(ELDOParser::Node_mappingContext *ctx) override;

    antlrcpp::Any visitNode(ELDOParser::NodeContext *ctx) override;

    antlrcpp::Any visitParameter(ELDOParser::ParameterContext *ctx) override;

    antlrcpp::Any visitParameter_lhs(ELDOParser::Parameter_lhsContext *ctx) override;

    antlrcpp::Any visitParameter_rhs(ELDOParser::Parameter_rhsContext *ctx) override;

    antlrcpp::Any visitFilepath(ELDOParser::FilepathContext *ctx) override;

    antlrcpp::Any visitFilepath_element(ELDOParser::Filepath_elementContext *ctx) override;

    std::shared_ptr<structure::Object> getRoot() const
    {
        return _root;
    }

    /// @brief Gives every expression of the parsed netlist the structure its operators imply.
    /// @details The grammar reads every binary operator at the same level and to the
    /// right (`x*y+z` as x*(y+z), `x-y-z` as x-(y-z)), a sign as applying to all that
    /// follows (`-x+y` as -(x+y)), and `(t-25)` as the list (t, -25). Writing such a
    /// tree back token by token gives the original text, but any backend that writes it
    /// by its structure (another dialect, or parentheses where precedence needs them)
    /// changes its meaning. This rebuilds each chain of binary operators with the
    /// usual precedence and associativity, applies a sign to its own operand only, and
    /// turns the list items that were a subtraction back into one.
    void normalizeExpressions();

private:
    /// @brief The signs that follow an operand and are not the sign of a list item:
    /// in `(t-25)` and `(t - 25)` the minus is a subtraction, in `PWL(0 0 1n -1)` it is
    /// the sign of the last value.
    std::map<const structure::Value *, Operator> _binary_signs;

    /// @brief The stack of objects.
    /// @return std::vector<std::shared_ptr<structure::Object> >
    std::vector<std::shared_ptr<structure::Object> > _stack;

    /// @brief The root object of the netlist.
    std::shared_ptr<structure::Object> _root;

    /// @brief The factory used to create objects.
    Factory _factory;

    /// @brief Returns the current object on the top of the stack.
    /// @return structure::Object*
    std::shared_ptr<structure::Object> back() const;

    /// @brief Pushes the node to the stack.
    /// @param node
    /// @return void
    void push(const std::shared_ptr<structure::Object> &node);

    /// @brief Pops the node from the stack.
    /// @return structure::Object*
    std::shared_ptr<structure::Object> pop();

    /// @brief Adds the node to the parent object.
    /// @param node
    /// @return void
    void add_to_parent(const std::shared_ptr<structure::Object> &node);

    /// @brief Advances the visit to the next node.
    /// @param ctx the parser rule context.
    /// @param node the current node.
    /// @return antlrcpp::Any
    antlrcpp::Any advance_visit(antlr4::ParserRuleContext *ctx, const std::shared_ptr<structure::Object> &node);
};

/// @brief Parses the ELDO file at the given path and returns the root object.
/// @param path the path to the ELDO file.
/// @return a shared pointer to the root object of the parsed netlist.
std::shared_ptr<edacurry::structure::Object> parse_eldo(const std::string &path);

/// @brief Parses ELDO (SPICE) text and returns the root object, as parse_eldo() does for a file.
/// @param content the netlist text; as in a file, its first line is the title.
/// @return a shared pointer to the root object of the parsed netlist.
std::shared_ptr<edacurry::structure::Object> parse_eldo_string(const std::string &content);

} // namespace edacurry::frontend
