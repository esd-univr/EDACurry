/// @file   eldo_frontend.cpp
/// @author Enrico Fraccaroli (enrico.fraccaroli@gmail.com)
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// @copyright Copyright (c) 2025 Electronic Systems Design (ESD) Laboratory, University of Verona
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#include "edacurry/frontend/eldo_frontend.hpp"
#include "edacurry/utility/logging.hpp"
#include "edacurry/utility/utility.hpp"
#include "edacurry/classes.hpp"

#include "antlr4parser/ELDOParser.h"
#include "antlr4parser/ELDOLexer.h"

#include <cctype>
#include <cmath>
#include <regex>
#include <type_traits>

using antlrcpp::Any;

namespace edacurry::frontend
{
// ============================================================================
std::string to_string(ELDOParser::Filepath_elementContext *ctx);

std::string to_string(ELDOParser::FilepathContext *ctx);

/// @brief Returns the text of @p node, or an empty string when the node is missing.
/// @param node the terminal node to read, possibly null.
/// @return the text of the token, empty if there is no token.
/// @details ANTLR recovers from a syntax error by handing the visitor a context
/// whose token accessors return null. Dereferencing one of those turns a syntax
/// error that was already reported into a crash, so every token read in this file
/// goes through here.
static std::string to_text(antlr4::tree::TerminalNode *node)
{
    return (node != nullptr) ? node->toString() : std::string();
}

/// @brief Returns the scaling factor of the Eldo scale factor starting @p suffix.
/// @param suffix the text that follows the numeric part of a literal.
/// @param length receives how many characters form the scale factor, zero if none.
/// @return the multiplier to apply to the value, one if @p suffix does not start
/// with a scale factor.
/// @details Eldo scale factors are case-insensitive: `1M` and `1m` are both one
/// milli, `1P` and `1p` are both one pico. `meg` is the only multi-character one,
/// so it has to be tested before the `m` that it starts with.
/// This is deliberately not the SI set. Netlists use the SPICE meanings, where
/// `M` is milli rather than mega and there is no peta, exa, atto, zepto or yocto
/// at all — in a netlist `0.05A` is amperes, not attounits.
static double to_scaling_factor(const std::string &suffix, std::size_t &length)
{
    length = 0;
    if (suffix.empty())
        return 1;
    if ((suffix.size() >= 3) && (utility::to_lower(suffix.substr(0, 3)) == "meg")) {
        length = 3;
        return 1e+6;
    }
    length = 1;
    switch (std::tolower(static_cast<unsigned char>(suffix[0]))) {
    case 't':
        return 1e+12;
    case 'g':
        return 1e+9;
    case 'k':
        return 1e+3;
    case 'm':
        return 1e-3;
    case 'u':
        return 1e-6;
    case 'n':
        return 1e-9;
    case 'p':
        return 1e-12;
    case 'f':
        return 1e-15;
    default:
        // Not a scale factor: the whole suffix is the unit.
        length = 0;
        return 1;
    }
}

template <typename T>
std::shared_ptr<structure::Number<T>> to_number(antlr4::tree::TerminalNode *ctx)
{
    Factory factory;
    // A recovered syntax error can leave the number missing; report zero rather
    // than dereferencing null.
    if (ctx == nullptr)
        return factory.number<T>(T(0));
    const std::string text = ctx->toString();
    std::stringstream ss(text);
    T value;
    ss >> value;
    // The digits of the number: what follows them is the scale factor and the unit.
    const std::string digits = ss.eof() ? text : text.substr(0, static_cast<std::size_t>(ss.tellg()));
    // Apply the scaling factor if the value is followed by one, and keep whatever
    // text is left over as the unit. Only the characters that actually formed the
    // scale factor are consumed, so `1ohm` keeps `ohm` and does not lose the `o`.
    std::string suffix;
    ss >> suffix;
    std::size_t length  = 0;
    const double factor = to_scaling_factor(suffix, length);
    if constexpr (std::is_floating_point_v<T>) {
        // The factor goes into the decimal exponent, so the value is rounded once:
        // `100u` is the double nearest to 1e-4, while 100 * 1e-6 is not.
        if (length > 0)
            value = static_cast<T>(utility::scale_decimal(digits, static_cast<int>(std::lround(std::log10(factor)))));
    } else {
        value *= factor;
    }
    return factory.number<T>(value, suffix.substr(length));
}

std::string to_string(ELDOParser::Expression_atomContext *ctx);

std::string to_string(const std::vector<antlr4::tree::TerminalNode *> &ctx);

DelimiterType to_delimiter(ELDOParser::Expression_listContext *ctx);

DelimiterType to_delimiter(ELDOParser::Expression_function_callContext *ctx);

Operator to_operator(ELDOParser::Expression_unaryContext *ctx);

Operator to_operator(ELDOParser::Expression_operatorContext *ctx);

std::string to_string(ELDOParser::NodeContext *ctx);

// ============================================================================

Any ELDOFrontend::visitNetlist(ELDOParser::NetlistContext *ctx)
{
    return this->advance_visit(ctx, _factory.circuit("", ""));
}

Any ELDOFrontend::visitNetlist_title(ELDOParser::Netlist_titleContext *ctx)
{
    auto circuit = utility::to_check<structure::Circuit>(this->back());
    circuit->setTitle(to_string(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitInclude(ELDOParser::IncludeContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitStandard_include(ELDOParser::Standard_includeContext *ctx)
{
    return this->advance_visit(ctx, _factory.include(IncludeType::inc_standard, to_string(ctx->filepath())));
}

Any ELDOFrontend::visitVerilog_include(ELDOParser::Verilog_includeContext *ctx)
{
    return this->advance_visit(ctx, _factory.include(IncludeType::inc_hdl, to_string(ctx->filepath())));
}

Any ELDOFrontend::visitDspf_include(ELDOParser::Dspf_includeContext *ctx)
{
    return this->advance_visit(ctx, _factory.include(IncludeType::inc_ahdl, to_string(ctx->filepath())));
}

Any ELDOFrontend::visitLibrary(ELDOParser::LibraryContext *ctx)
{
    return this->advance_visit(ctx, _factory.library("", ""));
}

Any ELDOFrontend::visitLibrary_key(ELDOParser::Library_keyContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLibrary_path(ELDOParser::Library_pathContext *ctx)
{
    auto library = utility::to_check<structure::Library>(this->back());
    library->setPath(to_string(ctx->filepath()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLibrary_name(ELDOParser::Library_nameContext *ctx)
{
    auto library = utility::to<structure::Library>(this->back());
    if (library) {
        if (ctx->ID())
            library->setName(to_text(ctx->ID()));
    }
    auto library_def = utility::to<structure::LibraryDef>(this->back());
    if (library_def) {
        if (ctx->ID())
            library_def->setName(to_text(ctx->ID()));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLibrary_def(ELDOParser::Library_defContext *ctx)
{
    return this->advance_visit(ctx, _factory.libraryDef(""));
}

Any ELDOFrontend::visitLibrary_def_header(ELDOParser::Library_def_headerContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLibrary_def_content(ELDOParser::Library_def_contentContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLibrary_def_footer(ELDOParser::Library_def_footerContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSubckt(ELDOParser::SubcktContext *ctx)
{
    return this->advance_visit(ctx, _factory.subckt(""));
}

Any ELDOFrontend::visitSubckt_header(ELDOParser::Subckt_headerContext *ctx)
{
    auto subckt = utility::to_check<structure::Subckt>(this->back());
    if (ctx->ID())
        subckt->setName(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSubckt_content(ELDOParser::Subckt_contentContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSubckt_footer(ELDOParser::Subckt_footerContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAnalysis(ELDOParser::AnalysisContext *ctx)
{
    return this->advance_visit(ctx, _factory.analysis(""));
}

Any ELDOFrontend::visitAc(ELDOParser::AcContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAc_parameter_driven(ELDOParser::Ac_parameter_drivenContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("ac_parameter_driven");
    // type
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("type"),
            _factory.string(to_text(ctx->ID())), param_assign, true));
    // nb
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("nb"),
            to_number<int>(ctx->NUMBER(0)), param_assign, true));
    // fstart
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("fstart"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    // fstop
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("fstop"),
            to_number<double>(ctx->NUMBER(2)), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAc_data_driven(ELDOParser::Ac_data_drivenContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("ac_data_driven");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAc_list_driven(ELDOParser::Ac_list_drivenContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("ac_list_driven");
    // LIST
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("LIST"),
            _factory.string(to_text(ctx->ID())), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAc_adaptive(ELDOParser::Ac_adaptiveContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("ac_adaptive");
    // ADAPTIVE
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("ADAPTIVE"),
            _factory.string(to_text(ctx->ID())), param_assign, true));
    // tolerance_value
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("tolerance_value"),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    // fstart
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("fstart"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    // fstop
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("fstop"),
            to_number<double>(ctx->NUMBER(2)), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAge(ELDOParser::AgeContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("age");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitChecksoa(ELDOParser::ChecksoaContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("checksoa");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDc(ELDOParser::DcContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDc_component_analysis(ELDOParser::Dc_component_analysisContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dc_component_analysis");
    // CNAM
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("CNAM"),
            _factory.string(to_text(ctx->ID(0))), param_assign, true));
    // [L|W]
    if (ctx->ID().size() > 1) {
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("L|W"),
                _factory.string(to_text(ctx->ID(1))), param_assign, true));
    }
    // [TYPE nb]
    // Type name of the first level of variation for DC component analysis and voltage/current source analysis.
    // Can be one of the following:
    //  DEC : Keyword to select logarithmic variation.
    //  OCT : Keyword to select octave variation.
    //  LIN : Keyword to select linear variation.
    //  POI : Keyword to select a list of frequency points. POI is the same as LIST except that
    //        POI expects the number of points nb to be specified as it’s first argument.
    if (ctx->ID().size() > 2) {
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("TYPE"),
                _factory.string(to_text(ctx->ID(2))), param_assign, true));
    }
    // START
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("START"),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    // STOP
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("STOP"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    // INCR
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("INCR"),
            to_number<double>(ctx->NUMBER(2)), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDc_source_analysis(ELDOParser::Dc_source_analysisContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Check if we have the secondary source.
    bool secondary = (ctx->NUMBER().size() == 6);
    // Set the name.
    analysis->setName("dc_source_analysis");
    // SNAM
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("SNAM"),
            _factory.string(to_text(ctx->ID(0))), param_assign, true));
    // [TYPE nb]
    // Type name of the first level of variation for DC component analysis and voltage/current source analysis.
    // Can be one of the following:
    //  DEC : Keyword to select logarithmic variation.
    //  OCT : Keyword to select octave variation.
    //  LIN : Keyword to select linear variation.
    //  POI : Keyword to select a list of frequency points. POI is the same as LIST except that
    //        POI expects the number of points nb to be specified as it’s first argument.
    //  INCR : Increment of the parameter or device name to sweep. (INCR can only be used when
    //         the SWEEP keyword is preceding it. When INCR is specified, nb is the incrementing
    //         value.)
    if (((secondary) && (ctx->ID().size() == 3)) || ((!secondary) && (ctx->ID().size() == 2))) {
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("TYPE"),
                _factory.string(to_text(ctx->ID(1))), param_assign, true));
    }
    // START
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("START"),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    // STOP
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("STOP"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    // INCR
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("INCR"),
            to_number<double>(ctx->NUMBER(2)), param_assign, true));
    if (ctx->NUMBER().size() == 6) {
        // SNAM2
        size_t snam2_index = (ctx->ID().size() == 3) ? 2U : 1U;
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("SNAM2"),
                _factory.string(ctx->ID(snam2_index)->toString()), param_assign, true));
        // START2
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("START2"),
                to_number<double>(ctx->NUMBER(3)), param_assign, true));
        // STOP2
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("STOP2"),
                to_number<double>(ctx->NUMBER(4)), param_assign, true));
        // INCR2
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("INCR2"),
                to_number<double>(ctx->NUMBER(5)), param_assign, true));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDc_temperature_analysis(ELDOParser::Dc_temperature_analysisContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dc_temperature_analysis");
    // TEMP
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("TEMP"),
            _factory.string(to_text(ctx->TEMP())), param_assign, true));
    // START
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("START"),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    // STOP
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("STOP"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    // INCR
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("INCR"),
            to_number<double>(ctx->NUMBER(2)), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDc_parameter_analysis(ELDOParser::Dc_parameter_analysisContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dc_parameter_analysis");
    // PARAM
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("PARAM"),
            _factory.string(to_text(ctx->PARAM())), param_assign, true));
    // PARAM_NAME
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("PARAM_NAME"),
            _factory.string(to_text(ctx->ID(0))), param_assign, true));
    // [TYPE nb]
    if (ctx->ID().size() > 1) {
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("TYPE"),
                _factory.string(to_text(ctx->ID(1))), param_assign, true));
    }
    // START
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("START"),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    // STOP
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("STOP"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    // INCR
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("INCR"),
            to_number<double>(ctx->NUMBER(2)), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDc_data_driven_analysis(ELDOParser::Dc_data_driven_analysisContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dc_data_driven_analysis");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDchiz(ELDOParser::DchizContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dchiz");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDcmismatch(ELDOParser::DcmismatchContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dcmismatch");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDex(ELDOParser::DexContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dex");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDsp(ELDOParser::DspContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dsp");
    // waveform_name
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("waveform_name"),
            _factory.string(to_text(ctx->ID())), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDspmod(ELDOParser::DspmodContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("dspmod");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitFour(ELDOParser::FourContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("four");
    // waveform_name
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("waveform_name"),
            _factory.string(to_text(ctx->ID())), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLstb(ELDOParser::LstbContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("lstb");
    // SOURCE_NAME
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("SOURCE_NAME"),
            _factory.string(to_string(ctx->filepath())), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitMc(ELDOParser::McContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("mc");
    // RUNNO
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("RUNNO"),
            to_number<int>(ctx->NUMBER()), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitNoise(ELDOParser::NoiseContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("noise");
    auto result = visitChildren(ctx);
    // NUMS
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("NUMS"),
            to_number<int>(ctx->NUMBER()), param_assign, true));
    return result;
}

Any ELDOFrontend::visitNoisetran(ELDOParser::NoisetranContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("noisetran");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOp(ELDOParser::OpContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOp_selective(ELDOParser::Op_selectiveContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("op_selective");
    size_t id_index = 0, id_total = ctx->ID().size();
    for (auto expression : ctx->expression()) {
        // [KEYWORD]
        if (id_index++ < id_total) {
            analysis->parameters.push_back(
                _factory.parameter(
                    _factory.identifier("KEYWORD"),
                    _factory.string(ctx->ID(id_index)->toString()), param_assign, false));
        }
        auto TIME = _factory.parameter(_factory.identifier("TIME"), nullptr, param_assign, false);
        this->advance_visit(expression, TIME);
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOp_time_based(ELDOParser::Op_time_basedContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("op_time_based");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOp_dc_based(ELDOParser::Op_dc_basedContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("op_dc_based");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOptfour(ELDOParser::OptfourContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("optfour");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOptimize(ELDOParser::OptimizeContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("optimize");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOptnoise(ELDOParser::OptnoiseContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("optnoise");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitPz(ELDOParser::PzContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("pz");
    // OV
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("OV"),
            _factory.string(to_string(ctx->filepath())), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitRamp(ELDOParser::RampContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("ramp");
    // Get the type.
    std::string type = to_text(ctx->ID(0));
    // ID (DC | TRAN)
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("TYPE"),
            _factory.string(type), param_assign, true));
    // VAL | T1
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier((type == "DC" ? "VAL" : "T1")),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    if (ctx->NUMBER().size() == 2) {
        // T2
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("T2"),
                to_number<double>(ctx->NUMBER(1)), param_assign, true));
    }
    // [SIMPLIFY]
    if (ctx->ID().size() == 2) {
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("SIMPLIFY"),
                _factory.string(to_text(ctx->ID(1))), param_assign, true));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSens(ELDOParser::SensContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("sens");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSensac(ELDOParser::SensacContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("sensac");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSensparam(ELDOParser::SensparamContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("sensparam");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSnf(ELDOParser::SnfContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("snf");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSolve(ELDOParser::SolveContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSolve_parameter(ELDOParser::Solve_parameterContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("solve_parameter");
    // PARAM
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("PARAM"), _factory.string(to_text(ctx->PARAM())), param_assign, true));
    // param_name
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("param_name"), _factory.string(to_text(ctx->ID())), param_assign, true));
    // MIN
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("MIN"), to_number<double>(ctx->NUMBER(0)), param_assign, true));
    // MAX
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("MAX"), to_number<double>(ctx->NUMBER(1)), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSolve_object(ELDOParser::Solve_objectContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("solve_object");
    // obj_name
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("obj_name"),
            _factory.string(to_text(ctx->ID(0))), param_assign, true));
    // [W|L]
    if (ctx->ID().size() > 1) {
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("[W|L]"),
                _factory.string(to_text(ctx->ID(1))), param_assign, true));
    }
    // MIN
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("MIN"),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    // MAX
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("MAX"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSolve_component(ELDOParser::Solve_componentContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("solve_component");
    // CNAME
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("CNAME"),
            _factory.string(to_text(ctx->ID(0))), param_assign, true));
    // [W|L]
    if (ctx->ID().size() > 1) {
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("[W|L]"),
                _factory.string(to_text(ctx->ID(1))), param_assign, true));
    }
    // MIN
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("MIN"),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    // MAX
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("MAX"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitTf(ELDOParser::TfContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("tf");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitTran(ELDOParser::TranContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitTran_point_driven(ELDOParser::Tran_point_drivenContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("tran_point_driven");
    // Get the quantity of numbers.
    const auto n_numbers = ctx->NUMBER().size();
    // Check the quantity of ctx->NUMBER().
    if (n_numbers < 2) {
        _error("There should be at least TPRINT and TSTOP.");
    }
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("TPRINT"),
            to_number<double>(ctx->NUMBER(0)), param_assign, true));
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("TSTOP"),
            to_number<double>(ctx->NUMBER(1)), param_assign, true));
    for (size_t i = 2; i < n_numbers; ++i) {
        analysis->parameters.push_back(
            _factory.parameter(
                _factory.identifier("TSTART"),
                to_number<double>(ctx->NUMBER(i)), param_assign, true));
        if ((i + 1) < n_numbers) {
            ++i;
            analysis->parameters.push_back(
                _factory.parameter(
                    _factory.identifier("HMAX"),
                    to_number<double>(ctx->NUMBER(i)), param_assign, true));
        }
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitTran_parameterized(ELDOParser::Tran_parameterizedContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("tran_parameterized");
    // Get the quantity of expressions.
    const auto n_expressions = ctx->expression().size();
    // Check the quantity of expressions.
    if (n_expressions < 2) {
        _error("There should be at least one pair of INCRn and Tn.");
    }
    for (size_t i = 0; (i + 1) < n_expressions; i += 2) {
        this->advance_visit(
            ctx->expression(i),
            _factory.parameter(_factory.identifier("INCRn"),
                               nullptr, param_assign, true));
        this->advance_visit(
            ctx->expression(i + 1),
            _factory.parameter(_factory.identifier("Tn"),
                               nullptr, param_assign, true));
    }
    if (ctx->parameter_list())
        return this->visitChildren(ctx->parameter_list());
    return 0;
}

Any ELDOFrontend::visitTran_data_driven(ELDOParser::Tran_data_drivenContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("tran_data_driven");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitWcase(ELDOParser::WcaseContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("wcase");
    // Set the type.
    analysis->parameters.push_back(
        _factory.parameter(
            _factory.identifier("TYPE"),
            _factory.string(to_text(ctx->ID())), param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitExtract(ELDOParser::ExtractContext *ctx)
{
    auto analysis = utility::to_check<structure::Analysis>(this->back());
    // Set the name.
    analysis->setName("extract");
    return visitChildren(ctx);
}

Any ELDOFrontend::visitGlobal(ELDOParser::GlobalContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitModel(ELDOParser::ModelContext *ctx)
{
    return this->advance_visit(ctx, _factory.model("", "", "", ""));
}

Any ELDOFrontend::visitModel_lib(ELDOParser::Model_libContext *ctx)
{
    auto model = utility::to_check<structure::Model>(this->back());
    if (ctx->ID())
        model->setLibrary(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitModel_name(ELDOParser::Model_nameContext *ctx)
{
    auto model = utility::to_check<structure::Model>(this->back());
    if (ctx->ID())
        model->setName(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitModel_master(ELDOParser::Model_masterContext *ctx)
{
    auto model = utility::to_check<structure::Model>(this->back());
    if (ctx->ID())
        model->setMaster(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitModel_lib_type(ELDOParser::Model_lib_typeContext *ctx)
{
    auto model = utility::to_check<structure::Model>(this->back());
    if (ctx->ID())
        model->setLibraryType(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitControl(ELDOParser::ControlContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAlter(ELDOParser::AlterContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAlter_definition(ELDOParser::Alter_definitionContext *ctx)
{
    return this->advance_visit(ctx, _factory.controlScope("", ctrl_altergroup));
}

Any ELDOFrontend::visitAlter_header(ELDOParser::Alter_headerContext *ctx)
{
    auto control_scope = utility::to_check<structure::ControlScope>(this->back());
    control_scope->setName(to_string(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAlter_content(ELDOParser::Alter_contentContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitAlter_footer(ELDOParser::Alter_footerContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSave(ELDOParser::SaveContext *ctx)
{
    return this->advance_visit(ctx, _factory.control("", ctrl_save));
}

Any ELDOFrontend::visitSave_file(ELDOParser::Save_fileContext *ctx)
{
    this->add_to_parent(
        _factory.parameter(
            _factory.identifier((ctx->ID() ? to_text(ctx->ID()) : "")),
            _factory.string(to_string(ctx->filepath())),
            param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSave_when(ELDOParser::Save_whenContext *ctx)
{
    if (ctx->ID()) {
        this->add_to_parent(
            _factory.parameter(
                _factory.identifier("when"),
                _factory.identifier(to_text(ctx->ID())),
                param_assign, true));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOption(ELDOParser::OptionContext *ctx)
{
    return this->advance_visit(ctx, _factory.control("", ctrl_option));
}

Any ELDOFrontend::visitNodeset(ELDOParser::NodesetContext *ctx)
{
    return this->advance_visit(ctx, _factory.control("", ctrl_nodeset));
}

Any ELDOFrontend::visitCall_tcl(ELDOParser::Call_tclContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitCall_tcl_when(ELDOParser::Call_tcl_whenContext *ctx)
{
    //check: WHEN EQUAL (START | START_OF_RUN)
    return visitChildren(ctx);
}

Any ELDOFrontend::visitUse_tcl(ELDOParser::Use_tclContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDefmac(ELDOParser::DefmacContext *ctx)
{
    return this->advance_visit(ctx, _factory.control("", ctrl_defmac));
}

Any ELDOFrontend::visitChrent(ELDOParser::ChrentContext *ctx)
{
    auto chrent = _factory.control("", ctrl_chrent);
    chrent->parameters.push_back(_factory.parameter(nullptr, _factory.identifier(to_string(ctx->node())), param_assign, true));
    return this->advance_visit(ctx->chrent_behaviour(), chrent);
}

Any ELDOFrontend::visitChrent_behaviour(ELDOParser::Chrent_behaviourContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitChrent_point(ELDOParser::Chrent_pointContext *ctx)
{
    auto ctrl   = utility::to_check<structure::Control>(this->back());
    auto result = visitChildren(ctx);
    if (ctx->NUMBER()) {
        ctrl->parameters.push_back(_factory.parameter(nullptr, to_number<double>(ctx->NUMBER()), param_assign, true));
    }
    return result;
}

Any ELDOFrontend::visitChrent_pair(ELDOParser::Chrent_pairContext *ctx)
{
    auto ctrl = utility::to_check<structure::Control>(this->back());
    this->add_to_parent(
        _factory.parameter(
            nullptr,
            _factory.valuePair(to_number<double>(ctx->NUMBER(0)), to_number<double>(ctx->NUMBER(1))),
            param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitIc(ELDOParser::IcContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitIc_content(ELDOParser::Ic_contentContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitIc_subckt(ELDOParser::Ic_subcktContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitPrint(ELDOParser::PrintContext *ctx)
{
    return this->advance_visit(
        ctx,
        _factory.control(
            ctx->ID() ? to_text(ctx->ID()) : "", ctrl_print));
}

Any ELDOFrontend::visitPlot(ELDOParser::PlotContext *ctx)
{
    return this->advance_visit(
        ctx,
        _factory.control(
            ctx->ID() ? to_text(ctx->ID()) : "", ctrl_plot));
}

Any ELDOFrontend::visitFfile(ELDOParser::FfileContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitFfile_tabulation(ELDOParser::Ffile_tabulationContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitFfile_singleline(ELDOParser::Ffile_singlelineContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitFfile_unit(ELDOParser::Ffile_unitContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitFfile_storage_format(ELDOParser::Ffile_storage_formatContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitProbe(ELDOParser::ProbeContext *ctx)
{
    auto ctrl = _factory.control("", ctrl_probe);
    if (ctx->ID()) {
        ctrl->parameters.push_back(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->ID())), param_assign, false));
    }
    return this->advance_visit(ctx, ctrl);
}

Any ELDOFrontend::visitDefwave(ELDOParser::DefwaveContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitTemp(ELDOParser::TempContext *ctx)
{
    auto ctrl = _factory.control("", ctrl_temp);
    for (size_t i = 0; i < ctx->NUMBER().size(); ++i) {
        ctrl->parameters.push_back(_factory.parameter(nullptr, to_number<double>(ctx->NUMBER(i)), param_assign, false));
    }
    return this->advance_visit(ctx, ctrl);
}

Any ELDOFrontend::visitMeas(ELDOParser::MeasContext *ctx)
{
    auto ctrl = _factory.control("", ctrl_meas);
    return this->advance_visit(ctx, ctrl);
}

Any ELDOFrontend::visitMeas_info(ELDOParser::Meas_infoContext *ctx)
{
    this->add_to_parent(
        _factory.parameter(
            _factory.identifier("ANALYSIS_INFO"),
            _factory.identifier(to_text(ctx->ID())),
            param_assign,
            true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitMeas_vect(ELDOParser::Meas_vectContext *ctx)
{
    this->add_to_parent(
        _factory.parameter(
            nullptr,
            _factory.identifier(to_text(ctx->VECT())),
            param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitMeas_catvect(ELDOParser::Meas_catvectContext *ctx)
{
    this->add_to_parent(
        _factory.parameter(
            nullptr,
            _factory.identifier(to_text(ctx->CATVECT())),
            param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitMeas_label_name(ELDOParser::Meas_label_nameContext *ctx)
{
    this->add_to_parent(
        _factory.parameter(
            _factory.identifier("label_name"),
            _factory.identifier(to_text(ctx->ID())),
            param_assign,
            true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitMeas_configuration(ELDOParser::Meas_configurationContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitMeas_find(ELDOParser::Meas_findContext *ctx)
{
    return this->advance_visit(
        ctx->expression(),
        _factory.parameter(
            _factory.identifier(to_text(ctx->FIND())),
            nullptr,
            param_no_equal, false));
}

Any ELDOFrontend::visitMeas_at(ELDOParser::Meas_atContext *ctx)
{
    return this->advance_visit(
        ctx->expression(),
        _factory.parameter(
            _factory.identifier(to_text(ctx->AT())),
            nullptr,
            param_no_equal, false));
}

Any ELDOFrontend::visitMeas_when(ELDOParser::Meas_whenContext *ctx)
{
    return this->advance_visit(
        ctx->expression(),
        _factory.parameter(
            _factory.identifier(to_text(ctx->WHEN())),
            nullptr,
            param_no_equal, false));
}

Any ELDOFrontend::visitMeas_derivative(ELDOParser::Meas_derivativeContext *ctx)
{
    return this->advance_visit(
        ctx->expression(),
        _factory.parameter(
            _factory.identifier(to_text(ctx->DERIVATIVE())),
            nullptr,
            param_no_equal, false));
}

Any ELDOFrontend::visitMeas_param(ELDOParser::Meas_paramContext *ctx)
{
    return this->advance_visit(
        ctx->expression(),
        _factory.parameter(
            _factory.identifier(to_text(ctx->PARAM())),
            nullptr,
            param_no_equal, false));
}

Any ELDOFrontend::visitMeas_trig(ELDOParser::Meas_trigContext *ctx)
{
    this->add_to_parent(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->TRIG())), param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitMeas_targ(ELDOParser::Meas_targContext *ctx)
{
    this->add_to_parent(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->TARG())), param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitConnect(ELDOParser::ConnectContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitGlobal_declarations(ELDOParser::Global_declarationsContext *ctx)
{
    // A `.param` in the body of a subcircuit defines local parameters, which an
    // instance cannot override: they are kept apart from those of the `.subckt` line
    // (Subckt::parameters), otherwise no backend could write either kind back.
    if (utility::to<structure::Subckt>(this->back()))
        return this->advance_visit(ctx, _factory.control("", ctrl_param));
    return visitChildren(ctx);
}

/// @brief Moves the optional nodes and the model of a diode or a bipolar transistor out of its parameters.
/// @details The grammar reads two nodes for a diode and three for a bipolar transistor,
/// so the names written after them ended up among the parameters, without a value, and
/// the master stayed empty: `Q1 c b e s LATPNP M=8` gave the nodes c b e and the
/// parameters `s`, `LATPNP` and `M=8`. A grammar rule cannot tell a node from a model,
/// since both are names. As SPICE writes them, the leading names without a value are the
/// optional nodes followed by the model: the last one is the model, the ones before it
/// are nodes (substrate, then thermal node, for a transistor). `OFF` is a keyword, not a
/// name. A numeric fourth node, read as a number, stays among the parameters as before.
static void move_nodes_and_model(const std::shared_ptr<structure::Component> &component)
{
    const DeviceType type = component->getDeviceType();
    if (((type != dev_diode) && (type != dev_bjt)) || !component->getMaster().empty())
        return;
    std::vector<std::shared_ptr<structure::Parameter>> names;
    for (size_t i = 0; i < component->parameters.size(); ++i) {
        const auto parameter  = component->parameters[i];
        const auto identifier = std::dynamic_pointer_cast<structure::Identifier>(parameter->getLeft());
        if (!identifier || parameter->getRight() || parameter->getHideName() || (parameter->getType() != param_assign) ||
            (utility::to_lower(identifier->getName()) == "off"))
            break;
        names.push_back(parameter);
    }
    // `Dxx NP NN MNAME` and `Qxx NC NB NE [NS] [TH] MNAME`.
    const size_t most = (type == dev_bjt) ? 3 : 1;
    if (names.empty() || (names.size() > most))
        return;
    Factory factory;
    for (size_t i = 0; i + 1 < names.size(); ++i) {
        component->nodes.push_back(factory.node(std::dynamic_pointer_cast<structure::Identifier>(names[i]->getLeft())->getName()));
        component->parameters.remove(names[i]);
    }
    component->setMaster(std::dynamic_pointer_cast<structure::Identifier>(names.back()->getLeft())->getName());
    component->parameters.remove(names.back());
}

Any ELDOFrontend::visitComponent(ELDOParser::ComponentContext *ctx)
{
#if 0
    for (antlr4::Token *token : tokens.getHiddenTokensToLeft(ctx->getStart()->getTokenIndex())) {
        std::cout << "-" << token->getText();
    }
    for (antlr4::Token *token : tokens.getHiddenTokensToLeft(ctx->getStop()->getTokenIndex())) {
        std::cout << "+" << token->getText();
    }
#endif
    auto component = _factory.component("", "");
    auto result    = this->advance_visit(ctx, component);
    move_nodes_and_model(component);
    return result;
}

Any ELDOFrontend::visitComponent_type(ELDOParser::Component_typeContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitComponent_attribute(ELDOParser::Component_attributeContext *ctx)
{
    return visitChildren(ctx);
}

/// @brief Keeps an expression written between apexes, such as `'2*wn'`, as an expression.
/// @details The factory strips the apexes of strings and names, so `w='2*wn'` used to
/// become the name `2*wn`, which no backend could write as an expression (ngspice needs
/// it in braces, Eldo in apexes). The text between the apexes is kept as it is, in a list
/// delimited by apexes: Eldo writes it back as `'2*wn'`, ngspice as `{2*wn}` and Spectre
/// as `2*wn`. The text is not parsed, so it keeps exactly the meaning it had. A single
/// value (`'400n'`, `'wn'`) is left as it was, so that it is written exactly as before.
/// @param quoted the token, apexes included.
/// @return the list holding the expression, or null for a single value.
static std::shared_ptr<structure::Value> apex_expression(const std::string &quoted)
{
    if ((quoted.size() < 3) || (quoted.front() != '\'') || (quoted.back() != '\''))
        return nullptr;
    const std::string text = utility::trim(quoted.substr(1, quoted.size() - 2), " \t");
    static const std::regex number(R"(^[+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?[A-Za-z]*$)");
    static const std::regex name(R"(^[A-Za-z_][A-Za-z0-9_.$!#@:]*$)");
    if (text.empty() || std::regex_match(text, number) || std::regex_match(text, name))
        return nullptr;
    Factory factory;
    // `'{vref}'`, as Virtuoso writes the values of a source for HSPICE: the braces
    // already delimit the expression. Kept as a list in braces, which Eldo and ngspice
    // write `{vref}` as before, and Spectre `(vref)`.
    if ((text.size() > 2) && (text.front() == '{') && (text.back() == '}') &&
        (text.find_first_of("{}", 1) == text.size() - 1)) {
        auto list = factory.valueList(dlm_curly);
        list->values.push_back(factory.identifier(utility::trim(text.substr(1, text.size() - 2), " \t")));
        return list;
    }
    auto list = factory.valueList(dlm_apex);
    list->values.push_back(factory.identifier(text));
    return list;
}

Any ELDOFrontend::visitComponent_value(ELDOParser::Component_valueContext *ctx)
{
    if (ctx->STRING()) {
        auto expression = apex_expression(to_text(ctx->STRING()));
        this->add_to_parent(_factory.parameter(
            nullptr, expression ? expression : std::shared_ptr<structure::Value>(_factory.string(to_text(ctx->STRING()))),
            param_assign, false));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitComponent_parameter_list(ELDOParser::Component_parameter_listContext *ctx)
{
    if (ctx->PARAM_LIST_START())
        this->add_to_parent(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->PARAM_LIST_START())), param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitComponent_analysis(ELDOParser::Component_analysisContext *ctx)
{
    // `DC 1.8` and `AC 1` of a source: keep the keyword with its value. Visiting only
    // the expression dropped the keyword, and `V1 a 0 DC 1.8 AC 1` was written back
    // as `V1 a 0 1.8 1`.
    const std::string keyword = ctx->DC() ? to_text(ctx->DC()) : to_text(ctx->AC());
    auto parameter            = _factory.parameter(_factory.identifier(keyword), nullptr, param_no_equal, false);
    return this->advance_visit(ctx, parameter);
}

Any ELDOFrontend::visitComponent_positional_keywork(ELDOParser::Component_positional_keyworkContext *ctx)
{
    if (ctx->NOISE())
        this->add_to_parent(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->NOISE())), param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitComponent_pin_list(ELDOParser::Component_pin_listContext *ctx)
{
    if (ctx->PIN_LIST_START())
        this->add_to_parent(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->PIN_LIST_START())), param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitComponent_port_list(ELDOParser::Component_port_listContext *ctx)
{
    if (ctx->PORT_LIST_START())
        this->add_to_parent(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->PORT_LIST_START())), param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitComponent_net_list(ELDOParser::Component_net_listContext *ctx)
{
    if (ctx->NET_LIST_START())
        this->add_to_parent(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->NET_LIST_START())), param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitComponent_coupling_list(ELDOParser::Component_coupling_listContext *ctx)
{
    if (ctx->COUPLING_LIST_START())
        this->add_to_parent(_factory.parameter(nullptr, _factory.identifier(to_text(ctx->COUPLING_LIST_START())), param_assign, false));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitComponent_table(ELDOParser::Component_tableContext *ctx)
{
    auto table_list = _factory.valueList(dlm_none);
    this->push(table_list);
    Any result = this->visitChildren(ctx->expression());
    this->pop();
    auto parameter = _factory.parameter(nullptr, table_list, param_tabular, false);
    this->add_to_parent(parameter);
    return result;
}

Any ELDOFrontend::visitComponent_value_list(ELDOParser::Component_value_listContext *ctx)
{
    std::string name;
    Any result;
    if (ctx->PULSE())
        name = to_text(ctx->PULSE());
    else if (ctx->SIN())
        name = to_text(ctx->SIN());
    else if (ctx->SFFM())
        name = to_text(ctx->SFFM());
    else if (ctx->PULSE())
        name = to_text(ctx->PULSE());
    else if (ctx->PWL())
        name = to_text(ctx->PWL());
    else if (ctx->EXP())
        name = to_text(ctx->EXP());
    else
        std::cerr << "Cannot identify the type of value list.\n";
    auto table_list = _factory.valueList(dlm_round);
    this->push(table_list);
    for (size_t i = 0; i < ctx->expression().size(); ++i) {
        result = visitChildren(ctx->expression(i));
    }
    this->pop();
    auto parameter = _factory.parameter(_factory.identifier(name), table_list, param_list, false);
    this->add_to_parent(parameter);
    return result;
}

Any ELDOFrontend::visitInterp_type(ELDOParser::Interp_typeContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitResistor(ELDOParser::ResistorContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->RESISTOR()));
    component->setDeviceType(dev_resistor);
    if (ctx->ID()) {
        component->setMaster(to_text(ctx->ID()));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitCapacitor(ELDOParser::CapacitorContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->CAPACITOR()));
    component->setDeviceType(dev_capacitor);
    if (ctx->ID()) {
        component->setMaster(to_text(ctx->ID()));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitInductor(ELDOParser::InductorContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->INDUCTOR()));
    component->setDeviceType(dev_inductor);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitCoupled_inductor(ELDOParser::Coupled_inductorContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->COUPLED_INDUCTOR()));
    component->setDeviceType(dev_mutual_inductor);
    component->parameters.push_back(
        _factory.parameter(
            _factory.identifier("Lyy"),
            _factory.string(to_text(ctx->ID(0))),
            param_assign, true));
    component->parameters.push_back(
        _factory.parameter(
            _factory.identifier("Lzz"),
            _factory.string(to_text(ctx->ID(1))),
            param_assign, true));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitDiffusion_resistor(ELDOParser::Diffusion_resistorContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->DIFFUSION_RESISTOR()));
    component->setDeviceType(dev_other);
    component->setMaster(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitTransmission_line(ELDOParser::Transmission_lineContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->TRANSMISSION_LINE()));
    component->setDeviceType(dev_tline);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLossy_transmission_line(ELDOParser::Lossy_transmission_lineContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->LOSSY_TRANSMISSION_LINE()));
    component->setDeviceType(dev_other);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLtl_w_model(ELDOParser::Ltl_w_modelContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->LTL_W_MODEL()));
    component->setDeviceType(dev_other);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitLtl_u_model(ELDOParser::Ltl_u_modelContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->LTL_U_MODEL()));
    component->setDeviceType(dev_other);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitJunction_diode(ELDOParser::Junction_diodeContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->JUNCTION_DIODE()));
    component->setDeviceType(dev_diode);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitBjt(ELDOParser::BjtContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->BJT()));
    component->setDeviceType(dev_bjt);
    //component->setMaster(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitJfet(ELDOParser::JfetContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->JFET()));
    component->setDeviceType(dev_jfet);
    component->setMaster(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitMosfet(ELDOParser::MosfetContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->MOSFET()));
    component->setDeviceType(dev_mosfet);
    component->setMaster(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSubckt_instance(ELDOParser::Subckt_instanceContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->SUBCK_INSTANCE()));
    component->setDeviceType(dev_subckt_instance);
    component->setMaster(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitIvsource(ELDOParser::IvsourceContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->IVSOURCE()));
    component->setDeviceType(dev_vsource);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitIcsource(ELDOParser::IcsourceContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->ICSOURCE()));
    component->setDeviceType(dev_isource);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitVcvs(ELDOParser::VcvsContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->VCVS()));
    component->setDeviceType(dev_vcvs);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitCccs(ELDOParser::CccsContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->CCCS()));
    component->setDeviceType(dev_cccs);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitVccs(ELDOParser::VccsContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->VCCS()));
    component->setDeviceType(dev_vccs);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitCcvs(ELDOParser::CcvsContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->CCVS()));
    component->setDeviceType(dev_ccvs);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitNoise_function(ELDOParser::Noise_functionContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->NOISE()));
    component->setDeviceType(dev_other);
    return visitChildren(ctx);
}

Any ELDOFrontend::visitSw(ELDOParser::SwContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->SW()));
    component->setDeviceType(dev_switch);
    if (ctx->ID())
        component->setMaster(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitOperational_amplifier(ELDOParser::Operational_amplifierContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setName(to_text(ctx->OPA()));
    component->setDeviceType(dev_other);
    if (ctx->ID())
        component->setMaster(to_text(ctx->ID()));
    return visitChildren(ctx);
}

Any ELDOFrontend::visitTwo_input_gate(ELDOParser::Two_input_gateContext *ctx)
{
    auto component = utility::to_check<structure::Component>(this->back());
    component->setDeviceType(dev_other);
    if (ctx->DIG_NAND())
        component->setName(to_text(ctx->DIG_NAND()));
    if (ctx->DIG_AND())
        component->setName(to_text(ctx->DIG_AND()));
    if (ctx->DIG_OR())
        component->setName(to_text(ctx->DIG_OR()));
    if (ctx->DIG_NOR())
        component->setName(to_text(ctx->DIG_NOR()));
    if (ctx->DIG_XOR())
        component->setName(to_text(ctx->DIG_XOR()));
    const auto n_ids = ctx->ID().size();
    if (n_ids == 1) {
        component->setMaster(to_text(ctx->ID(0)));
    } else if (n_ids >= 2) {
        component->parameters.push_back(
            _factory.parameter(
                _factory.identifier("REF1"),
                _factory.string(to_text(ctx->ID(0))), param_assign, true));
        component->parameters.push_back(
            _factory.parameter(
                _factory.identifier("REF2"),
                _factory.string(to_text(ctx->ID(1))), param_assign, true));
        if (n_ids == 3)
            component->setMaster(to_text(ctx->ID(2)));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitEnd(ELDOParser::EndContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitExpression(ELDOParser::ExpressionContext *ctx)
{
    if (ctx->expression().size() == 2 && ctx->expression_operator()) {
        return this->advance_visit(
            ctx,
            _factory.expression(
                to_operator(ctx->expression_operator()),
                nullptr,
                nullptr));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitExpression_unary(ELDOParser::Expression_unaryContext *ctx)
{
    auto unary = _factory.expressionUnary(ctx->PLUS() ? op_plus : op_minus, nullptr);
    // A sign right after an operand, either attached to it (`t-25`) or followed by a
    // blank (`t - 25`), is a subtraction that the grammar read as the sign of a new list
    // item; a sign after a blank and attached to its value (`1n -1`) is a sign.
    antlr4::Token *sign = ctx->getStart();
    const size_t index  = sign->getTokenIndex();
    if ((index > 0) && (index + 1 < tokens.size())) {
        antlr4::Token *previous = tokens.get(index - 1);
        antlr4::Token *next     = tokens.get(index + 1);
        const size_t type       = previous->getType();
        const bool after_operand = (type == ELDOParser::ID) || (type == ELDOParser::NUMBER) || (type == ELDOParser::STRING) ||
                                   (type == ELDOParser::PERCENTAGE) || (type == ELDOParser::CLOSE_ROUND) ||
                                   (type == ELDOParser::CLOSE_CURLY) || (type == ELDOParser::CLOSE_SQUARE);
        const bool blank_before = previous->getStopIndex() + 1 < sign->getStartIndex();
        const bool blank_after  = sign->getStopIndex() + 1 < next->getStartIndex();
        if (after_operand && (!blank_before || blank_after))
            _binary_signs[unary.get()] = unary->getOperator();
    }
    return this->advance_visit(ctx, unary);
}

/// @brief Tells whether the token before @p token ends an operand and touches @p token.
/// @details The lexer reads `-25` as one signed number, so `(x-25)` is the list (x, -25):
/// a signed number that touches the operand before it is a subtraction.
static bool touches_operand(antlr4::CommonTokenStream &tokens, antlr4::Token *token)
{
    const size_t index = token->getTokenIndex();
    if (index == 0)
        return false;
    antlr4::Token *previous = tokens.get(index - 1);
    const size_t type       = previous->getType();
    const bool after_operand = (type == ELDOParser::ID) || (type == ELDOParser::NUMBER) || (type == ELDOParser::STRING) ||
                               (type == ELDOParser::PERCENTAGE) || (type == ELDOParser::CLOSE_ROUND) ||
                               (type == ELDOParser::CLOSE_CURLY) || (type == ELDOParser::CLOSE_SQUARE);
    return after_operand && (previous->getStopIndex() + 1 == token->getStartIndex());
}

namespace
{
using ValuePointer = std::shared_ptr<structure::Value>;

/// @brief Rebuilds the expressions of a tree read by the Eldo grammar (see ELDOFrontend::normalizeExpressions()).
class ExpressionNormalizer {
public:
    explicit ExpressionNormalizer(const std::map<const structure::Value *, Operator> &binary_signs)
        : _binary_signs(binary_signs)
    {
    }

    /// @brief Normalizes the values of the parameters of an object and of what it contains.
    void object(const std::shared_ptr<structure::Object> &object)
    {
        if (auto circuit = utility::to<structure::Circuit>(object)) {
            parameters(circuit->parameters);
            for (const auto &child : circuit->content)
                this->object(child);
        } else if (auto subckt = utility::to<structure::Subckt>(object)) {
            parameters(subckt->parameters);
            for (const auto &child : subckt->content)
                this->object(child);
        } else if (auto scope = utility::to<structure::ControlScope>(object)) {
            parameters(scope->parameters);
            for (const auto &child : scope->content)
                this->object(child);
        } else if (auto library = utility::to<structure::LibraryDef>(object)) {
            for (const auto &child : library->content)
                this->object(child);
        } else if (auto component = utility::to<structure::Component>(object)) {
            parameters(component->parameters);
        } else if (auto model = utility::to<structure::Model>(object)) {
            parameters(model->parameters);
        } else if (auto control = utility::to<structure::Control>(object)) {
            parameters(control->parameters);
        } else if (auto analysis = utility::to<structure::Analysis>(object)) {
            parameters(analysis->parameters);
        } else if (auto include = utility::to<structure::Include>(object)) {
            parameters(include->parameters);
        }
    }

private:
    const std::map<const structure::Value *, Operator> &_binary_signs;
    Factory _factory;

    template <typename List>
    void parameters(List &list)
    {
        for (const auto &parameter : list)
            this->parameter(parameter);
    }

    void parameter(const std::shared_ptr<structure::Parameter> &parameter)
    {
        ValuePointer right = parameter->getRight();
        if (!right)
            return;
        parameter->setRight(nullptr);
        // The values of a source function (`PULSE(0 1 1n -1)`) are a list: none is a
        // subtraction, whatever the blanks.
        if (auto list = utility::to<structure::ValueList>(right); list && (parameter->getType() == param_list)) {
            std::vector<ValuePointer> items(list->values.begin(), list->values.end());
            list->values.clear();
            for (const auto &item : items)
                list->values.push_back(value(item));
            parameter->setRight(list);
            return;
        }
        parameter->setRight(value(right));
    }

    bool chained(const ValuePointer &value) const
    {
        auto expression = utility::to<structure::Expression>(value);
        return expression && expression->getFirst() && expression->getSecond() &&
               (operator_precedence(expression->getOperator()) > 0);
    }

    bool binary_sign(const ValuePointer &value) const
    {
        return value && _binary_signs.count(value.get());
    }

    /// @brief Splits a value whose sign is a subtraction (or an addition) into the operator
    /// and the operand: `-25` into minus and 25. The operand is detached from the value.
    ValuePointer operand_of_sign(const ValuePointer &value, Operator &op)
    {
        op = _binary_signs.at(value.get());
        if (auto unary = utility::to<structure::ExpressionUnary>(value)) {
            ValuePointer operand = unary->getValue();
            unary->setValue(nullptr);
            return operand;
        }
        if (auto number = utility::to<structure::Number<double>>(value))
            return _factory.number<double>(std::abs(number->getValue()), number->getUnit());
        return value;
    }

    /// @brief Detaches the operands and operators of a chain, in the order of the text.
    void flatten(const ValuePointer &value, std::vector<ValuePointer> &operands, std::vector<Operator> &operators)
    {
        if (chained(value)) {
            auto expression     = utility::to<structure::Expression>(value);
            ValuePointer first  = expression->getFirst();
            ValuePointer second = expression->getSecond();
            expression->setFirst(nullptr);
            expression->setSecond(nullptr);
            flatten(first, operands, operators);
            operators.push_back(expression->getOperator());
            flatten(second, operands, operators);
            return;
        }
        auto unary = utility::to<structure::ExpressionUnary>(value);
        if (unary && chained(unary->getValue())) {
            // `-x+y` was read as -(x+y): the sign belongs to the first operand.
            ValuePointer operand = unary->getValue();
            unary->setValue(nullptr);
            const size_t first = operands.size();
            flatten(operand, operands, operators);
            ValuePointer head = operands[first];
            operands[first]   = unary;
            unary->setValue(head);
            return;
        }
        operands.push_back(this->value(value));
    }

    /// @brief Builds the tree of a chain with the precedence and associativity of the operators.
    ValuePointer build(std::vector<ValuePointer> &operands, const std::vector<Operator> &operators)
    {
        std::vector<ValuePointer> values{ operands[0] };
        std::vector<Operator> pending;
        auto reduce = [&]() {
            ValuePointer right = values.back();
            values.pop_back();
            ValuePointer left = values.back();
            values.pop_back();
            values.push_back(_factory.expression(pending.back(), left, right));
            pending.pop_back();
        };
        for (size_t i = 0; i < operators.size(); ++i) {
            const int precedence = operator_precedence(operators[i]);
            while (!pending.empty()) {
                const int top = operator_precedence(pending.back());
                // `**` groups from the right, the others from the left.
                if ((top > precedence) || ((top == precedence) && (operators[i] != op_pow)))
                    reduce();
                else
                    break;
            }
            pending.push_back(operators[i]);
            values.push_back(operands[i + 1]);
        }
        while (!pending.empty())
            reduce();
        return values.back();
    }

    /// @brief Turns `t`, `-25` (two items) back into `t-25`.
    std::vector<ValuePointer> merge(const std::vector<ValuePointer> &items)
    {
        std::vector<ValuePointer> merged;
        for (const auto &item : items) {
            if (!merged.empty() && binary_sign(item)) {
                Operator op          = op_minus;
                ValuePointer operand = operand_of_sign(item, op);
                ValuePointer left    = merged.back();
                merged.pop_back();
                merged.push_back(_factory.expression(op, left, operand));
            } else {
                merged.push_back(item);
            }
        }
        return merged;
    }

    ValuePointer value(const ValuePointer &value)
    {
        if (!value)
            return value;
        auto unary = utility::to<structure::ExpressionUnary>(value);
        if (chained(value) || (unary && chained(unary->getValue()))) {
            std::vector<ValuePointer> operands;
            std::vector<Operator> operators;
            flatten(value, operands, operators);
            return build(operands, operators);
        }
        if (unary) {
            ValuePointer operand = unary->getValue();
            unary->setValue(nullptr);
            unary->setValue(this->value(operand));
            return value;
        }
        if (auto expression = utility::to<structure::Expression>(value)) {
            ValuePointer first  = expression->getFirst();
            ValuePointer second = expression->getSecond();
            expression->setFirst(nullptr);
            expression->setSecond(nullptr);
            expression->setFirst(this->value(first));
            expression->setSecond(this->value(second));
            return value;
        }
        if (auto list = utility::to<structure::ValueList>(value)) {
            std::vector<ValuePointer> items(list->values.begin(), list->values.end());
            list->values.clear();
            for (const auto &item : merge(items))
                list->values.push_back(this->value(item));
            return value;
        }
        if (auto call = utility::to<structure::FunctionCall>(value)) {
            // The arguments: a positional argument that is a subtraction read as a
            // sign joins the argument before it.
            std::vector<std::shared_ptr<structure::Parameter>> arguments(call->parameters.begin(), call->parameters.end());
            call->parameters.clear();
            std::vector<std::shared_ptr<structure::Parameter>> kept;
            for (const auto &argument : arguments) {
                if (!kept.empty() && !argument->getLeft() && !kept.back()->getLeft() && kept.back()->getRight() &&
                    binary_sign(argument->getRight())) {
                    Operator op          = op_minus;
                    ValuePointer signed_value = argument->getRight();
                    argument->setRight(nullptr);
                    ValuePointer operand = operand_of_sign(signed_value, op);
                    ValuePointer left    = kept.back()->getRight();
                    kept.back()->setRight(nullptr);
                    kept.back()->setRight(_factory.expression(op, left, operand));
                    continue;
                }
                kept.push_back(argument);
            }
            for (const auto &argument : kept) {
                this->parameter(argument);
                call->parameters.push_back(argument);
            }
            return value;
        }
        return value;
    }
};
} // namespace

void ELDOFrontend::normalizeExpressions()
{
    if (_root)
        ExpressionNormalizer(_binary_signs).object(_root);
}

Any ELDOFrontend::visitExpression_function_call(ELDOParser::Expression_function_callContext *ctx)
{
    std::string name;
    if (ctx->ID()) {
        name = to_text(ctx->ID());
    } else if (ctx->MOD()) {
        name = to_text(ctx->MOD());
    } else {
        name = to_text(ctx->MODEL());
    }
    return this->advance_visit(ctx, _factory.functionCall(name));
    //auto function_call = _factory.functionCall(name);
    //this->push(function_call);
    //for (size_t i = 0; i < ctx->expression().size(); ++i) {
    //    this->visitExpression(ctx->expression(i));
    //}
    //this->pop();
    //this->add_to_parent(function_call);
    //return Any();
}

Any ELDOFrontend::visitExpression_list(ELDOParser::Expression_listContext *ctx)
{
    return this->advance_visit(ctx, _factory.valueList(to_delimiter(ctx)));
}

Any ELDOFrontend::visitExpression_operator(ELDOParser::Expression_operatorContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitExpression_atom(ELDOParser::Expression_atomContext *ctx)
{
    if (ctx->NUMBER()) {
        auto number            = to_number<double>(ctx->NUMBER());
        antlr4::Token *token   = ctx->NUMBER()->getSymbol();
        const std::string text = token->getText();
        if (!text.empty() && ((text[0] == '-') || (text[0] == '+')) && touches_operand(tokens, token))
            _binary_signs[number.get()] = (text[0] == '-') ? op_minus : op_plus;
        return this->advance_visit(ctx, number);
    }
    if (ctx->STRING()) {
        if (auto expression = apex_expression(to_text(ctx->STRING())))
            return this->advance_visit(ctx, expression);
    }
    return this->advance_visit(ctx, _factory.identifier(to_string(ctx)));
}

Any ELDOFrontend::visitNode_mapping(ELDOParser::Node_mappingContext *ctx)
{
    this->add_to_parent(
        _factory.parameter(
            _factory.identifier(to_string(ctx->node(0))),
            _factory.identifier(to_string(ctx->node(1))),
            param_assign,
            false));
    return Any();
}

Any ELDOFrontend::visitNode(ELDOParser::NodeContext *ctx)
{
    return this->advance_visit(ctx, _factory.node(to_string(ctx)));
}

Any ELDOFrontend::visitParameter(ELDOParser::ParameterContext *ctx)
{
    auto parameter = _factory.parameter(nullptr, nullptr, param_assign, false);
    auto result    = this->advance_visit(ctx, parameter);
#if 0
    if (result.isNotNull()) {
        if (!parameter->getRight()) {
            parameter->setRight(_factory.identifier(parameter->getName()));
            parameter->setName("");
        }
    }
#endif
    return result;
}

Any ELDOFrontend::visitParameter_lhs(ELDOParser::Parameter_lhsContext *ctx)
{
    auto parameter = utility::to<structure::Parameter>(this->back());
    assert(parameter->getLeft() == nullptr);
    if (ctx->ID()) {
        parameter->setLeft(_factory.identifier(to_text(ctx->ID())));
    } else if (ctx->MOD()) {
        parameter->setLeft(_factory.identifier(to_text(ctx->MOD())));
    } else if (ctx->MODEL()) {
        parameter->setLeft(_factory.identifier(to_text(ctx->MODEL())));
    }
    return visitChildren(ctx);
}

Any ELDOFrontend::visitParameter_rhs(ELDOParser::Parameter_rhsContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitFilepath(ELDOParser::FilepathContext *ctx)
{
    return visitChildren(ctx);
}

Any ELDOFrontend::visitFilepath_element(ELDOParser::Filepath_elementContext *ctx)
{
    return visitChildren(ctx);
}

// ============================================================================
std::shared_ptr<structure::Object> ELDOFrontend::back() const
{
    if (_stack.empty())
        return nullptr;
    return _stack.back();
}

void ELDOFrontend::push(const std::shared_ptr<structure::Object> &node)
{
    if (node == nullptr)
        _error("Executing push and receiving a NULL node!");
    _stack.emplace_back(node);
}

std::shared_ptr<structure::Object> ELDOFrontend::pop()
{
    auto node = this->back();
    if (node == nullptr)
        _error("Executing pop and receiving a NULL node!");
    _stack.pop_back();
    return node;
}

void ELDOFrontend::add_to_parent(const std::shared_ptr<structure::Object> &node)
{
    auto parent = this->back();
    // If there is no parent, it means that this node is the root of the tree.
    if (parent == nullptr) {
        _root = node;
        return;
    }

    auto analysis = utility::to<structure::Analysis>(parent);
    if (analysis) {
        auto analysis_parameter = utility::to<structure::Parameter>(node);
        if (analysis_parameter) {
            analysis->parameters.push_back(analysis_parameter);
        } else {
            auto analysis_value = utility::to<structure::Value>(node);
            if (analysis_value) {
                analysis->parameters.push_back(
                    _factory.parameter(nullptr, analysis_value, param_assign, false));
            } else {
                _error("Wrong item added to the object..\n"
                       "(node:%s, parent:%s)",
                       node->toString().c_str(), parent->toString().c_str());
            }
        }
        return;
    }

    auto circuit = utility::to<structure::Circuit>(parent);
    if (circuit) {
        auto circuit_node = utility::to<structure::Node>(node);
        if (circuit_node) {
            circuit->nodes.push_back(circuit_node);
        } else {
            auto circuit_parameter = utility::to<structure::Parameter>(node);
            if (circuit_parameter) {
                circuit->parameters.push_back(circuit_parameter);
            } else {
                circuit->content.push_back(node);
            }
        }
        return;
    }

    auto component = utility::to<structure::Component>(parent);
    if (component) {
        auto component_node = utility::to<structure::Node>(node);
        if (component_node) {
            component->nodes.push_back(component_node);
        } else {
            auto component_parameter = utility::to<structure::Parameter>(node);
            if (component_parameter) {
                component->parameters.push_back(component_parameter);
            } else {
                auto component_value = utility::to<structure::Value>(node);
                if (component_value) {
                    component->parameters.push_back(
                        _factory.parameter(nullptr, component_value, param_assign, false));
                } else {
                    _error("Wrong item added to the object..\n"
                           "(node:%s, parent:%s)",
                           node->toString().c_str(),
                           parent->toString().c_str());
                }
            }
        }
        return;
    }

    auto control_scope = utility::to<structure::ControlScope>(parent);
    if (control_scope) {
        auto control_scope_node = utility::to<structure::Node>(node);
        if (control_scope_node) {
            control_scope->nodes.push_back(control_scope_node);
        } else {
            auto control_parameter = utility::to<structure::Parameter>(node);
            if (control_parameter) {
                control_scope->parameters.push_back(control_parameter);
            } else {
                control_scope->content.push_back(node);
            }
        }
        return;
    }

    auto control = utility::to<structure::Control>(parent);
    if (control) {
        auto control_parameter = utility::to<structure::Parameter>(node);
        if (control_parameter)
            control->parameters.push_back(control_parameter);
        else {
            _error("The parent is not meant to hold the given node..\n"
                   "(node:%s, parent:%s)",
                   node->toString().c_str(), parent->toString().c_str());
        }
        return;
    }

    auto value_list = utility::to<structure::ValueList>(parent);
    if (value_list) {
        value_list->values.push_back(utility::to<structure::Value>(node));
        return;
    }

    auto value_pair = utility::to<structure::ValuePair>(parent);
    if (value_pair) {
        if (!value_pair->getFirst())
            value_pair->setFirst(utility::to<structure::Value>(node));
        else if (!value_pair->getSecond())
            value_pair->setSecond(utility::to<structure::Value>(node));
        else
            _error("The parent has no space for the node..\n"
                   "(node:%s, parent:%s)",
                   node->toString().c_str(), parent->toString().c_str());
        return;
    }

    auto expression_unary = utility::to<structure::ExpressionUnary>(parent);
    if (expression_unary) {
        if (!expression_unary->getValue())
            expression_unary->setValue(utility::to<structure::Value>(node));
        else
            _error("The parent has no space for the node..\n"
                   "(node:%s, parent:%s)",
                   node->toString().c_str(), parent->toString().c_str());
        return;
    }

    auto expression = utility::to<structure::Expression>(parent);
    if (expression) {
        if (!expression->getFirst())
            expression->setFirst(utility::to<structure::Value>(node));
        else if (!expression->getSecond())
            expression->setSecond(utility::to<structure::Value>(node));
        else
            _error("The parent has no space for the node..\n"
                   "(node:%s, parent:%s)",
                   node->toString().c_str(), parent->toString().c_str());
        return;
    }

    auto function_call = utility::to<structure::FunctionCall>(parent);
    if (function_call) {
        auto function_call_parameter = utility::to<structure::Parameter>(node);
        if (function_call_parameter) {
            function_call->parameters.push_back(function_call_parameter);
        } else {
            auto function_call_value = utility::to<structure::Value>(node);
            if (function_call_value) {
                function_call->parameters.push_back(
                    _factory.parameter(nullptr, function_call_value, param_assign, false));
            } else {
                _error("Wrong item added to the object..\n"
                       "(node:%s, parent:%s)",
                       node->toString().c_str(), parent->toString().c_str());
            }
        }
        return;
    }

    auto include = utility::to<structure::Include>(parent);
    if (include) {
        auto include_parameter = utility::to<structure::Parameter>(node);
        if (include_parameter)
            include->parameters.push_back(include_parameter);
        else
            _error("The parent is not meant to hold the given node..\n"
                   "(node:%s, parent:%s)",
                   node->toString().c_str(), parent->toString().c_str());
        return;
    }

    auto library_def = utility::to<structure::LibraryDef>(parent);
    if (library_def) {
        library_def->content.push_back(node);
        return;
    }

    auto model = utility::to<structure::Model>(parent);
    if (model) {
        auto model_parameter = utility::to<structure::Parameter>(node);
        if (model_parameter) {
            model->parameters.push_back(model_parameter);
        } else {
            _error("Wrong item added to the object..\n"
                   "(node:%s, parent:%s)",
                   node->toString().c_str(), parent->toString().c_str());
        }
        return;
    }

    auto parameter = utility::to<structure::Parameter>(parent);
    if (parameter) {
        if (!parameter->getLeft())
            parameter->setLeft(utility::to<structure::Value>(node));
        else if (!parameter->getRight())
            parameter->setRight(utility::to<structure::Value>(node));
        else
            _error("The parent has no space for the node..\n"
                   "(node:%s, parent:%s)",
                   node->toString().c_str(), parent->toString().c_str());
        return;
    }

    auto subckt = utility::to<structure::Subckt>(parent);
    if (subckt) {
        auto subckt_node = utility::to<structure::Node>(node);
        if (subckt_node) {
            subckt->nodes.push_back(subckt_node);
        } else {
            auto subckt_parameter = utility::to<structure::Parameter>(node);
            if (subckt_parameter) {
                subckt->parameters.push_back(subckt_parameter);
            } else {
                subckt->content.push_back(node);
            }
        }
        return;
    }
}

Any ELDOFrontend::advance_visit(antlr4::ParserRuleContext *ctx, const std::shared_ptr<structure::Object> &node)
{
    this->add_to_parent(node);
    this->push(node);
    auto result = visitChildren(ctx);
    this->pop();
    return result;
}

// ============================================================================
std::string to_string(ELDOParser::Filepath_elementContext *ctx)
{
    if (ctx == nullptr)
        return "";
    if (ctx->ID())
        return to_text(ctx->ID()) + to_string(ctx->filepath_element());
    if (ctx->STRING())
        return to_text(ctx->STRING()) + to_string(ctx->filepath_element());
    if (!ctx->APEX().empty())
        return to_string(ctx->filepath_element());
    if (ctx->SLASH())
        return to_text(ctx->SLASH()) + to_string(ctx->filepath_element());
    if (ctx->DOT())
        return to_text(ctx->DOT()) + to_string(ctx->filepath_element());
    if (ctx->MINUS())
        return to_text(ctx->MINUS()) + to_string(ctx->filepath_element());
    if (ctx->DOLLAR())
        return to_text(ctx->DOLLAR()) + to_string(ctx->filepath_element());
    return to_string(ctx->filepath_element());
}

std::string to_string(ELDOParser::FilepathContext *ctx)
{
    if (ctx == nullptr)
        return "";
    return to_string(ctx->filepath_element());
}

std::string to_string(ELDOParser::Expression_atomContext *ctx)
{
    if (ctx->ID())
        return to_text(ctx->ID());
    if (ctx->PERCENTAGE())
        return to_text(ctx->PERCENTAGE());
    if (ctx->STRING())
        return to_text(ctx->STRING());
    _error("Cannot type expression variable!");
    return "";
}

std::string to_string(const std::vector<antlr4::tree::TerminalNode *> &ctx)
{
    std::string s;
    for (size_t i = 0; i < ctx.size(); ++i) {
        s += ctx[i]->toString();
        if (i < (ctx.size() - 1))
            s += ' ';
    }
    return s;
}

DelimiterType to_delimiter(ELDOParser::Expression_listContext *ctx)
{
    if (ctx->OPEN_ROUND())
        return dlm_round;
    if (ctx->OPEN_SQUARE())
        return dlm_square;
    if (ctx->OPEN_CURLY())
        return dlm_curly;
    _error("Cannot type delimiter!");
    return dlm_none;
}

DelimiterType to_delimiter(ELDOParser::Expression_function_callContext *ctx)
{
    if (ctx->OPEN_ROUND())
        return dlm_round;
    if (ctx->OPEN_SQUARE())
        return dlm_square;
    if (ctx->OPEN_CURLY())
        return dlm_curly;
    _error("Cannot type delimiter!");
    return dlm_none;
}

Operator to_operator(ELDOParser::Expression_unaryContext *ctx)
{
    if (ctx->PLUS())
        return op_plus;
    if (ctx->MINUS())
        return op_minus;
    _error("Cannot type operator of unary operation!");
    return op_none;
}

Operator to_operator(ELDOParser::Expression_operatorContext *ctx)
{
    // : EQUAL
    // | PLUS | MINUS | STAR | SLASH
    // | LOGIC_AND | LOGIC_BITWISE_AND
    // | LOGIC_OR  | LOGIC_BITWISE_OR
    // | LOGIC_EQUAL | LOGIC_NOT_EQUAL
    // | LOGIC_XOR
    // | LESS_THAN    | LESS_THEN_EQUAL
    // | GREATER_THAN | GREATER_THEN_EQUAL
    // | EXCLAMATION_MARK
    // | BITWISE_SHIFT_LEFT | BITWISE_SHIFT_RIGHT
    // | POWER_OPERATOR | CARET
    // | PERCENT
    if (ctx->EQUAL())
        return op_assign;
    if (ctx->PLUS())
        return op_plus;
    if (ctx->MINUS())
        return op_minus;
    if (ctx->STAR())
        return op_mult;
    if (ctx->SLASH())
        return op_div;
    if (ctx->LOGIC_AND())
        return op_and;
    if (ctx->LOGIC_BITWISE_AND())
        return op_band;
    if (ctx->LOGIC_OR())
        return op_or;
    if (ctx->LOGIC_BITWISE_OR())
        return op_bor;
    if (ctx->LOGIC_EQUAL())
        return op_eq;
    if (ctx->LOGIC_NOT_EQUAL())
        return op_neq;
    if (ctx->LOGIC_XOR())
        return op_xor;
    if (ctx->LESS_THAN())
        return op_lt;
    if (ctx->LESS_THAN_EQUAL())
        return op_le;
    if (ctx->GREATER_THAN())
        return op_gt;
    if (ctx->GREATER_THAN_EQUAL())
        return op_ge;
    if (ctx->EXCLAMATION_MARK())
        return op_not;
    if (ctx->BITWISE_SHIFT_LEFT())
        return op_bsl;
    if (ctx->BITWISE_SHIFT_RIGHT())
        return op_bsr;
    if (ctx->POWER_OPERATOR() || ctx->CARET())
        return op_pow;
    if (ctx->PERCENT())
        return op_mod;
    _error("Cannot type operator of binary operation!");
    return op_none;
}

std::string to_string(ELDOParser::NodeContext *ctx)
{
    std::string name;
    // Advance through `it`, not `ctx`: re-reading the head's child would hand back
    // the same context forever and spin on any hierarchical name such as `x1.n5`.
    for (ELDOParser::NodeContext *it = ctx; it; it = it->node()) {
        if (it->NUMBER())
            name += it->NUMBER()->toString() + ".";
        else if (it->ID())
            name += it->ID()->toString() + ".";
        else
            // Reached on malformed input, where the parser recovered from a syntax
            // error and left the node without a name. Say which text is at fault:
            // "cannot type node context element" on its own sends the reader
            // hunting through the whole netlist.
            _error("Cannot type node context element at line %d: '%s'.",
                   it->getStart() ? static_cast<int>(it->getStart()->getLine()) : 0,
                   it->getText().c_str());
    }
    return name.substr(0, name.size() - 1);
}

std::shared_ptr<edacurry::structure::Object> parse_eldo(const std::string &path)
{
    return parse_eldo_string(utility::read_file_without_cr(path));
}

std::shared_ptr<edacurry::structure::Object> parse_eldo_string(const std::string &content)
{
    antlr4::ANTLRInputStream input(content);
    edacurry::ELDOLexer lexer(&input);
    antlr4::CommonTokenStream tokens(&lexer);
    tokens.fill();
    // Create the parser.
    edacurry::ELDOParser parser(&tokens);
    // Create the frontend.
    edacurry::frontend::ELDOFrontend frontend(tokens);
    // Parse the circuit.
    parser.netlist()->accept(&frontend);
    frontend.normalizeExpressions();
    // Record the dialect, so that the backends know how the names were written.
    auto root = frontend.getRoot();
    if (auto circuit = utility::to<structure::Circuit>(root))
        circuit->setNetlistType(net_eldo);
    // Return the object.
    return root;
}

} // namespace edacurry::frontend
