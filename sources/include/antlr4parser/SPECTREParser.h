
// Generated from g4files/SPECTREParser.g4 by ANTLR 4.7.1

#pragma once


#include "antlr4-runtime.h"


namespace edacurry {


class  SPECTREParser : public antlr4::Parser {
public:
  enum {
    BLOCK_COMMENT = 1, LINE_COMMENT = 2, STAR_COMMENT = 3, GLOBAL = 4, INCLUDE = 5, 
    CPP_INCLUDE = 6, AHDL_INCLUDE = 7, LIBRARY = 8, LIBRARY_END = 9, SECTION = 10, 
    SECTION_END = 11, SUBCKT = 12, INLINE_SUBCKT = 13, SUBCKT_END = 14, 
    SIMULATOR = 15, MODEL = 16, EXPORT = 17, SAVE = 18, ALTER = 19, ALTERGROUP = 20, 
    OPTIONS = 21, SET = 22, SHELL = 23, INFO = 24, NODESET = 25, IC = 26, 
    ASSERT = 27, CHECK = 28, LANGUAGE = 29, PORTS = 30, WAVE = 31, PWL = 32, 
    SIN = 33, SFFM = 34, PULSE = 35, COEFFS = 36, INSENSITIVE = 37, IF = 38, 
    ELSE = 39, PARAMETERS = 40, ANALOGMODEL = 41, CHECKPOINT = 42, SPECTRE = 43, 
    SPICE = 44, STATISTICS = 45, PROCESS = 46, CORRELATE = 47, TRUNCATE = 48, 
    MISMATCH = 49, VARY = 50, RELIABILITY = 51, AC = 52, ACMATCH = 53, DC = 54, 
    DCMATCH = 55, ENVLP = 56, SP = 57, STB = 58, SWEEP = 59, TDR = 60, TRAN = 61, 
    XF = 62, PAC = 63, PDISTO = 64, PNOISE = 65, PSP = 66, PSS = 67, PXF = 68, 
    PZ = 69, QPAC = 70, QPNOISE = 71, QPSP = 72, QPSS = 73, QPXF = 74, SENS = 75, 
    MONTECARLO = 76, NOISE = 77, CHECKLIMIT = 78, A2D = 79, B3SOIPD = 80, 
    BJT = 81, BJT301 = 82, BJT500 = 83, BJT503 = 84, BJT504 = 85, BJT504T = 86, 
    BSIM1 = 87, BSIM2 = 88, BSIM3 = 89, BSIM3V3 = 90, BSIM4 = 91, BSIMSOI = 92, 
    BTASOI = 93, CAPACITOR = 94, CCCS = 95, CCVS = 96, CKTROM = 97, CORE = 98, 
    D2A = 99, DELAY = 100, DIO500 = 101, DIODE = 102, EKV = 103, FOURIER = 104, 
    GAAS = 105, HBT = 106, HISIM = 107, HVMOS = 108, INDUCTOR = 109, INTCAP = 110, 
    IPROBE = 111, ISOURCE = 112, JFET = 113, JUNCAP = 114, MISNAN = 115, 
    MOS11011 = 116, MOS11010 = 117, MOS3002 = 118, MOS3100 = 119, MOS1000 = 120, 
    MOS1100 = 121, MUTUAL_INDUCTOR = 122, MSLINE = 123, MTLINE = 124, MOS705 = 125, 
    MOS902 = 126, MOS903 = 127, MOS30 = 128, MOS40 = 129, MOS15 = 130, MOS0 = 131, 
    MOS1 = 132, MOS2 = 133, MOS3 = 134, NODCAP = 135, NODE = 136, NPORT = 137, 
    PARAMTEST = 138, PCCCS = 139, PCCVS = 140, PHY_RES = 141, PORT = 142, 
    PSITFT = 143, PVCCS = 144, PVCVS = 145, QUANTITY = 146, RDIFF = 147, 
    RELAY = 148, RESISTOR = 149, SCCCS = 150, SCCVS = 151, SVCCS = 152, 
    SVCVS = 153, SWITCH = 154, TLINE = 155, TOM2 = 156, TOM3 = 157, TRANSFORMER = 158, 
    VBIC = 159, VCCS = 160, VCVS = 161, VSOURCE = 162, WINDING = 163, ZCCCS = 164, 
    ZCCVS = 165, ZVCCS = 166, ZVCVS = 167, BSOURCE = 168, EQUAL = 169, EXCLAMATION_MARK = 170, 
    LESS_THAN = 171, GREATER_THAN = 172, LESS_THAN_EQUAL = 173, GREATER_THAN_EQUAL = 174, 
    LOGIC_EQUAL = 175, LOGIC_NOT_EQUAL = 176, LOGIC_AND = 177, LOGIC_OR = 178, 
    LOGIC_BITWISE_AND = 179, LOGIC_BITWISE_OR = 180, LOGIC_XOR = 181, BITWISE_SHIFT_LEFT = 182, 
    BITWISE_SHIFT_RIGHT = 183, POWER_OPERATOR = 184, AND = 185, OR = 186, 
    COLON = 187, SEMICOLON = 188, PLUS = 189, MINUS = 190, STAR = 191, OPEN_ROUND = 192, 
    CLOSE_ROUND = 193, OPEN_SQUARE = 194, CLOSE_SQUARE = 195, OPEN_CURLY = 196, 
    CLOSE_CURLY = 197, QUESTION_MARK = 198, COMMA = 199, DOLLAR = 200, AMPERSAND = 201, 
    DOT = 202, UNDERSCORE = 203, AT_SIGN = 204, POUND_SIGN = 205, BACKSLASH = 206, 
    SLASH = 207, APEX = 208, QUOTES = 209, PIPE = 210, PERCENT = 211, CARET = 212, 
    TILDE = 213, ARROW = 214, NUMBER = 215, ID = 216, STRING = 217, PERCENTAGE = 218, 
    COMPLEX = 219, WS = 220, NL = 221, CNL = 222
  };

  enum {
    RuleNetlist = 0, RuleNetlist_title = 1, RuleNetlist_entity = 2, RuleInclude = 3, 
    RuleStandard_include = 4, RuleCpp_include = 5, RuleAhdl_include = 6, 
    RuleLang = 7, RuleLang_statement = 8, RuleLibrary = 9, RuleLibrary_header = 10, 
    RuleLibrary_content = 11, RuleLibrary_footer = 12, RuleSection = 13, 
    RuleSection_header = 14, RuleSection_content = 15, RuleSection_footer = 16, 
    RuleAnalogmodel = 17, RuleSubckt = 18, RuleSubckt_header = 19, RuleSubckt_content = 20, 
    RuleSubckt_footer = 21, RuleIf_statement = 22, RuleIf_alternative = 23, 
    RuleIf_body = 24, RuleAnalysis = 25, RuleAc = 26, RuleAcmatch = 27, 
    RuleDc = 28, RuleDcmatch = 29, RuleEnvlp = 30, RuleSp = 31, RuleStb = 32, 
    RuleSweep = 33, RuleSweep_header = 34, RuleSweep_content = 35, RuleSweep_footer = 36, 
    RuleTdr = 37, RuleTran = 38, RuleXf = 39, RulePac = 40, RulePdisto = 41, 
    RulePnoise = 42, RulePsp = 43, RulePss = 44, RulePxf = 45, RulePz = 46, 
    RuleQpac = 47, RuleQpnoise = 48, RuleQpsp = 49, RuleQpss = 50, RuleQpxf = 51, 
    RuleSens = 52, RuleSens_output_variables_list = 53, RuleSens_design_parameters_list = 54, 
    RuleSens_analyses_list = 55, RuleMontecarlo = 56, RuleMontecarlo_header = 57, 
    RuleMontecarlo_content = 58, RuleMontecarlo_export = 59, RuleMontecarlo_footer = 60, 
    RuleNoise = 61, RuleChecklimit = 62, RuleGlobal = 63, RuleModel = 64, 
    RuleModel_name = 65, RuleModel_master = 66, RuleControl = 67, RuleAlter = 68, 
    RuleAltergroup = 69, RuleAltergroup_header = 70, RuleAltergroup_content = 71, 
    RuleAltergroup_footer = 72, RuleAssert_statement = 73, RuleCheck_statement = 74, 
    RuleSave = 75, RuleOption = 76, RuleSet = 77, RuleShell = 78, RuleInfo = 79, 
    RuleNodeset = 80, RuleIc = 81, RuleStatistics = 82, RuleStatistics_header = 83, 
    RuleStatistics_content = 84, RuleStatistics_footer = 85, RuleProcess = 86, 
    RuleMismatch = 87, RuleCorrelate = 88, RuleTruncate = 89, RuleVary = 90, 
    RuleReliability = 91, RuleReliability_header = 92, RuleReliability_content = 93, 
    RuleReliability_footer = 94, RuleReliability_control = 95, RuleGlobal_declarations = 96, 
    RuleComponent = 97, RuleComponent_id = 98, RuleComponent_connection = 99, 
    RuleComponent_term = 100, RuleComponent_master = 101, RuleComponent_attribute = 102, 
    RuleComponent_value_list = 103, RuleNode_list = 104, RuleNode_list_item = 105, 
    RuleNode_mapping = 106, RuleNode_pair = 107, RuleNode_branch = 108, 
    RuleNode = 109, RuleExpression = 110, RuleExpression_function_call = 111, 
    RuleExpression_atom = 112, RuleParameter_list = 113, RuleParameter_list_item = 114, 
    RuleArray_expression = 115, RuleArray_item = 116, RuleParameter_assign = 117, 
    RuleParameter_id = 118, RuleParameter_access = 119, RuleValue_access = 120, 
    RuleValue_access_assign = 121, RuleTime_pair = 122, RuleTime_point = 123, 
    RuleFilepath = 124, RuleFilepath_element = 125, RuleKeyword = 126, RuleAnalysis_type = 127, 
    RuleComponent_type = 128
  };

  SPECTREParser(antlr4::TokenStream *input);
  ~SPECTREParser();

  virtual std::string getGrammarFileName() const override;
  virtual const antlr4::atn::ATN& getATN() const override { return _atn; };
  virtual const std::vector<std::string>& getTokenNames() const override { return _tokenNames; }; // deprecated: use vocabulary instead.
  virtual const std::vector<std::string>& getRuleNames() const override;
  virtual antlr4::dfa::Vocabulary& getVocabulary() const override;


  class NetlistContext;
  class Netlist_titleContext;
  class Netlist_entityContext;
  class IncludeContext;
  class Standard_includeContext;
  class Cpp_includeContext;
  class Ahdl_includeContext;
  class LangContext;
  class Lang_statementContext;
  class LibraryContext;
  class Library_headerContext;
  class Library_contentContext;
  class Library_footerContext;
  class SectionContext;
  class Section_headerContext;
  class Section_contentContext;
  class Section_footerContext;
  class AnalogmodelContext;
  class SubcktContext;
  class Subckt_headerContext;
  class Subckt_contentContext;
  class Subckt_footerContext;
  class If_statementContext;
  class If_alternativeContext;
  class If_bodyContext;
  class AnalysisContext;
  class AcContext;
  class AcmatchContext;
  class DcContext;
  class DcmatchContext;
  class EnvlpContext;
  class SpContext;
  class StbContext;
  class SweepContext;
  class Sweep_headerContext;
  class Sweep_contentContext;
  class Sweep_footerContext;
  class TdrContext;
  class TranContext;
  class XfContext;
  class PacContext;
  class PdistoContext;
  class PnoiseContext;
  class PspContext;
  class PssContext;
  class PxfContext;
  class PzContext;
  class QpacContext;
  class QpnoiseContext;
  class QpspContext;
  class QpssContext;
  class QpxfContext;
  class SensContext;
  class Sens_output_variables_listContext;
  class Sens_design_parameters_listContext;
  class Sens_analyses_listContext;
  class MontecarloContext;
  class Montecarlo_headerContext;
  class Montecarlo_contentContext;
  class Montecarlo_exportContext;
  class Montecarlo_footerContext;
  class NoiseContext;
  class ChecklimitContext;
  class GlobalContext;
  class ModelContext;
  class Model_nameContext;
  class Model_masterContext;
  class ControlContext;
  class AlterContext;
  class AltergroupContext;
  class Altergroup_headerContext;
  class Altergroup_contentContext;
  class Altergroup_footerContext;
  class Assert_statementContext;
  class Check_statementContext;
  class SaveContext;
  class OptionContext;
  class SetContext;
  class ShellContext;
  class InfoContext;
  class NodesetContext;
  class IcContext;
  class StatisticsContext;
  class Statistics_headerContext;
  class Statistics_contentContext;
  class Statistics_footerContext;
  class ProcessContext;
  class MismatchContext;
  class CorrelateContext;
  class TruncateContext;
  class VaryContext;
  class ReliabilityContext;
  class Reliability_headerContext;
  class Reliability_contentContext;
  class Reliability_footerContext;
  class Reliability_controlContext;
  class Global_declarationsContext;
  class ComponentContext;
  class Component_idContext;
  class Component_connectionContext;
  class Component_termContext;
  class Component_masterContext;
  class Component_attributeContext;
  class Component_value_listContext;
  class Node_listContext;
  class Node_list_itemContext;
  class Node_mappingContext;
  class Node_pairContext;
  class Node_branchContext;
  class NodeContext;
  class ExpressionContext;
  class Expression_function_callContext;
  class Expression_atomContext;
  class Parameter_listContext;
  class Parameter_list_itemContext;
  class Array_expressionContext;
  class Array_itemContext;
  class Parameter_assignContext;
  class Parameter_idContext;
  class Parameter_accessContext;
  class Value_accessContext;
  class Value_access_assignContext;
  class Time_pairContext;
  class Time_pointContext;
  class FilepathContext;
  class Filepath_elementContext;
  class KeywordContext;
  class Analysis_typeContext;
  class Component_typeContext; 

  class  NetlistContext : public antlr4::ParserRuleContext {
  public:
    NetlistContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);
    std::vector<Netlist_entityContext *> netlist_entity();
    Netlist_entityContext* netlist_entity(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  NetlistContext* netlist();

  class  Netlist_titleContext : public antlr4::ParserRuleContext {
  public:
    Netlist_titleContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> ID();
    antlr4::tree::TerminalNode* ID(size_t i);
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Netlist_titleContext* netlist_title();

  class  Netlist_entityContext : public antlr4::ParserRuleContext {
  public:
    Netlist_entityContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    IncludeContext *include();
    LibraryContext *library();
    SubcktContext *subckt();
    AnalysisContext *analysis();
    GlobalContext *global();
    ModelContext *model();
    Global_declarationsContext *global_declarations();
    ControlContext *control();
    Lang_statementContext *lang_statement();
    ComponentContext *component();
    SectionContext *section();
    AnalogmodelContext *analogmodel();
    StatisticsContext *statistics();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Netlist_entityContext* netlist_entity();

  class  IncludeContext : public antlr4::ParserRuleContext {
  public:
    IncludeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Standard_includeContext *standard_include();
    Cpp_includeContext *cpp_include();
    Ahdl_includeContext *ahdl_include();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  IncludeContext* include();

  class  Standard_includeContext : public antlr4::ParserRuleContext {
  public:
    Standard_includeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *INCLUDE();
    FilepathContext *filepath();
    antlr4::tree::TerminalNode *EOF();
    Parameter_assignContext *parameter_assign();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Standard_includeContext* standard_include();

  class  Cpp_includeContext : public antlr4::ParserRuleContext {
  public:
    Cpp_includeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CPP_INCLUDE();
    FilepathContext *filepath();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Cpp_includeContext* cpp_include();

  class  Ahdl_includeContext : public antlr4::ParserRuleContext {
  public:
    Ahdl_includeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *AHDL_INCLUDE();
    FilepathContext *filepath();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *MINUS();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Ahdl_includeContext* ahdl_include();

  class  LangContext : public antlr4::ParserRuleContext {
  public:
    LangContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SIMULATOR();
    antlr4::tree::TerminalNode *LANGUAGE();
    std::vector<antlr4::tree::TerminalNode *> EQUAL();
    antlr4::tree::TerminalNode* EQUAL(size_t i);
    antlr4::tree::TerminalNode *SPICE();
    antlr4::tree::TerminalNode *SPECTRE();
    antlr4::tree::TerminalNode *INSENSITIVE();
    antlr4::tree::TerminalNode *ID();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  LangContext* lang();

  class  Lang_statementContext : public antlr4::ParserRuleContext {
  public:
    Lang_statementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    LangContext *lang();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Lang_statementContext* lang_statement();

  class  LibraryContext : public antlr4::ParserRuleContext {
  public:
    LibraryContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Library_headerContext *library_header();
    Library_footerContext *library_footer();
    std::vector<Library_contentContext *> library_content();
    Library_contentContext* library_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  LibraryContext* library();

  class  Library_headerContext : public antlr4::ParserRuleContext {
  public:
    Library_headerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *LIBRARY();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Library_headerContext* library_header();

  class  Library_contentContext : public antlr4::ParserRuleContext {
  public:
    Library_contentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Netlist_entityContext *netlist_entity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Library_contentContext* library_content();

  class  Library_footerContext : public antlr4::ParserRuleContext {
  public:
    Library_footerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *LIBRARY_END();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Library_footerContext* library_footer();

  class  SectionContext : public antlr4::ParserRuleContext {
  public:
    SectionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Section_headerContext *section_header();
    Section_footerContext *section_footer();
    std::vector<Section_contentContext *> section_content();
    Section_contentContext* section_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SectionContext* section();

  class  Section_headerContext : public antlr4::ParserRuleContext {
  public:
    Section_headerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SECTION();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Section_headerContext* section_header();

  class  Section_contentContext : public antlr4::ParserRuleContext {
  public:
    Section_contentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Netlist_entityContext *netlist_entity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Section_contentContext* section_content();

  class  Section_footerContext : public antlr4::ParserRuleContext {
  public:
    Section_footerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SECTION_END();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Section_footerContext* section_footer();

  class  AnalogmodelContext : public antlr4::ParserRuleContext {
  public:
    AnalogmodelContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    Node_listContext *node_list();
    antlr4::tree::TerminalNode *ANALOGMODEL();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AnalogmodelContext* analogmodel();

  class  SubcktContext : public antlr4::ParserRuleContext {
  public:
    SubcktContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Subckt_headerContext *subckt_header();
    Subckt_footerContext *subckt_footer();
    std::vector<Subckt_contentContext *> subckt_content();
    Subckt_contentContext* subckt_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SubcktContext* subckt();

  class  Subckt_headerContext : public antlr4::ParserRuleContext {
  public:
    Subckt_headerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *INLINE_SUBCKT();
    antlr4::tree::TerminalNode *SUBCKT();
    Node_listContext *node_list();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subckt_headerContext* subckt_header();

  class  Subckt_contentContext : public antlr4::ParserRuleContext {
  public:
    Subckt_contentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Netlist_entityContext *netlist_entity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subckt_contentContext* subckt_content();

  class  Subckt_footerContext : public antlr4::ParserRuleContext {
  public:
    Subckt_footerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SUBCKT_END();
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Subckt_footerContext* subckt_footer();

  class  If_statementContext : public antlr4::ParserRuleContext {
  public:
    If_statementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *IF();
    ExpressionContext *expression();
    If_bodyContext *if_body();
    If_alternativeContext *if_alternative();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  If_statementContext* if_statement();

  class  If_alternativeContext : public antlr4::ParserRuleContext {
  public:
    If_alternativeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ELSE();
    If_bodyContext *if_body();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  If_alternativeContext* if_alternative();

  class  If_bodyContext : public antlr4::ParserRuleContext {
  public:
    If_bodyContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *EOF();
    antlr4::tree::TerminalNode *OPEN_CURLY();
    std::vector<ComponentContext *> component();
    ComponentContext* component(size_t i);
    std::vector<AnalysisContext *> analysis();
    AnalysisContext* analysis(size_t i);
    std::vector<ControlContext *> control();
    ControlContext* control(size_t i);
    std::vector<If_statementContext *> if_statement();
    If_statementContext* if_statement(size_t i);
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);
    antlr4::tree::TerminalNode *CLOSE_CURLY();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  If_bodyContext* if_body();

  class  AnalysisContext : public antlr4::ParserRuleContext {
  public:
    AnalysisContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    AcContext *ac();
    AcmatchContext *acmatch();
    DcContext *dc();
    DcmatchContext *dcmatch();
    EnvlpContext *envlp();
    SpContext *sp();
    StbContext *stb();
    SweepContext *sweep();
    TdrContext *tdr();
    TranContext *tran();
    XfContext *xf();
    PacContext *pac();
    PdistoContext *pdisto();
    PnoiseContext *pnoise();
    PspContext *psp();
    PssContext *pss();
    PxfContext *pxf();
    PzContext *pz();
    QpacContext *qpac();
    QpnoiseContext *qpnoise();
    QpspContext *qpsp();
    QpssContext *qpss();
    QpxfContext *qpxf();
    SensContext *sens();
    MontecarloContext *montecarlo();
    NoiseContext *noise();
    ChecklimitContext *checklimit();
    ReliabilityContext *reliability();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AnalysisContext* analysis();

  class  AcContext : public antlr4::ParserRuleContext {
  public:
    AcContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> AC();
    antlr4::tree::TerminalNode* AC(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AcContext* ac();

  class  AcmatchContext : public antlr4::ParserRuleContext {
  public:
    AcmatchContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> ACMATCH();
    antlr4::tree::TerminalNode* ACMATCH(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AcmatchContext* acmatch();

  class  DcContext : public antlr4::ParserRuleContext {
  public:
    DcContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> DC();
    antlr4::tree::TerminalNode* DC(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DcContext* dc();

  class  DcmatchContext : public antlr4::ParserRuleContext {
  public:
    DcmatchContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> DCMATCH();
    antlr4::tree::TerminalNode* DCMATCH(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  DcmatchContext* dcmatch();

  class  EnvlpContext : public antlr4::ParserRuleContext {
  public:
    EnvlpContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> ENVLP();
    antlr4::tree::TerminalNode* ENVLP(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  EnvlpContext* envlp();

  class  SpContext : public antlr4::ParserRuleContext {
  public:
    SpContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> SP();
    antlr4::tree::TerminalNode* SP(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SpContext* sp();

  class  StbContext : public antlr4::ParserRuleContext {
  public:
    StbContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> STB();
    antlr4::tree::TerminalNode* STB(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  StbContext* stb();

  class  SweepContext : public antlr4::ParserRuleContext {
  public:
    SweepContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Sweep_headerContext *sweep_header();
    Sweep_footerContext *sweep_footer();
    std::vector<Sweep_contentContext *> sweep_content();
    Sweep_contentContext* sweep_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SweepContext* sweep();

  class  Sweep_headerContext : public antlr4::ParserRuleContext {
  public:
    Sweep_headerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> SWEEP();
    antlr4::tree::TerminalNode* SWEEP(size_t i);
    antlr4::tree::TerminalNode *OPEN_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);
    std::vector<Parameter_listContext *> parameter_list();
    Parameter_listContext* parameter_list(size_t i);
    antlr4::tree::TerminalNode *ID();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sweep_headerContext* sweep_header();

  class  Sweep_contentContext : public antlr4::ParserRuleContext {
  public:
    Sweep_contentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Netlist_entityContext *netlist_entity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sweep_contentContext* sweep_content();

  class  Sweep_footerContext : public antlr4::ParserRuleContext {
  public:
    Sweep_footerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CLOSE_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sweep_footerContext* sweep_footer();

  class  TdrContext : public antlr4::ParserRuleContext {
  public:
    TdrContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> TDR();
    antlr4::tree::TerminalNode* TDR(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TdrContext* tdr();

  class  TranContext : public antlr4::ParserRuleContext {
  public:
    TranContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> TRAN();
    antlr4::tree::TerminalNode* TRAN(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TranContext* tran();

  class  XfContext : public antlr4::ParserRuleContext {
  public:
    XfContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> XF();
    antlr4::tree::TerminalNode* XF(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  XfContext* xf();

  class  PacContext : public antlr4::ParserRuleContext {
  public:
    PacContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> PAC();
    antlr4::tree::TerminalNode* PAC(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PacContext* pac();

  class  PdistoContext : public antlr4::ParserRuleContext {
  public:
    PdistoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> PDISTO();
    antlr4::tree::TerminalNode* PDISTO(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PdistoContext* pdisto();

  class  PnoiseContext : public antlr4::ParserRuleContext {
  public:
    PnoiseContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> PNOISE();
    antlr4::tree::TerminalNode* PNOISE(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PnoiseContext* pnoise();

  class  PspContext : public antlr4::ParserRuleContext {
  public:
    PspContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> PSP();
    antlr4::tree::TerminalNode* PSP(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PspContext* psp();

  class  PssContext : public antlr4::ParserRuleContext {
  public:
    PssContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> PSS();
    antlr4::tree::TerminalNode* PSS(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PssContext* pss();

  class  PxfContext : public antlr4::ParserRuleContext {
  public:
    PxfContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> PXF();
    antlr4::tree::TerminalNode* PXF(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PxfContext* pxf();

  class  PzContext : public antlr4::ParserRuleContext {
  public:
    PzContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> PZ();
    antlr4::tree::TerminalNode* PZ(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  PzContext* pz();

  class  QpacContext : public antlr4::ParserRuleContext {
  public:
    QpacContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> QPAC();
    antlr4::tree::TerminalNode* QPAC(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  QpacContext* qpac();

  class  QpnoiseContext : public antlr4::ParserRuleContext {
  public:
    QpnoiseContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> QPNOISE();
    antlr4::tree::TerminalNode* QPNOISE(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  QpnoiseContext* qpnoise();

  class  QpspContext : public antlr4::ParserRuleContext {
  public:
    QpspContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> QPSP();
    antlr4::tree::TerminalNode* QPSP(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  QpspContext* qpsp();

  class  QpssContext : public antlr4::ParserRuleContext {
  public:
    QpssContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> QPSS();
    antlr4::tree::TerminalNode* QPSS(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  QpssContext* qpss();

  class  QpxfContext : public antlr4::ParserRuleContext {
  public:
    QpxfContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> QPXF();
    antlr4::tree::TerminalNode* QPXF(size_t i);
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *ID();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  QpxfContext* qpxf();

  class  SensContext : public antlr4::ParserRuleContext {
  public:
    SensContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SENS();
    antlr4::tree::TerminalNode *EOF();
    Sens_output_variables_listContext *sens_output_variables_list();
    std::vector<antlr4::tree::TerminalNode *> ID();
    antlr4::tree::TerminalNode* ID(size_t i);
    std::vector<Sens_design_parameters_listContext *> sens_design_parameters_list();
    Sens_design_parameters_listContext* sens_design_parameters_list(size_t i);
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SensContext* sens();

  class  Sens_output_variables_listContext : public antlr4::ParserRuleContext {
  public:
    Sens_output_variables_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    std::vector<Node_listContext *> node_list();
    Node_listContext* node_list(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sens_output_variables_listContext* sens_output_variables_list();

  class  Sens_design_parameters_listContext : public antlr4::ParserRuleContext {
  public:
    Sens_design_parameters_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    std::vector<Node_listContext *> node_list();
    Node_listContext* node_list(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sens_design_parameters_listContext* sens_design_parameters_list();

  class  Sens_analyses_listContext : public antlr4::ParserRuleContext {
  public:
    Sens_analyses_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    std::vector<Node_listContext *> node_list();
    Node_listContext* node_list(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Sens_analyses_listContext* sens_analyses_list();

  class  MontecarloContext : public antlr4::ParserRuleContext {
  public:
    MontecarloContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Montecarlo_headerContext *montecarlo_header();
    Montecarlo_exportContext *montecarlo_export();
    Montecarlo_footerContext *montecarlo_footer();
    std::vector<Montecarlo_contentContext *> montecarlo_content();
    Montecarlo_contentContext* montecarlo_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  MontecarloContext* montecarlo();

  class  Montecarlo_headerContext : public antlr4::ParserRuleContext {
  public:
    Montecarlo_headerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> MONTECARLO();
    antlr4::tree::TerminalNode* MONTECARLO(size_t i);
    antlr4::tree::TerminalNode *OPEN_CURLY();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);
    std::vector<Parameter_listContext *> parameter_list();
    Parameter_listContext* parameter_list(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Montecarlo_headerContext* montecarlo_header();

  class  Montecarlo_contentContext : public antlr4::ParserRuleContext {
  public:
    Montecarlo_contentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Netlist_entityContext *netlist_entity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Montecarlo_contentContext* montecarlo_content();

  class  Montecarlo_exportContext : public antlr4::ParserRuleContext {
  public:
    Montecarlo_exportContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *EXPORT();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Montecarlo_exportContext* montecarlo_export();

  class  Montecarlo_footerContext : public antlr4::ParserRuleContext {
  public:
    Montecarlo_footerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CLOSE_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Montecarlo_footerContext* montecarlo_footer();

  class  NoiseContext : public antlr4::ParserRuleContext {
  public:
    NoiseContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> NOISE();
    antlr4::tree::TerminalNode* NOISE(size_t i);
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *EOF();
    Node_listContext *node_list();
    Parameter_listContext *parameter_list();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  NoiseContext* noise();

  class  ChecklimitContext : public antlr4::ParserRuleContext {
  public:
    ChecklimitContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> CHECKLIMIT();
    antlr4::tree::TerminalNode* CHECKLIMIT(size_t i);
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *EOF();
    Parameter_listContext *parameter_list();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ChecklimitContext* checklimit();

  class  GlobalContext : public antlr4::ParserRuleContext {
  public:
    GlobalContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *GLOBAL();
    Node_listContext *node_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  GlobalContext* global();

  class  ModelContext : public antlr4::ParserRuleContext {
  public:
    ModelContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *MODEL();
    Model_nameContext *model_name();
    Model_masterContext *model_master();
    antlr4::tree::TerminalNode *EOF();
    std::vector<Parameter_assignContext *> parameter_assign();
    Parameter_assignContext* parameter_assign(size_t i);
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ModelContext* model();

  class  Model_nameContext : public antlr4::ParserRuleContext {
  public:
    Model_nameContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Model_nameContext* model_name();

  class  Model_masterContext : public antlr4::ParserRuleContext {
  public:
    Model_masterContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    Component_typeContext *component_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Model_masterContext* model_master();

  class  ControlContext : public antlr4::ParserRuleContext {
  public:
    ControlContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    AlterContext *alter();
    AltergroupContext *altergroup();
    Assert_statementContext *assert_statement();
    Check_statementContext *check_statement();
    SaveContext *save();
    OptionContext *option();
    SetContext *set();
    ShellContext *shell();
    InfoContext *info();
    NodesetContext *nodeset();
    IcContext *ic();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ControlContext* control();

  class  AlterContext : public antlr4::ParserRuleContext {
  public:
    AlterContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *ALTER();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AlterContext* alter();

  class  AltergroupContext : public antlr4::ParserRuleContext {
  public:
    AltergroupContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Altergroup_headerContext *altergroup_header();
    Global_declarationsContext *global_declarations();
    Altergroup_footerContext *altergroup_footer();
    std::vector<Altergroup_contentContext *> altergroup_content();
    Altergroup_contentContext* altergroup_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  AltergroupContext* altergroup();

  class  Altergroup_headerContext : public antlr4::ParserRuleContext {
  public:
    Altergroup_headerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *ALTERGROUP();
    antlr4::tree::TerminalNode *OPEN_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Altergroup_headerContext* altergroup_header();

  class  Altergroup_contentContext : public antlr4::ParserRuleContext {
  public:
    Altergroup_contentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Netlist_entityContext *netlist_entity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Altergroup_contentContext* altergroup_content();

  class  Altergroup_footerContext : public antlr4::ParserRuleContext {
  public:
    Altergroup_footerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CLOSE_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Altergroup_footerContext* altergroup_footer();

  class  Assert_statementContext : public antlr4::ParserRuleContext {
  public:
    Assert_statementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *ASSERT();
    Parameter_assignContext *parameter_assign();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Assert_statementContext* assert_statement();

  class  Check_statementContext : public antlr4::ParserRuleContext {
  public:
    Check_statementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *CHECK();
    Parameter_assignContext *parameter_assign();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Check_statementContext* check_statement();

  class  SaveContext : public antlr4::ParserRuleContext {
  public:
    SaveContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *SAVE();
    antlr4::tree::TerminalNode *ID();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SaveContext* save();

  class  OptionContext : public antlr4::ParserRuleContext {
  public:
    OptionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *OPTIONS();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  OptionContext* option();

  class  SetContext : public antlr4::ParserRuleContext {
  public:
    SetContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *SET();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  SetContext* set();

  class  ShellContext : public antlr4::ParserRuleContext {
  public:
    ShellContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *SHELL();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ShellContext* shell();

  class  InfoContext : public antlr4::ParserRuleContext {
  public:
    InfoContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *INFO();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  InfoContext* info();

  class  NodesetContext : public antlr4::ParserRuleContext {
  public:
    NodesetContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NODESET();
    antlr4::tree::TerminalNode *EQUAL();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *EOF();
    Parameter_accessContext *parameter_access();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  NodesetContext* nodeset();

  class  IcContext : public antlr4::ParserRuleContext {
  public:
    IcContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *IC();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  IcContext* ic();

  class  StatisticsContext : public antlr4::ParserRuleContext {
  public:
    StatisticsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Statistics_headerContext *statistics_header();
    Statistics_footerContext *statistics_footer();
    std::vector<Statistics_contentContext *> statistics_content();
    Statistics_contentContext* statistics_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  StatisticsContext* statistics();

  class  Statistics_headerContext : public antlr4::ParserRuleContext {
  public:
    Statistics_headerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *STATISTICS();
    antlr4::tree::TerminalNode *OPEN_CURLY();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Statistics_headerContext* statistics_header();

  class  Statistics_contentContext : public antlr4::ParserRuleContext {
  public:
    Statistics_contentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ProcessContext *process();
    MismatchContext *mismatch();
    VaryContext *vary();
    CorrelateContext *correlate();
    TruncateContext *truncate();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Statistics_contentContext* statistics_content();

  class  Statistics_footerContext : public antlr4::ParserRuleContext {
  public:
    Statistics_footerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CLOSE_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Statistics_footerContext* statistics_footer();

  class  ProcessContext : public antlr4::ParserRuleContext {
  public:
    ProcessContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *PROCESS();
    antlr4::tree::TerminalNode *OPEN_CURLY();
    antlr4::tree::TerminalNode *CLOSE_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);
    std::vector<Statistics_contentContext *> statistics_content();
    Statistics_contentContext* statistics_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ProcessContext* process();

  class  MismatchContext : public antlr4::ParserRuleContext {
  public:
    MismatchContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *MISMATCH();
    antlr4::tree::TerminalNode *OPEN_CURLY();
    antlr4::tree::TerminalNode *CLOSE_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);
    std::vector<Statistics_contentContext *> statistics_content();
    Statistics_contentContext* statistics_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  MismatchContext* mismatch();

  class  CorrelateContext : public antlr4::ParserRuleContext {
  public:
    CorrelateContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CORRELATE();
    std::vector<antlr4::tree::TerminalNode *> ID();
    antlr4::tree::TerminalNode* ID(size_t i);
    std::vector<antlr4::tree::TerminalNode *> EQUAL();
    antlr4::tree::TerminalNode* EQUAL(size_t i);
    std::vector<antlr4::tree::TerminalNode *> OPEN_SQUARE();
    antlr4::tree::TerminalNode* OPEN_SQUARE(size_t i);
    std::vector<antlr4::tree::TerminalNode *> CLOSE_SQUARE();
    antlr4::tree::TerminalNode* CLOSE_SQUARE(size_t i);
    antlr4::tree::TerminalNode *EOF();
    std::vector<Parameter_idContext *> parameter_id();
    Parameter_idContext* parameter_id(size_t i);
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);
    Parameter_assignContext *parameter_assign();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  CorrelateContext* correlate();

  class  TruncateContext : public antlr4::ParserRuleContext {
  public:
    TruncateContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *TRUNCATE();
    Parameter_assignContext *parameter_assign();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  TruncateContext* truncate();

  class  VaryContext : public antlr4::ParserRuleContext {
  public:
    VaryContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *VARY();
    antlr4::tree::TerminalNode *ID();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  VaryContext* vary();

  class  ReliabilityContext : public antlr4::ParserRuleContext {
  public:
    ReliabilityContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Reliability_headerContext *reliability_header();
    Reliability_footerContext *reliability_footer();
    std::vector<Reliability_contentContext *> reliability_content();
    Reliability_contentContext* reliability_content(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ReliabilityContext* reliability();

  class  Reliability_headerContext : public antlr4::ParserRuleContext {
  public:
    Reliability_headerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *RELIABILITY();
    antlr4::tree::TerminalNode *OPEN_CURLY();
    Parameter_listContext *parameter_list();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Reliability_headerContext* reliability_header();

  class  Reliability_contentContext : public antlr4::ParserRuleContext {
  public:
    Reliability_contentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Reliability_controlContext *reliability_control();
    Netlist_entityContext *netlist_entity();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Reliability_contentContext* reliability_content();

  class  Reliability_footerContext : public antlr4::ParserRuleContext {
  public:
    Reliability_footerContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *CLOSE_CURLY();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Reliability_footerContext* reliability_footer();

  class  Reliability_controlContext : public antlr4::ParserRuleContext {
  public:
    Reliability_controlContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    Parameter_listContext *parameter_list();
    antlr4::tree::TerminalNode *EOF();
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Reliability_controlContext* reliability_control();

  class  Global_declarationsContext : public antlr4::ParserRuleContext {
  public:
    Global_declarationsContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *PARAMETERS();
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    antlr4::tree::TerminalNode *EOF();
    std::vector<Parameter_list_itemContext *> parameter_list_item();
    Parameter_list_itemContext* parameter_list_item(size_t i);
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Global_declarationsContext* global_declarations();

  class  ComponentContext : public antlr4::ParserRuleContext {
  public:
    ComponentContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Component_idContext *component_id();
    Component_connectionContext *component_connection();
    antlr4::tree::TerminalNode *EOF();
    std::vector<Component_attributeContext *> component_attribute();
    Component_attributeContext* component_attribute(size_t i);
    std::vector<antlr4::tree::TerminalNode *> NL();
    antlr4::tree::TerminalNode* NL(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  ComponentContext* component();

  class  Component_idContext : public antlr4::ParserRuleContext {
  public:
    Component_idContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Component_idContext* component_id();

  class  Component_connectionContext : public antlr4::ParserRuleContext {
  public:
    Component_connectionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    std::vector<Node_list_itemContext *> node_list_item();
    Node_list_itemContext* node_list_item(size_t i);
    Component_masterContext *component_master();
    std::vector<Component_termContext *> component_term();
    Component_termContext* component_term(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Component_connectionContext* component_connection();

  class  Component_termContext : public antlr4::ParserRuleContext {
  public:
    Component_termContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    NodeContext *node();
    Component_typeContext *component_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Component_termContext* component_term();

  class  Component_masterContext : public antlr4::ParserRuleContext {
  public:
    Component_masterContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    Component_typeContext *component_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Component_masterContext* component_master();

  class  Component_attributeContext : public antlr4::ParserRuleContext {
  public:
    Component_attributeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Parameter_assignContext *parameter_assign();
    Component_value_listContext *component_value_list();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Component_attributeContext* component_attribute();

  class  Component_value_listContext : public antlr4::ParserRuleContext {
  public:
    Component_value_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    antlr4::tree::TerminalNode *PWL();
    antlr4::tree::TerminalNode *SIN();
    antlr4::tree::TerminalNode *SFFM();
    antlr4::tree::TerminalNode *PULSE();
    antlr4::tree::TerminalNode *WAVE();
    antlr4::tree::TerminalNode *COEFFS();
    antlr4::tree::TerminalNode *EQUAL();
    std::vector<Array_itemContext *> array_item();
    Array_itemContext* array_item(size_t i);
    std::vector<antlr4::tree::TerminalNode *> COMMA();
    antlr4::tree::TerminalNode* COMMA(size_t i);
    antlr4::tree::TerminalNode *OPEN_SQUARE();
    antlr4::tree::TerminalNode *CLOSE_SQUARE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Component_value_listContext* component_value_list();

  class  Node_listContext : public antlr4::ParserRuleContext {
  public:
    Node_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Node_list_itemContext *> node_list_item();
    Node_list_itemContext* node_list_item(size_t i);
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Node_listContext* node_list();

  class  Node_list_itemContext : public antlr4::ParserRuleContext {
  public:
    Node_list_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    NodeContext *node();
    Node_mappingContext *node_mapping();
    Node_branchContext *node_branch();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Node_list_itemContext* node_list_item();

  class  Node_mappingContext : public antlr4::ParserRuleContext {
  public:
    Node_mappingContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<NodeContext *> node();
    NodeContext* node(size_t i);
    antlr4::tree::TerminalNode *EQUAL();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Node_mappingContext* node_mapping();

  class  Node_pairContext : public antlr4::ParserRuleContext {
  public:
    Node_pairContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<NodeContext *> node();
    NodeContext* node(size_t i);
    antlr4::tree::TerminalNode *COMMA();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Node_pairContext* node_pair();

  class  Node_branchContext : public antlr4::ParserRuleContext {
  public:
    Node_branchContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<NodeContext *> node();
    NodeContext* node(size_t i);
    antlr4::tree::TerminalNode *COLON();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Node_branchContext* node_branch();

  class  NodeContext : public antlr4::ParserRuleContext {
  public:
    NodeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *NUMBER();
    antlr4::tree::TerminalNode *DOT();
    NodeContext *node();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  NodeContext* node();

  class  ExpressionContext : public antlr4::ParserRuleContext {
  public:
    ExpressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
   
    ExpressionContext() : antlr4::ParserRuleContext() { }
    void copyFrom(ExpressionContext *context);
    using antlr4::ParserRuleContext::copyFrom;

    virtual size_t getRuleIndex() const override;

   
  };

  class  ExprParenContext : public ExpressionContext {
  public:
    ExprParenContext(ExpressionContext *ctx);

    antlr4::tree::TerminalNode *OPEN_ROUND();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    antlr4::tree::TerminalNode *OPEN_CURLY();
    antlr4::tree::TerminalNode *CLOSE_CURLY();
    std::vector<antlr4::tree::TerminalNode *> APEX();
    antlr4::tree::TerminalNode* APEX(size_t i);
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  ExprAtomContext : public ExpressionContext {
  public:
    ExprAtomContext(ExpressionContext *ctx);

    Expression_atomContext *expression_atom();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  ExprCallContext : public ExpressionContext {
  public:
    ExprCallContext(ExpressionContext *ctx);

    Expression_function_callContext *expression_function_call();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  ExprBinaryContext : public ExpressionContext {
  public:
    ExprBinaryContext(ExpressionContext *ctx);

    antlr4::Token *op = nullptr;
    std::vector<ExpressionContext *> expression();
    ExpressionContext* expression(size_t i);
    antlr4::tree::TerminalNode *POWER_OPERATOR();
    antlr4::tree::TerminalNode *STAR();
    antlr4::tree::TerminalNode *SLASH();
    antlr4::tree::TerminalNode *PERCENT();
    antlr4::tree::TerminalNode *PLUS();
    antlr4::tree::TerminalNode *MINUS();
    antlr4::tree::TerminalNode *BITWISE_SHIFT_LEFT();
    antlr4::tree::TerminalNode *BITWISE_SHIFT_RIGHT();
    antlr4::tree::TerminalNode *LESS_THAN();
    antlr4::tree::TerminalNode *LESS_THAN_EQUAL();
    antlr4::tree::TerminalNode *GREATER_THAN();
    antlr4::tree::TerminalNode *GREATER_THAN_EQUAL();
    antlr4::tree::TerminalNode *LOGIC_EQUAL();
    antlr4::tree::TerminalNode *LOGIC_NOT_EQUAL();
    antlr4::tree::TerminalNode *LOGIC_BITWISE_AND();
    antlr4::tree::TerminalNode *CARET();
    antlr4::tree::TerminalNode *LOGIC_XOR();
    antlr4::tree::TerminalNode *LOGIC_BITWISE_OR();
    antlr4::tree::TerminalNode *LOGIC_AND();
    antlr4::tree::TerminalNode *AND();
    antlr4::tree::TerminalNode *LOGIC_OR();
    antlr4::tree::TerminalNode *OR();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  ExprUnaryContext : public ExpressionContext {
  public:
    ExprUnaryContext(ExpressionContext *ctx);

    antlr4::Token *op = nullptr;
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *PLUS();
    antlr4::tree::TerminalNode *MINUS();
    antlr4::tree::TerminalNode *EXCLAMATION_MARK();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  class  ExprTernaryContext : public ExpressionContext {
  public:
    ExprTernaryContext(ExpressionContext *ctx);

    std::vector<ExpressionContext *> expression();
    ExpressionContext* expression(size_t i);
    antlr4::tree::TerminalNode *QUESTION_MARK();
    antlr4::tree::TerminalNode *COLON();
    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
  };

  ExpressionContext* expression();
  ExpressionContext* expression(int precedence);
  class  Expression_function_callContext : public antlr4::ParserRuleContext {
  public:
    Expression_function_callContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    std::vector<ExpressionContext *> expression();
    ExpressionContext* expression(size_t i);
    std::vector<antlr4::tree::TerminalNode *> COMMA();
    antlr4::tree::TerminalNode* COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Expression_function_callContext* expression_function_call();

  class  Expression_atomContext : public antlr4::ParserRuleContext {
  public:
    Expression_atomContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NUMBER();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *STRING();
    antlr4::tree::TerminalNode *PERCENTAGE();
    KeywordContext *keyword();
    Analysis_typeContext *analysis_type();
    Component_typeContext *component_type();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Expression_atomContext* expression_atom();

  class  Parameter_listContext : public antlr4::ParserRuleContext {
  public:
    Parameter_listContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<Parameter_list_itemContext *> parameter_list_item();
    Parameter_list_itemContext* parameter_list_item(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parameter_listContext* parameter_list();

  class  Parameter_list_itemContext : public antlr4::ParserRuleContext {
  public:
    Parameter_list_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Parameter_idContext *parameter_id();
    antlr4::tree::TerminalNode *EQUAL();
    Array_expressionContext *array_expression();
    ExpressionContext *expression();
    FilepathContext *filepath();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parameter_list_itemContext* parameter_list_item();

  class  Array_expressionContext : public antlr4::ParserRuleContext {
  public:
    Array_expressionContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPEN_SQUARE();
    antlr4::tree::TerminalNode *CLOSE_SQUARE();
    std::vector<Array_itemContext *> array_item();
    Array_itemContext* array_item(size_t i);
    std::vector<antlr4::tree::TerminalNode *> COMMA();
    antlr4::tree::TerminalNode* COMMA(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Array_expressionContext* array_expression();

  class  Array_itemContext : public antlr4::ParserRuleContext {
  public:
    Array_itemContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *NUMBER();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *PERCENTAGE();
    KeywordContext *keyword();
    Analysis_typeContext *analysis_type();
    Component_typeContext *component_type();
    antlr4::tree::TerminalNode *PLUS();
    antlr4::tree::TerminalNode *MINUS();
    antlr4::tree::TerminalNode *STRING();
    antlr4::tree::TerminalNode *OPEN_ROUND();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *CLOSE_ROUND();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Array_itemContext* array_item();

  class  Parameter_assignContext : public antlr4::ParserRuleContext {
  public:
    Parameter_assignContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Parameter_idContext *parameter_id();
    antlr4::tree::TerminalNode *EQUAL();
    Array_expressionContext *array_expression();
    ExpressionContext *expression();
    FilepathContext *filepath();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parameter_assignContext* parameter_assign();

  class  Parameter_idContext : public antlr4::ParserRuleContext {
  public:
    Parameter_idContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    std::vector<antlr4::tree::TerminalNode *> ID();
    antlr4::tree::TerminalNode* ID(size_t i);
    KeywordContext *keyword();
    Analysis_typeContext *analysis_type();
    Component_typeContext *component_type();
    antlr4::tree::TerminalNode *SECTION();
    antlr4::tree::TerminalNode *SAVE();
    std::vector<antlr4::tree::TerminalNode *> COLON();
    antlr4::tree::TerminalNode* COLON(size_t i);

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parameter_idContext* parameter_id();

  class  Parameter_accessContext : public antlr4::ParserRuleContext {
  public:
    Parameter_accessContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *COLON();
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *NUMBER();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Parameter_accessContext* parameter_access();

  class  Value_accessContext : public antlr4::ParserRuleContext {
  public:
    Value_accessContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *OPEN_ROUND();
    antlr4::tree::TerminalNode *CLOSE_ROUND();
    ExpressionContext *expression();
    Node_pairContext *node_pair();
    NodeContext *node();
    antlr4::tree::TerminalNode *ID();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Value_accessContext* value_access();

  class  Value_access_assignContext : public antlr4::ParserRuleContext {
  public:
    Value_access_assignContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Value_accessContext *value_access();
    antlr4::tree::TerminalNode *EQUAL();
    ExpressionContext *expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Value_access_assignContext* value_access_assign();

  class  Time_pairContext : public antlr4::ParserRuleContext {
  public:
    Time_pairContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Time_pointContext *time_point();
    ExpressionContext *expression();
    antlr4::tree::TerminalNode *OPEN_CURLY();
    antlr4::tree::TerminalNode *CLOSE_CURLY();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Time_pairContext* time_pair();

  class  Time_pointContext : public antlr4::ParserRuleContext {
  public:
    Time_pointContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    ExpressionContext *expression();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Time_pointContext* time_point();

  class  FilepathContext : public antlr4::ParserRuleContext {
  public:
    FilepathContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    Filepath_elementContext *filepath_element();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  FilepathContext* filepath();

  class  Filepath_elementContext : public antlr4::ParserRuleContext {
  public:
    Filepath_elementContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ID();
    antlr4::tree::TerminalNode *STRING();
    Filepath_elementContext *filepath_element();
    std::vector<antlr4::tree::TerminalNode *> APEX();
    antlr4::tree::TerminalNode* APEX(size_t i);
    antlr4::tree::TerminalNode *SLASH();
    antlr4::tree::TerminalNode *DOT();
    antlr4::tree::TerminalNode *MINUS();
    antlr4::tree::TerminalNode *DOLLAR();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Filepath_elementContext* filepath_element();

  class  KeywordContext : public antlr4::ParserRuleContext {
  public:
    KeywordContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *ALTER();
    antlr4::tree::TerminalNode *ALTERGROUP();
    antlr4::tree::TerminalNode *OPTIONS();
    antlr4::tree::TerminalNode *SET();
    antlr4::tree::TerminalNode *SHELL();
    antlr4::tree::TerminalNode *INFO();
    antlr4::tree::TerminalNode *NODESET();
    antlr4::tree::TerminalNode *IC();
    antlr4::tree::TerminalNode *ASSERT();
    antlr4::tree::TerminalNode *CHECK();
    antlr4::tree::TerminalNode *LANGUAGE();
    antlr4::tree::TerminalNode *PORTS();
    antlr4::tree::TerminalNode *WAVE();
    antlr4::tree::TerminalNode *PWL();
    antlr4::tree::TerminalNode *SIN();
    antlr4::tree::TerminalNode *SFFM();
    antlr4::tree::TerminalNode *PULSE();
    antlr4::tree::TerminalNode *COEFFS();
    antlr4::tree::TerminalNode *INSENSITIVE();
    antlr4::tree::TerminalNode *IF();
    antlr4::tree::TerminalNode *ELSE();
    antlr4::tree::TerminalNode *PARAMETERS();
    antlr4::tree::TerminalNode *ANALOGMODEL();
    antlr4::tree::TerminalNode *CHECKPOINT();
    antlr4::tree::TerminalNode *SPECTRE();
    antlr4::tree::TerminalNode *SPICE();
    antlr4::tree::TerminalNode *STATISTICS();
    antlr4::tree::TerminalNode *PROCESS();
    antlr4::tree::TerminalNode *CORRELATE();
    antlr4::tree::TerminalNode *TRUNCATE();
    antlr4::tree::TerminalNode *MISMATCH();
    antlr4::tree::TerminalNode *VARY();
    antlr4::tree::TerminalNode *RELIABILITY();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  KeywordContext* keyword();

  class  Analysis_typeContext : public antlr4::ParserRuleContext {
  public:
    Analysis_typeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *AC();
    antlr4::tree::TerminalNode *ACMATCH();
    antlr4::tree::TerminalNode *DC();
    antlr4::tree::TerminalNode *DCMATCH();
    antlr4::tree::TerminalNode *ENVLP();
    antlr4::tree::TerminalNode *SP();
    antlr4::tree::TerminalNode *STB();
    antlr4::tree::TerminalNode *SWEEP();
    antlr4::tree::TerminalNode *TDR();
    antlr4::tree::TerminalNode *TRAN();
    antlr4::tree::TerminalNode *XF();
    antlr4::tree::TerminalNode *PAC();
    antlr4::tree::TerminalNode *PDISTO();
    antlr4::tree::TerminalNode *PNOISE();
    antlr4::tree::TerminalNode *PSP();
    antlr4::tree::TerminalNode *PSS();
    antlr4::tree::TerminalNode *PXF();
    antlr4::tree::TerminalNode *PZ();
    antlr4::tree::TerminalNode *QPAC();
    antlr4::tree::TerminalNode *QPNOISE();
    antlr4::tree::TerminalNode *QPSP();
    antlr4::tree::TerminalNode *QPSS();
    antlr4::tree::TerminalNode *QPXF();
    antlr4::tree::TerminalNode *SENS();
    antlr4::tree::TerminalNode *MONTECARLO();
    antlr4::tree::TerminalNode *NOISE();
    antlr4::tree::TerminalNode *CHECKLIMIT();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Analysis_typeContext* analysis_type();

  class  Component_typeContext : public antlr4::ParserRuleContext {
  public:
    Component_typeContext(antlr4::ParserRuleContext *parent, size_t invokingState);
    virtual size_t getRuleIndex() const override;
    antlr4::tree::TerminalNode *A2D();
    antlr4::tree::TerminalNode *B3SOIPD();
    antlr4::tree::TerminalNode *BJT();
    antlr4::tree::TerminalNode *BJT301();
    antlr4::tree::TerminalNode *BJT500();
    antlr4::tree::TerminalNode *BJT503();
    antlr4::tree::TerminalNode *BJT504();
    antlr4::tree::TerminalNode *BJT504T();
    antlr4::tree::TerminalNode *BSIM1();
    antlr4::tree::TerminalNode *BSIM2();
    antlr4::tree::TerminalNode *BSIM3();
    antlr4::tree::TerminalNode *BSIM3V3();
    antlr4::tree::TerminalNode *BSIM4();
    antlr4::tree::TerminalNode *BSIMSOI();
    antlr4::tree::TerminalNode *BTASOI();
    antlr4::tree::TerminalNode *CAPACITOR();
    antlr4::tree::TerminalNode *CCCS();
    antlr4::tree::TerminalNode *CCVS();
    antlr4::tree::TerminalNode *CKTROM();
    antlr4::tree::TerminalNode *CORE();
    antlr4::tree::TerminalNode *D2A();
    antlr4::tree::TerminalNode *DELAY();
    antlr4::tree::TerminalNode *DIO500();
    antlr4::tree::TerminalNode *DIODE();
    antlr4::tree::TerminalNode *EKV();
    antlr4::tree::TerminalNode *FOURIER();
    antlr4::tree::TerminalNode *GAAS();
    antlr4::tree::TerminalNode *HBT();
    antlr4::tree::TerminalNode *HISIM();
    antlr4::tree::TerminalNode *HVMOS();
    antlr4::tree::TerminalNode *INDUCTOR();
    antlr4::tree::TerminalNode *INTCAP();
    antlr4::tree::TerminalNode *IPROBE();
    antlr4::tree::TerminalNode *ISOURCE();
    antlr4::tree::TerminalNode *JFET();
    antlr4::tree::TerminalNode *JUNCAP();
    antlr4::tree::TerminalNode *MISNAN();
    antlr4::tree::TerminalNode *MOS0();
    antlr4::tree::TerminalNode *MOS1();
    antlr4::tree::TerminalNode *MOS1000();
    antlr4::tree::TerminalNode *MOS1100();
    antlr4::tree::TerminalNode *MOS11010();
    antlr4::tree::TerminalNode *MOS11011();
    antlr4::tree::TerminalNode *MOS15();
    antlr4::tree::TerminalNode *MOS2();
    antlr4::tree::TerminalNode *MOS3();
    antlr4::tree::TerminalNode *MOS30();
    antlr4::tree::TerminalNode *MOS3002();
    antlr4::tree::TerminalNode *MOS3100();
    antlr4::tree::TerminalNode *MOS40();
    antlr4::tree::TerminalNode *MOS705();
    antlr4::tree::TerminalNode *MOS902();
    antlr4::tree::TerminalNode *MOS903();
    antlr4::tree::TerminalNode *MSLINE();
    antlr4::tree::TerminalNode *MTLINE();
    antlr4::tree::TerminalNode *MUTUAL_INDUCTOR();
    antlr4::tree::TerminalNode *NODCAP();
    antlr4::tree::TerminalNode *NODE();
    antlr4::tree::TerminalNode *NPORT();
    antlr4::tree::TerminalNode *PARAMTEST();
    antlr4::tree::TerminalNode *PCCCS();
    antlr4::tree::TerminalNode *PCCVS();
    antlr4::tree::TerminalNode *PHY_RES();
    antlr4::tree::TerminalNode *PORT();
    antlr4::tree::TerminalNode *PSITFT();
    antlr4::tree::TerminalNode *PVCCS();
    antlr4::tree::TerminalNode *PVCVS();
    antlr4::tree::TerminalNode *QUANTITY();
    antlr4::tree::TerminalNode *RDIFF();
    antlr4::tree::TerminalNode *RELAY();
    antlr4::tree::TerminalNode *RESISTOR();
    antlr4::tree::TerminalNode *SCCCS();
    antlr4::tree::TerminalNode *SCCVS();
    antlr4::tree::TerminalNode *SVCCS();
    antlr4::tree::TerminalNode *SVCVS();
    antlr4::tree::TerminalNode *SWITCH();
    antlr4::tree::TerminalNode *TLINE();
    antlr4::tree::TerminalNode *TOM2();
    antlr4::tree::TerminalNode *TOM3();
    antlr4::tree::TerminalNode *TRANSFORMER();
    antlr4::tree::TerminalNode *VBIC();
    antlr4::tree::TerminalNode *VCCS();
    antlr4::tree::TerminalNode *VCVS();
    antlr4::tree::TerminalNode *VSOURCE();
    antlr4::tree::TerminalNode *WINDING();
    antlr4::tree::TerminalNode *ZCCCS();
    antlr4::tree::TerminalNode *ZCCVS();
    antlr4::tree::TerminalNode *ZVCCS();
    antlr4::tree::TerminalNode *ZVCVS();
    antlr4::tree::TerminalNode *BSOURCE();

    virtual void enterRule(antlr4::tree::ParseTreeListener *listener) override;
    virtual void exitRule(antlr4::tree::ParseTreeListener *listener) override;

    virtual antlrcpp::Any accept(antlr4::tree::ParseTreeVisitor *visitor) override;
   
  };

  Component_typeContext* component_type();


  virtual bool sempred(antlr4::RuleContext *_localctx, size_t ruleIndex, size_t predicateIndex) override;
  bool expressionSempred(ExpressionContext *_localctx, size_t predicateIndex);

private:
  static std::vector<antlr4::dfa::DFA> _decisionToDFA;
  static antlr4::atn::PredictionContextCache _sharedContextCache;
  static std::vector<std::string> _ruleNames;
  static std::vector<std::string> _tokenNames;

  static std::vector<std::string> _literalNames;
  static std::vector<std::string> _symbolicNames;
  static antlr4::dfa::Vocabulary _vocabulary;
  static antlr4::atn::ATN _atn;
  static std::vector<uint16_t> _serializedATN;


  struct Initializer {
    Initializer();
  };
  static Initializer _init;
};

}  // namespace edacurry
