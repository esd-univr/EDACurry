/// @file   spectre_frontend.cpp
/// @author Enrico Fraccaroli (enrico.fraccaroli@gmail.com)
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// @copyright Copyright (c) 2025 Electronic Systems Design (ESD) Laboratory, University of Verona
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#include <iostream>
#include "edacurry/frontend/spectre_frontend.hpp"
#include "edacurry/frontend/eldo_frontend.hpp"
#include "edacurry/utility/logging.hpp"
#include "edacurry/utility/utility.hpp"
#include "edacurry/classes.hpp"
#include "edacurry/enums.hpp"
#include <cctype>
#include <algorithm>
#include <string>
#include <vector>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <unistd.h>

#include "antlr4parser/SPECTREParser.h"
#include "antlr4parser/SPECTRELexer.h"

using antlrcpp::Any;
using namespace std;

// Define EDACURRY_SPECTRE_TRACE to follow the visit on the standard error.
#ifdef EDACURRY_SPECTRE_TRACE
#define TRACE_VISIT(name) std::cerr << "[TRACE] Visiting " << name << " : " << (ctx ? ctx->getText().substr(0, 50) : "null") << std::endl;
#else
#define TRACE_VISIT(name)
#endif

// Helper macro for analysis visitors that support "type type" pattern (e.g., "tran tran", "dc dc")
// TOKEN_METHOD is the method to get the token list (e.g., TRAN, DC, SP)
// type_str is the analysis type as a string (e.g., "tran", "dc", "sp")
#define VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, TOKEN_METHOD, type_str) \
    do { \
        std::string name; \
        if (ctx->ID()) { \
            name = ctx->ID()->getText(); \
        } else if (ctx->TOKEN_METHOD().size() > 1) { \
            name = ctx->TOKEN_METHOD(0)->getText(); \
        } else { \
            name = type_str; \
        } \
        auto analysis = _factory.analysis(name, type_str); \
        return this->advance_visit(ctx, analysis); \
    } while(0)

namespace edacurry::frontend {

/// @brief Strips quotes from the beginning and end of a string.
std::string strip_quotes(const std::string &s)
{
    if (s.length() >= 2) {
        if ((s.front() == '"' && s.back() == '"') || (s.front() == '\'' && s.back() == '\''))
            return s.substr(1, s.length() - 2);
    }
    return s;
}

/// @brief Converts a filepath context to a string.
std::string to_string(SPECTREParser::FilepathContext *ctx)
{
    if (ctx == nullptr) return "";
    return strip_quotes(ctx->getText());
}

/// @brief Parses a terminal node representing a number with an optional SI unit suffix.
/// @details Spectre scale factors: T G M(ega) K k, % c (centi) m(illi) u n p f a.
/// `M` is mega and `m` is milli, as in Spectre; `meg` (any case) is accepted as mega.
/// Letters after the scale factor are ignored, as Spectre does with units.
std::shared_ptr<structure::Value> to_number(antlr4::tree::TerminalNode *ctx, Factory &factory)
{
    if (!ctx) return nullptr;
    std::string s = ctx->getText();
    if (s.empty()) return nullptr;

    try {
        size_t processed_chars = 0;
        double value = std::stod(s, &processed_chars);

        if (processed_chars < s.length()) {
            const std::string suffix = s.substr(processed_chars);
            int exponent             = 0;
            if (utility::to_lower(suffix.substr(0, 3)) == "meg") {
                exponent = 6;
            } else if (!suffix.empty()) {
                switch (suffix[0]) {
                    case 'T': case 't': exponent = 12; break;
                    case 'G': case 'g': exponent = 9; break;
                    case 'M': exponent = 6; break;
                    case 'K': case 'k': exponent = 3; break;
                    case '%': exponent = -2; break;
                    case 'c': exponent = -2; break;
                    case 'm': exponent = -3; break;
                    case 'U': case 'u': exponent = -6; break;
                    case 'N': case 'n': exponent = -9; break;
                    case 'P': case 'p': exponent = -12; break;
                    case 'F': case 'f': exponent = -15; break;
                    case 'a': exponent = -18; break;
                    default: break;
                }
            }
            // The factor goes into the decimal exponent, so the value is rounded once
            // (see utility::scale_decimal).
            if (exponent != 0)
                value = utility::scale_decimal(s.substr(0, processed_chars), exponent);
        }
        return factory.number<double>(value);
    } catch (...) {
        return nullptr;
    }
}

/// @brief Converts an operator string to its corresponding Operator enum.
Operator to_operator_internal(const std::string &op_str)
{
    static const std::map<std::string, Operator> op_map = {
        { "+", Operator::op_plus }, { "-", Operator::op_minus },
        { "*", Operator::op_mult }, { "/", Operator::op_div },
        { "%", Operator::op_mod }, { "==", Operator::op_eq },
        { "!=", Operator::op_neq }, { "<", Operator::op_lt },
        { "<=", Operator::op_le }, { ">", Operator::op_gt },
        { ">=", Operator::op_ge }, { "&&", Operator::op_and },
        { "||", Operator::op_or }, { "!", Operator::op_not },
        { "&", Operator::op_band }, { "|", Operator::op_bor },
        { "^", Operator::op_xor }, { "^^", Operator::op_xor },
        { "**", Operator::op_pow }, { "<<", Operator::op_bsl },
        { ">>", Operator::op_bsr }
    };
    auto it = op_map.find(op_str);
    if (it != op_map.end()) {
        return it->second;
    }
    std::string lower_op = utility::to_lower(op_str);
    if (lower_op == "and") return Operator::op_and;
    if (lower_op == "or") return Operator::op_or;
    if (lower_op == "not") return Operator::op_not;
    throw std::runtime_error("Unknown operator: " + op_str);
}

SPECTREFrontend::SPECTREFrontend(antlr4::CommonTokenStream &_tokens)
    : tokens(_tokens), _stack(), _root(), _factory() {}

/// === Top-level netlist and hierarchy ===
Any SPECTREFrontend::visitNetlist(SPECTREParser::NetlistContext *ctx) {
    auto circuit = _factory.circuit("spectre_top", "");
    _root = circuit;
    this->push(circuit);
    visitChildren(ctx);
    this->pop();
    return circuit;
}

Any SPECTREFrontend::visitNetlist_title(SPECTREParser::Netlist_titleContext *ctx) {
    if (auto circuit = utility::to<structure::Circuit>(back()))
        circuit->setTitle(ctx->getText());
    return Any();
}

Any SPECTREFrontend::visitNetlist_entity(SPECTREParser::Netlist_entityContext *ctx) { return visitChildren(ctx); }

/// === Include ===
Any SPECTREFrontend::visitInclude(SPECTREParser::IncludeContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitStandard_include(SPECTREParser::Standard_includeContext *ctx) {
    return this->advance_visit(ctx, _factory.include(IncludeType::inc_standard, to_string(ctx->filepath())));
}
Any SPECTREFrontend::visitCpp_include(SPECTREParser::Cpp_includeContext *ctx) {
    return this->advance_visit(ctx, _factory.include(IncludeType::inc_cpp, to_string(ctx->filepath())));
}

Any SPECTREFrontend::visitAhdl_include(SPECTREParser::Ahdl_includeContext *ctx) {
    return this->advance_visit(ctx, _factory.include(IncludeType::inc_ahdl, to_string(ctx->filepath())));
}

/// === Language ===
Any SPECTREFrontend::visitLang(SPECTREParser::LangContext *ctx) {
    // `simulator lang=...` selects how the following lines are read; parse_spectre()
    // routes the SPICE blocks to the Eldo frontend, so here only `insensitive` matters.
    if (ctx->INSENSITIVE() && ctx->ID())
        _insensitive = (utility::to_lower(ctx->ID()->getText()) == "yes");
    return Any();
}

/// === Library ===
Any SPECTREFrontend::visitLibrary(SPECTREParser::LibraryContext *ctx) {
    std::string name = ctx->library_header()->ID()->getText();
    return this->advance_visit(ctx, _factory.library(name, ""));
}

Any SPECTREFrontend::visitLibrary_header(SPECTREParser::Library_headerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitLibrary_content(SPECTREParser::Library_contentContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitLibrary_footer(SPECTREParser::Library_footerContext *ctx) { return visitChildren(ctx); }

/// === Subcircuit ===
Any SPECTREFrontend::visitSubckt(SPECTREParser::SubcktContext *ctx) {
    // A subcircuit is a Subckt, as for the Eldo frontend: the tools and the backends
    // look for Subckt objects (a Circuit titled "subckt" was printed by the SPICE
    // backends as a `.global` line followed by the body, without `.subckt`/`.ends`).
    std::string name = ctx->subckt_header()->ID()->getText();
    return this->advance_visit(ctx, _factory.subckt(name));
}

Any SPECTREFrontend::visitSubckt_header(SPECTREParser::Subckt_headerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSubckt_content(SPECTREParser::Subckt_contentContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSubckt_footer(SPECTREParser::Subckt_footerContext *ctx) { return visitChildren(ctx); }

/// === Model ===
Any SPECTREFrontend::visitModel(SPECTREParser::ModelContext *ctx)
{
    // model name master [param=val …]
    auto name       = ctx->model_name()->getText();
    auto masterText = ctx->model_master()->getText();
    // Call the 4-arg model(name, master, library, library_type)
    auto modelNode  = _factory.model(name, masterText, /*lib=*/"", /*libtype=*/"");

    // Insert into AST and descend
    add_to_parent(modelNode);
    push(modelNode);

    // Only visit the parameter_assign children
    for (auto paCtx : ctx->parameter_assign()) {
        visit(paCtx);
    }

    pop();
    return modelNode;
}

Any SPECTREFrontend::visitModel_name(SPECTREParser::Model_nameContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitModel_master(SPECTREParser::Model_masterContext *ctx) { return visitChildren(ctx); }

/// === Analysis ===
Any SPECTREFrontend::visitAnalysis(SPECTREParser::AnalysisContext *ctx) {
    return visitChildren(ctx);
}

Any SPECTREFrontend::visitAnalysis_type(SPECTREParser::Analysis_typeContext *ctx) { 
    return visitChildren(ctx); 
}

/// === Component ===
// name [(]node1 ... nodeN[)] master [param=value ...]
// The device type is resolved once the whole netlist is read (see parse_spectre),
// because the master may be a model or a subcircuit defined further down.
Any SPECTREFrontend::visitComponent(SPECTREParser::ComponentContext* ctx) {
    auto component = _factory.component(ctx->component_id()->getText(), "");
    this->add_to_parent(component);
    this->push(component);
    if (auto *connection = ctx->component_connection()) {
        if (connection->OPEN_ROUND()) {
            for (auto *item : connection->node_list_item())
                visit(item);
            if (connection->component_master())
                component->setMaster(connection->component_master()->getText());
        } else {
            // Without parentheses the master is the last name, the others are nodes.
            auto terms = connection->component_term();
            for (size_t i = 0; i + 1 < terms.size(); ++i)
                component->nodes.push_back(_factory.node(terms[i]->getText()));
            if (!terms.empty())
                component->setMaster(terms.back()->getText());
        }
    }
    for (auto *attribute : ctx->component_attribute())
        visit(attribute);
    this->pop();
    return component;
}

Any SPECTREFrontend::visitComponent_id(SPECTREParser::Component_idContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitComponent_master(SPECTREParser::Component_masterContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitComponent_type(SPECTREParser::Component_typeContext *ctx) { return visitChildren(ctx); }

// pwl=(...), wave=[...]: a parameter named after its keyword, whose value is the list.
Any SPECTREFrontend::visitComponent_value_list(SPECTREParser::Component_value_listContext *ctx) {
    const std::string name = ctx->children.empty() ? std::string() : ctx->children[0]->getText();
    auto parameter = _factory.parameter(_factory.identifier(name), nullptr, param_assign, false);
    this->add_to_parent(parameter);
    this->push(parameter);
    auto value_list = _factory.valueList(ctx->OPEN_SQUARE() ? DelimiterType::dlm_square : DelimiterType::dlm_round);
    this->add_to_parent(value_list);
    this->push(value_list);
    for (auto *item : ctx->array_item())
        visit(item);
    this->pop();
    this->pop();
    return parameter;
}

Any SPECTREFrontend::visitComponent_attribute(SPECTREParser::Component_attributeContext *ctx) { return visitChildren(ctx); }

/// === Parameter, Option, Global, Nodes, etc. ===
Any SPECTREFrontend::visitParameter_assign(SPECTREParser::Parameter_assignContext *ctx) {
    // 1) Build the LHS identifier
    auto idVal = _factory.identifier(ctx->parameter_id()->getText());
    // 2) Create and attach the empty Parameter
    auto param = _factory.parameter(idVal, nullptr, param_assign, false);
    add_to_parent(param);
    // 3) Push it so all child Values go under this Parameter
    push(param);
    // 4) Evaluate RHS
    std::shared_ptr<structure::Value> val;
    if (ctx->array_expression()) {
        visit(ctx->array_expression());
        val = param->getRight();
    } else if (ctx->expression()) {
        visit(ctx->expression());
        // Value should already be assigned to the Parameter by add_to_parent
        val = param->getRight();
    } else if (ctx->filepath()) {
        auto txt = ctx->filepath()->getText();
        val = _factory.string(strip_quotes(txt));
        add_to_parent(val);
    }
    // 5) Pop back to the Model (or Analysis, etc.)
    pop();
    return param;
}

Any SPECTREFrontend::visitParameter_access(SPECTREParser::Parameter_accessContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitParameter_id(SPECTREParser::Parameter_idContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitParameter_list(SPECTREParser::Parameter_listContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitParameter_list_item(SPECTREParser::Parameter_list_itemContext *ctx)
{
    TRACE_VISIT("Parameter_list_item");
    // 1) Build the LHS identifier
    auto idVal = _factory.identifier(ctx->parameter_id()->getText());
    // 2) Create and attach the empty Parameter
    auto param = _factory.parameter(idVal, nullptr, param_assign, false);
    add_to_parent(param);
    push(param);
    
    // 3) Evaluate RHS if present
    if (ctx->array_expression()) {
        visit(ctx->array_expression());
    } else if (ctx->expression()) {
        visit(ctx->expression());
    } else if (ctx->filepath()) {
        auto txt = ctx->filepath()->getText();
        auto val = _factory.string(strip_quotes(txt));
        add_to_parent(val);
    }
    
    pop();
    return param;
}

Any SPECTREFrontend::visitOption(SPECTREParser::OptionContext *ctx) { 
    TRACE_VISIT("Option");
    std::string name = ctx->ID() ? ctx->ID()->getText() : "";
    auto control = _factory.control(name, ctrl_option);
    return this->advance_visit(ctx, control);
}

Any SPECTREFrontend::visitGlobal(SPECTREParser::GlobalContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitGlobal_declarations(SPECTREParser::Global_declarationsContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitNodeset(SPECTREParser::NodesetContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitNode(SPECTREParser::NodeContext *ctx) {
    return this->advance_visit(ctx, _factory.node(ctx->getText()));
}

Any SPECTREFrontend::visitNode_branch(SPECTREParser::Node_branchContext *ctx) {
    return this->advance_visit(ctx, _factory.node(ctx->getText()));
}

Any SPECTREFrontend::visitNode_list(SPECTREParser::Node_listContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitNode_list_item(SPECTREParser::Node_list_itemContext *ctx) {
    auto node = _factory.node(ctx->getText());
    this->add_to_parent(node);
    return node;
}

Any SPECTREFrontend::visitNode_mapping(SPECTREParser::Node_mappingContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitNode_pair(SPECTREParser::Node_pairContext *ctx) { return visitChildren(ctx); }

/// === Filepaths, expressions, numbers, etc. ===
Any SPECTREFrontend::visitFilepath(SPECTREParser::FilepathContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitFilepath_element(SPECTREParser::Filepath_elementContext *ctx) { return visitChildren(ctx); }

// Parentheses only group: the AST keeps the structure of the expression and the
// backends print the parentheses that the precedence of the operators requires.
Any SPECTREFrontend::visitExprParen(SPECTREParser::ExprParenContext *ctx) {
    return visit(ctx->expression());
}

Any SPECTREFrontend::visitExprUnary(SPECTREParser::ExprUnaryContext *ctx) {
    const Operator op = to_operator_internal(ctx->op->getText());
    // A signed literal (`-1.8`) is a number, not an expression.
    if ((op == op_minus) || (op == op_plus)) {
        if (auto *atom = dynamic_cast<SPECTREParser::ExprAtomContext *>(ctx->expression())) {
            if (atom->expression_atom() && atom->expression_atom()->NUMBER()) {
                auto value = to_number(atom->expression_atom()->NUMBER(), _factory);
                auto number = utility::to<structure::Number<double>>(value);
                if (number) {
                    if (op == op_minus)
                        number->setValue(-number->getValue());
                    this->add_to_parent(number);
                    return value;
                }
            }
        }
    }
    auto expr = _factory.expressionUnary(op, nullptr);
    this->add_to_parent(expr);
    this->push(expr);
    visit(ctx->expression());
    this->pop();
    return expr;
}

Any SPECTREFrontend::visitExprBinary(SPECTREParser::ExprBinaryContext *ctx) {
    auto expr = _factory.expression(to_operator_internal(ctx->op->getText()), nullptr, nullptr);
    this->add_to_parent(expr);
    this->push(expr);
    visit(ctx->expression(0));
    visit(ctx->expression(1));
    this->pop();
    return expr;
}

Any SPECTREFrontend::visitExprTernary(SPECTREParser::ExprTernaryContext *ctx) {
    // The AST has no conditional expression yet: stop rather than drop a branch.
    const size_t line = ctx->getStart() ? ctx->getStart()->getLine() : 0;
    throw std::runtime_error("line " + std::to_string(line) + ": the conditional operator `?:` (" +
                             ctx->getText() + ") is not supported yet");
}

Any SPECTREFrontend::visitExpression_atom(SPECTREParser::Expression_atomContext *ctx) {
    if (ctx->NUMBER()) {
        auto num_val = to_number(ctx->NUMBER(), _factory);
        if (!num_val) 
            return Any();
        this->add_to_parent(num_val);
        return num_val;
    }
    if (ctx->ID()) {
        auto id = _factory.identifier(ctx->ID()->getText());
        this->add_to_parent(id);
        return id;
    }
    if (ctx->STRING()) {
        auto str = _factory.string(strip_quotes(ctx->STRING()->getText()));
        this->add_to_parent(str);
        return str;
    }
    // Handle keyword, analysis_type, component_type, and PERCENTAGE as identifiers
    if (ctx->keyword() || ctx->analysis_type() || ctx->component_type() || ctx->PERCENTAGE()) {
        auto id = _factory.identifier(ctx->getText());
        this->add_to_parent(id);
        return id;
    }
    std::cerr << "visitExpression_atom: Unhandled atom: " << ctx->getText() << std::endl;
    return Any();
}

Any SPECTREFrontend::visitExpression_function_call(SPECTREParser::Expression_function_callContext *ctx) {
    auto func_call = _factory.functionCall(ctx->ID()->getText());
    this->add_to_parent(func_call);
    this->push(func_call);
    for(auto expr_ctx : ctx->expression()) {
        visit(expr_ctx);
    }
    this->pop();
    return func_call;
}

Any SPECTREFrontend::visitArray_expression(SPECTREParser::Array_expressionContext *ctx) {
    // Create a ValueList with square bracket delimiter
    auto valueList = _factory.valueList(DelimiterType::dlm_square);
    this->add_to_parent(valueList);
    this->push(valueList);
    visitChildren(ctx);
    this->pop();
    return valueList;
}

// An array element: a signed atom, a string or a parenthesised expression.
Any SPECTREFrontend::visitArray_item(SPECTREParser::Array_itemContext *ctx) {
    if (ctx->expression()) {
        return visit(ctx->expression());
    }
    if (ctx->STRING()) {
        auto str = _factory.string(strip_quotes(ctx->STRING()->getText()));
        this->add_to_parent(str);
        return str;
    }
    const bool negative = (ctx->MINUS() != nullptr);
    if (ctx->NUMBER()) {
        auto value = to_number(ctx->NUMBER(), _factory);
        auto number = utility::to<structure::Number<double>>(value);
        if (!number)
            return Any();
        if (negative)
            number->setValue(-number->getValue());
        this->add_to_parent(number);
        return value;
    }
    // ID, keyword, analysis_type, component_type and PERCENTAGE are names.
    std::string text = ctx->getText();
    if (!text.empty() && ((text.front() == '-') || (text.front() == '+')))
        text.erase(0, 1);
    std::shared_ptr<structure::Value> value = _factory.identifier(text);
    if (negative)
        value = _factory.expressionUnary(op_minus, value);
    this->add_to_parent(value);
    return value;
}

Any SPECTREFrontend::visitTime_point(SPECTREParser::Time_pointContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitTime_pair(SPECTREParser::Time_pairContext *ctx) { return visitChildren(ctx); }

/// === Control, sweep, analysis types, statistics, etc. ===
Any SPECTREFrontend::visitAc(SPECTREParser::AcContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, AC, "ac");
}

Any SPECTREFrontend::visitAcmatch(SPECTREParser::AcmatchContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, ACMATCH, "acmatch");
}

Any SPECTREFrontend::visitAlter(SPECTREParser::AlterContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitAltergroup(SPECTREParser::AltergroupContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitAltergroup_content(SPECTREParser::Altergroup_contentContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitAltergroup_footer(SPECTREParser::Altergroup_footerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitAltergroup_header(SPECTREParser::Altergroup_headerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitAnalogmodel(SPECTREParser::AnalogmodelContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitAssert_statement(SPECTREParser::Assert_statementContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitCheck_statement(SPECTREParser::Check_statementContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitChecklimit(SPECTREParser::ChecklimitContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, CHECKLIMIT, "checklimit");
}

Any SPECTREFrontend::visitControl(SPECTREParser::ControlContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitCorrelate(SPECTREParser::CorrelateContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitDc(SPECTREParser::DcContext *ctx) {
    // The instance name can be ID or DC token (when dc dc ...)
    std::string name;
    if (ctx->ID()) {
        name = ctx->ID()->getText();
    } else if (ctx->DC().size() > 1) {
        // Two DC tokens: first is the instance name
        name = ctx->DC(0)->getText();
    } else {
        name = "dc";
    }
    auto analysis = _factory.analysis(name, "dc");
    return this->advance_visit(ctx, analysis);
}

Any SPECTREFrontend::visitDcmatch(SPECTREParser::DcmatchContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, DCMATCH, "dcmatch");
}

Any SPECTREFrontend::visitEnvlp(SPECTREParser::EnvlpContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, ENVLP, "envlp");
}

Any SPECTREFrontend::visitIc(SPECTREParser::IcContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitIf_alternative(SPECTREParser::If_alternativeContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitIf_body(SPECTREParser::If_bodyContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitIf_statement(SPECTREParser::If_statementContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitInfo(SPECTREParser::InfoContext *ctx) { 
    std::string name = ctx->ID() ? ctx->ID()->getText() : "";
    return this->advance_visit(ctx, _factory.analysis(name, "info"));
}

Any SPECTREFrontend::visitKeyword(SPECTREParser::KeywordContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitMismatch(SPECTREParser::MismatchContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitMontecarlo(SPECTREParser::MontecarloContext *ctx) {
    // Montecarlo has header/content/export/footer structure, extract name from header
    std::string name;
    auto header = ctx->montecarlo_header();
    if (header) {
        if (header->ID()) {
            name = header->ID()->getText();
        } else if (header->MONTECARLO().size() > 1) {
            name = header->MONTECARLO(0)->getText();
        } else {
            name = "montecarlo";
        }
    } else {
        name = "montecarlo";
    }
    auto analysis = _factory.analysis(name, "montecarlo");
    return this->advance_visit(ctx, analysis);
}

Any SPECTREFrontend::visitMontecarlo_content(SPECTREParser::Montecarlo_contentContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitMontecarlo_export(SPECTREParser::Montecarlo_exportContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitMontecarlo_footer(SPECTREParser::Montecarlo_footerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitMontecarlo_header(SPECTREParser::Montecarlo_headerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitNoise(SPECTREParser::NoiseContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, NOISE, "noise");
}

Any SPECTREFrontend::visitPac(SPECTREParser::PacContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, PAC, "pac");
}

Any SPECTREFrontend::visitPdisto(SPECTREParser::PdistoContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, PDISTO, "pdisto");
}

Any SPECTREFrontend::visitPnoise(SPECTREParser::PnoiseContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, PNOISE, "pnoise");
}

Any SPECTREFrontend::visitProcess(SPECTREParser::ProcessContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitPsp(SPECTREParser::PspContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, PSP, "psp");
}

Any SPECTREFrontend::visitPss(SPECTREParser::PssContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, PSS, "pss");
}

Any SPECTREFrontend::visitPxf(SPECTREParser::PxfContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, PXF, "pxf");
}

Any SPECTREFrontend::visitPz(SPECTREParser::PzContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, PZ, "pz");
}

Any SPECTREFrontend::visitQpac(SPECTREParser::QpacContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, QPAC, "qpac");
}

Any SPECTREFrontend::visitQpnoise(SPECTREParser::QpnoiseContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, QPNOISE, "qpnoise");
}

Any SPECTREFrontend::visitQpsp(SPECTREParser::QpspContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, QPSP, "qpsp");
}

Any SPECTREFrontend::visitQpss(SPECTREParser::QpssContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, QPSS, "qpss");
}

Any SPECTREFrontend::visitQpxf(SPECTREParser::QpxfContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, QPXF, "qpxf");
}

Any SPECTREFrontend::visitReliability(SPECTREParser::ReliabilityContext *ctx) { return this->advance_visit(ctx, _factory.analysis("reliability", "reliability")); }

Any SPECTREFrontend::visitReliability_content(SPECTREParser::Reliability_contentContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitReliability_control(SPECTREParser::Reliability_controlContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitReliability_footer(SPECTREParser::Reliability_footerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitReliability_header(SPECTREParser::Reliability_headerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSave(SPECTREParser::SaveContext *ctx) { 
    // First ID after SAVE is saved signals, not a name
    auto control = _factory.control("", ctrl_save);
    this->add_to_parent(control);
    this->push(control);
    // Add the ID as a parameter (the signal name to save)
    if (ctx->ID()) {
        auto id = _factory.identifier(ctx->ID()->getText());
        auto param = _factory.parameter(id, nullptr, param_assign, false);  // Don't hide the name
        control->parameters.push_back(param);
    }
    // Visit the rest (parameter_list if any)
    if (ctx->parameter_list()) {
        visit(ctx->parameter_list());
    }
    this->pop();
    return control;
}

Any SPECTREFrontend::visitSection(SPECTREParser::SectionContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSection_content(SPECTREParser::Section_contentContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSection_footer(SPECTREParser::Section_footerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSection_header(SPECTREParser::Section_headerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSens(SPECTREParser::SensContext *ctx) { return this->advance_visit(ctx, _factory.analysis("sens", "sens")); }

Any SPECTREFrontend::visitSens_analyses_list(SPECTREParser::Sens_analyses_listContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSens_design_parameters_list(SPECTREParser::Sens_design_parameters_listContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSens_output_variables_list(SPECTREParser::Sens_output_variables_listContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSet(SPECTREParser::SetContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitShell(SPECTREParser::ShellContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSp(SPECTREParser::SpContext *ctx) {
    // The instance name can be ID or SP token (when sp sp ...)
    std::string name;
    if (ctx->ID()) {
        name = ctx->ID()->getText();
    } else if (ctx->SP().size() > 1) {
        // Two SP tokens: first is the instance name
        name = ctx->SP(0)->getText();
    } else {
        name = "sp";
    }
    auto analysis = _factory.analysis(name, "sp");
    return this->advance_visit(ctx, analysis);
}

Any SPECTREFrontend::visitStatistics(SPECTREParser::StatisticsContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitStatistics_content(SPECTREParser::Statistics_contentContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitStatistics_footer(SPECTREParser::Statistics_footerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitStatistics_header(SPECTREParser::Statistics_headerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitStb(SPECTREParser::StbContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, STB, "stb");
}

Any SPECTREFrontend::visitSweep(SPECTREParser::SweepContext *ctx) {
    // Sweep has header/content/footer structure, extract name from header
    std::string name;
    auto header = ctx->sweep_header();
    if (header) {
        if (header->ID()) {
            name = header->ID()->getText();
        } else if (header->SWEEP().size() > 1) {
            name = header->SWEEP(0)->getText();
        } else {
            name = "sweep";
        }
    } else {
        name = "sweep";
    }
    auto analysis = _factory.analysis(name, "sweep");
    return this->advance_visit(ctx, analysis);
}

Any SPECTREFrontend::visitSweep_content(SPECTREParser::Sweep_contentContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSweep_footer(SPECTREParser::Sweep_footerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitSweep_header(SPECTREParser::Sweep_headerContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitTdr(SPECTREParser::TdrContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, TDR, "tdr");
}

Any SPECTREFrontend::visitTran(SPECTREParser::TranContext *ctx) {
    // The instance name can be ID or TRAN token (when tran tran ...)
    std::string name;
    if (ctx->ID()) {
        name = ctx->ID()->getText();
    } else if (ctx->TRAN().size() > 1) {
        // Two TRAN tokens: first is the instance name
        name = ctx->TRAN(0)->getText();
    } else {
        name = "tran";
    }
    auto analysis = _factory.analysis(name, "tran");
    return this->advance_visit(ctx, analysis);
}

Any SPECTREFrontend::visitTruncate(SPECTREParser::TruncateContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitValue_access(SPECTREParser::Value_accessContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitValue_access_assign(SPECTREParser::Value_access_assignContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitVary(SPECTREParser::VaryContext *ctx) { return visitChildren(ctx); }

Any SPECTREFrontend::visitXf(SPECTREParser::XfContext *ctx) {
    VISIT_ANALYSIS_WITH_TYPE_PATTERN(ctx, XF, "xf");
}

// ============================================================================
std::shared_ptr<structure::Object> SPECTREFrontend::back() const
{
    if (_stack.empty())
        return nullptr;
    return _stack.back();
}

void SPECTREFrontend::push(const std::shared_ptr<structure::Object> &node)
{
    if (node == nullptr)
        _error("Executing push and receiving a NULL node!");
    _stack.emplace_back(node);
}

std::shared_ptr<structure::Object> SPECTREFrontend::pop()
{
    auto node = this->back();
    if (node == nullptr)
        _error("Executing pop and receiving a NULL node!");
    _stack.pop_back();
    return node;
}

void SPECTREFrontend::add_to_parent(const std::shared_ptr<structure::Object> &node)
{
    auto parent = this->back();
    if (parent) {
        // std::cout << "Adding " << (node ? "Node" : "NULL") << " to " << "Parent" << std::endl;
    }
    if (parent == nullptr) {
        _root = node;
        return;
    }
    if (auto analysis = utility::to<structure::Analysis>(parent)) {
        if (auto param = utility::to<structure::Parameter>(node)) {
            analysis->parameters.push_back(param);
        } else if (auto value = utility::to<structure::Value>(node)) {
            analysis->parameters.push_back(_factory.parameter(nullptr, value, param_assign, false));
        } else {
            // Support nested content for sweep/montecarlo analyses
            analysis->content.push_back(node);
        }
    } else if (auto circuit = utility::to<structure::Circuit>(parent)) {
        if (auto circuit_node = utility::to<structure::Node>(node)) {
            circuit->nodes.push_back(circuit_node);
        } else if (auto param = utility::to<structure::Parameter>(node)) {
            circuit->parameters.push_back(param);
        } else {
            circuit->content.push_back(node);
        }
    } else if (auto component = utility::to<structure::Component>(parent)) {
        if (auto comp_node = utility::to<structure::Node>(node)) {
            component->nodes.push_back(comp_node);
        } else if (auto param = utility::to<structure::Parameter>(node)) {
            component->parameters.push_back(param);
        } else if (auto value = utility::to<structure::Value>(node)) {
            component->parameters.push_back(_factory.parameter(nullptr, value, param_assign, false));
        } else {
            _error("Wrong item added to Component: %s", node->toString().c_str());
        }
    } else if (auto control_scope = utility::to<structure::ControlScope>(parent)) {
        if (auto cs_node = utility::to<structure::Node>(node)) {
            control_scope->nodes.push_back(cs_node);
        } else if (auto param = utility::to<structure::Parameter>(node)) {
            control_scope->parameters.push_back(param);
        } else {
            control_scope->content.push_back(node);
        }
    } else if (auto control = utility::to<structure::Control>(parent)) {
        if (auto param = utility::to<structure::Parameter>(node)) {
            control->parameters.push_back(param);
        } else {
            _error("Wrong item added to Control: %s", node->toString().c_str());
        }
    } else if (auto value_list = utility::to<structure::ValueList>(parent)) {
        value_list->values.push_back(utility::to_check<structure::Value>(node));
    } else if (auto value_pair = utility::to<structure::ValuePair>(parent)) {
        if (!value_pair->getFirst())
            value_pair->setFirst(utility::to<structure::Value>(node));
        else if (!value_pair->getSecond())
            value_pair->setSecond(utility::to<structure::Value>(node));
        else
            _error("ValuePair parent has no space for node: %s", node->toString().c_str());
    } else if (auto expr_unary = utility::to<structure::ExpressionUnary>(parent)) {
        if (!expr_unary->getValue())
            expr_unary->setValue(utility::to<structure::Value>(node));
        else
            _error("ExpressionUnary parent has no space for node: %s", node->toString().c_str());
    } else if (auto expression = utility::to<structure::Expression>(parent)) {
        if (!expression->getFirst())
            expression->setFirst(utility::to<structure::Value>(node));
        else if (!expression->getSecond())
            expression->setSecond(utility::to<structure::Value>(node));
        else
            _error("Expression parent has no space for node: %s", node->toString().c_str());
    } else if (auto func_call = utility::to<structure::FunctionCall>(parent)) {
        if (auto param = utility::to<structure::Parameter>(node)) {
            func_call->parameters.push_back(param);
        } else if (auto value = utility::to<structure::Value>(node)) {
            func_call->parameters.push_back(_factory.parameter(nullptr, value, param_assign, false));
        } else {
            _error("Wrong item added to FunctionCall: %s", node->toString().c_str());
        }
    } else if (auto include = utility::to<structure::Include>(parent)) {
        if (auto param = utility::to<structure::Parameter>(node))
            include->parameters.push_back(param);
        else
            _error("Wrong item added to Include: %s", node->toString().c_str());
    } else if (auto library_def = utility::to<structure::LibraryDef>(parent)) {
        library_def->content.push_back(node);
    } else if (auto model = utility::to<structure::Model>(parent)) {
        if (auto param = utility::to<structure::Parameter>(node)) {
            model->parameters.push_back(param);
        } else {
            _error("Wrong item added to Model: %s", node->toString().c_str());
        }
    } else if (auto parameter = utility::to<structure::Parameter>(parent)) {
        if (!parameter->getLeft())
            parameter->setLeft(utility::to<structure::Value>(node));
        else if (!parameter->getRight())
            parameter->setRight(utility::to<structure::Value>(node));
        else
            _error("Parameter parent has no space for node: %s", node->toString().c_str());
    } else if (auto subckt = utility::to<structure::Subckt>(parent)) {
        if (auto subckt_node = utility::to<structure::Node>(node)) {
            subckt->nodes.push_back(subckt_node);
        } else if (auto param = utility::to<structure::Parameter>(node)) {
            subckt->parameters.push_back(param);
        } else {
            subckt->content.push_back(node);
        }
    }
}

antlrcpp::Any SPECTREFrontend::advance_visit(antlr4::ParserRuleContext *ctx, const std::shared_ptr<structure::Object> &node)
{
    this->add_to_parent(node);
    this->push(node);
    auto result = visitChildren(ctx);
    this->pop();
    return result;
}

// ============================================================================
namespace
{
/// @brief Collects the syntax errors of the lexer and of the parser.
/// @details The default ANTLR listener only prints them and lets the parser recover,
/// so a line that could not be read vanished from the netlist without an error.
class CollectingErrorListener : public antlr4::BaseErrorListener {
public:
    void syntaxError(antlr4::Recognizer * /*recognizer*/,
                     antlr4::Token * /*offendingSymbol*/,
                     size_t line,
                     size_t charPositionInLine,
                     const std::string &msg,
                     std::exception_ptr /*e*/) override
    {
        std::ostringstream ss;
        ss << "line " << line << ":" << charPositionInLine << " " << msg;
        messages.push_back(ss.str());
    }

    void throwIfAny(const std::string &source_name) const
    {
        if (messages.empty())
            return;
        std::ostringstream ss;
        ss << "Spectre syntax error(s) in " << source_name << ":";
        for (const auto &message : messages)
            ss << "\n    " << message;
        throw std::runtime_error(ss.str());
    }

    std::vector<std::string> messages;
};

/// @brief A run of lines in the same language (`simulator lang=spice|spectre`).
struct LanguageBlock {
    bool spice;
    std::string text;
};

/// @brief Recognises `simulator lang=spice` and `simulator lang=spectre ...`.
bool match_simulator_lang(const std::string &line, bool &spice)
{
    const std::string s = utility::to_lower(line);
    size_t i            = s.find_first_not_of(" \t");
    if ((i == std::string::npos) || (s.compare(i, 9, "simulator") != 0))
        return false;
    i += 9;
    if ((i >= s.size()) || ((s[i] != ' ') && (s[i] != '\t')))
        return false;
    i = s.find_first_not_of(" \t", i);
    if ((i == std::string::npos) || (s.compare(i, 4, "lang") != 0))
        return false;
    i = s.find_first_not_of(" \t", i + 4);
    if ((i == std::string::npos) || (s[i] != '='))
        return false;
    i = s.find_first_not_of(" \t", i + 1);
    if (i == std::string::npos)
        return false;
    if (s.compare(i, 5, "spice") == 0) {
        spice = true;
        return true;
    }
    if (s.compare(i, 7, "spectre") == 0) {
        spice = false;
        return true;
    }
    return false;
}

/// @brief Splits the netlist into blocks of the same language.
/// @details Each block keeps the lines of the other blocks as empty lines, so the
/// line numbers in the error messages are those of the file.
std::vector<LanguageBlock> split_language_blocks(const std::string &content)
{
    std::vector<LanguageBlock> blocks;
    std::istringstream stream(content);
    std::string line;
    size_t number = 0;
    bool spice    = false;
    blocks.push_back({ false, std::string() });
    while (std::getline(stream, line)) {
        ++number;
        bool to_spice = false;
        if (match_simulator_lang(line, to_spice) && (to_spice != spice)) {
            spice = to_spice;
            blocks.push_back({ spice, std::string(number - 1, '\n') });
            // The switch to Spectre may carry `insensitive=yes`: keep it there.
            blocks.back().text += spice ? std::string("\n") : line + "\n";
            continue;
        }
        blocks.back().text += line + "\n";
    }
    return blocks;
}

/// @brief Moves all the objects of an owned list out of it.
template <typename List>
std::vector<typename List::value_type> take_all(List &list)
{
    std::vector<typename List::value_type> objects(list.begin(), list.end());
    list.clear();
    return objects;
}

/// @brief Calls @p f on @p object and on everything it contains.
template <typename Function>
void for_each_object(const std::shared_ptr<structure::Object> &object, Function &&f)
{
    if (!object)
        return;
    f(object);
    if (auto circuit = utility::to<structure::Circuit>(object)) {
        for (const auto &child : circuit->content)
            for_each_object(child, f);
    } else if (auto subckt = utility::to<structure::Subckt>(object)) {
        for (const auto &child : subckt->content)
            for_each_object(child, f);
    } else if (auto library_def = utility::to<structure::LibraryDef>(object)) {
        for (const auto &child : library_def->content)
            for_each_object(child, f);
    } else if (auto analysis = utility::to<structure::Analysis>(object)) {
        for (const auto &child : analysis->content)
            for_each_object(child, f);
    } else if (auto control_scope = utility::to<structure::ControlScope>(object)) {
        for (const auto &child : control_scope->content)
            for_each_object(child, f);
    }
}

/// @brief Guesses the device type of an instance whose master is not defined in the netlist.
DeviceType guess_device_type(const std::shared_ptr<structure::Component> &component)
{
    const std::string &name = component->getName();
    const size_t n          = component->nodes.size();
    switch (name.empty() ? '\0' : std::toupper(static_cast<unsigned char>(name[0]))) {
    case 'M':
        if ((n >= 3) && (n <= 5))
            return dev_mosfet;
        break;
    case 'Q':
        if ((n >= 3) && (n <= 5))
            return dev_bjt;
        break;
    case 'D':
        if (n == 2)
            return dev_diode;
        break;
    case 'J':
        if (n == 3)
            return dev_jfet;
        break;
    case 'R':
        if (n == 2)
            return dev_resistor;
        break;
    case 'C':
        if (n == 2)
            return dev_capacitor;
        break;
    case 'L':
        if (n == 2)
            return dev_inductor;
        break;
    default:
        break;
    }
    return dev_subckt_instance;
}

/// @brief Gives every Spectre component its device type.
/// @details SPICE blocks already have it (Eldo frontend). In the canonical form a
/// primitive without model has no master, so `resistor`, `vsource`, ... are cleared:
/// each backend writes the device in its own dialect.
void resolve_device_types(const std::shared_ptr<structure::Object> &root, bool insensitive)
{
    auto key = [insensitive](const std::string &s) { return insensitive ? utility::to_lower(s) : s; };
    std::set<std::string> subckts;
    std::map<std::string, std::string> models;
    for_each_object(root, [&](const std::shared_ptr<structure::Object> &object) {
        if (auto subckt = utility::to<structure::Subckt>(object))
            subckts.insert(key(subckt->getName()));
        else if (auto model = utility::to<structure::Model>(object))
            models[key(model->getName())] = model->getMaster();
    });
    std::map<std::string, std::string> assumed;
    for_each_object(root, [&](const std::shared_ptr<structure::Object> &object) {
        auto component = utility::to<structure::Component>(object);
        if (!component || (component->getDeviceType() != dev_unknown))
            return;
        const std::string master = component->getMaster();
        DeviceType type          = dev_unknown;
        if (master.empty()) {
            type = spice_letter_to_device_type(component->getName().empty() ? '\0' : component->getName()[0]);
            if (type == dev_unknown)
                type = dev_other;
        } else if ((type = spectre_primitive_to_device_type(master)) != dev_unknown) {
            component->setMaster("");
        } else if (subckts.count(key(master))) {
            type = dev_subckt_instance;
        } else if (models.count(key(master))) {
            const std::string &model_type = models[key(master)];
            type = spectre_model_to_device_type(model_type);
            if (type == dev_unknown)
                type = spice_model_to_device_type(model_type); // a `.model` of a spice block
            if (type == dev_unknown)
                type = dev_other;
        } else if ((type = spectre_model_to_device_type(master)) != dev_unknown) {
            // A model type used directly as master, e.g. `D1 (a k) diode is=1e-14`.
        } else {
            type = guess_device_type(component);
            if (!assumed.count(master))
                assumed[master] = device_type_to_plain_string(type) + " (first seen on instance " + component->getName() + ")";
        }
        component->setDeviceType(type);
    });
    for (const auto &entry : assumed) {
        std::cerr << "[edacurry] Spectre master `" << entry.first << "` is not defined in the netlist: assumed "
                  << entry.second << "; set Component.device_type to override.\n";
    }
}

/// @brief Parses a Spectre block and returns its circuit.
std::shared_ptr<structure::Circuit> parse_spectre_block(const std::string &text, const std::string &source_name, bool &insensitive)
{
    antlr4::ANTLRInputStream input(text);
    edacurry::SPECTRELexer lexer(&input);
    CollectingErrorListener errors;
    lexer.removeErrorListeners();
    lexer.addErrorListener(&errors);
    antlr4::CommonTokenStream tokens(&lexer);
    tokens.fill();
    edacurry::SPECTREParser parser(&tokens);
    parser.removeErrorListeners();
    parser.addErrorListener(&errors);
    auto *tree = parser.netlist();
    errors.throwIfAny(source_name);
    SPECTREFrontend frontend(tokens);
    tree->accept(&frontend);
    insensitive = insensitive || frontend.isInsensitive();
    return utility::to<structure::Circuit>(frontend.getRoot());
}
} // namespace

std::shared_ptr<edacurry::structure::Object> parse_spectre_string(const std::string &content, const std::string &source_name)
{
    std::shared_ptr<structure::Circuit> root;
    bool insensitive = false;
    for (const auto &block : split_language_blocks(content)) {
        std::shared_ptr<structure::Circuit> circuit;
        if (block.spice) {
            circuit = utility::to<structure::Circuit>(parse_eldo_string(block.text));
        } else {
            circuit = parse_spectre_block(block.text, source_name, insensitive);
        }
        if (!circuit)
            continue;
        if (!root) {
            root = circuit;
            continue;
        }
        // Merge the block into the circuit read so far, in the order of the file.
        for (const auto &node : take_all(circuit->nodes))
            root->nodes.push_back(node);
        for (const auto &parameter : take_all(circuit->parameters))
            root->parameters.push_back(parameter);
        for (const auto &object : take_all(circuit->content))
            root->content.push_back(object);
    }
    if (!root)
        root = Factory().circuit("spectre_top", "");
    root->setName("spectre_top");
    root->setNetlistType(net_spectre);
    resolve_device_types(root, insensitive);
    return root;
}

std::shared_ptr<edacurry::structure::Object> parse_spectre(const std::string &path)
{
    if (!utility::file_exists(path))
        throw std::runtime_error("Cannot open file " + path);
    return parse_spectre_string(utility::read_file_without_cr(path), path);
}

} // namespace edacurry::frontend