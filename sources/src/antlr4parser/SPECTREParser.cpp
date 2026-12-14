
// Generated from g4files/SPECTREParser.g4 by ANTLR 4.7.1


#include "SPECTREParserListener.h"
#include "SPECTREParserVisitor.h"

#include "SPECTREParser.h"


using namespace antlrcpp;
using namespace edacurry;
using namespace antlr4;

SPECTREParser::SPECTREParser(TokenStream *input) : Parser(input) {
  _interpreter = new atn::ParserATNSimulator(this, _atn, _decisionToDFA, _sharedContextCache);
}

SPECTREParser::~SPECTREParser() {
  delete _interpreter;
}

std::string SPECTREParser::getGrammarFileName() const {
  return "SPECTREParser.g4";
}

const std::vector<std::string>& SPECTREParser::getRuleNames() const {
  return _ruleNames;
}

dfa::Vocabulary& SPECTREParser::getVocabulary() const {
  return _vocabulary;
}


//----------------- NetlistContext ------------------------------------------------------------------

SPECTREParser::NetlistContext::NetlistContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::NetlistContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::NetlistContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::NetlistContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}

std::vector<SPECTREParser::Netlist_entityContext *> SPECTREParser::NetlistContext::netlist_entity() {
  return getRuleContexts<SPECTREParser::Netlist_entityContext>();
}

SPECTREParser::Netlist_entityContext* SPECTREParser::NetlistContext::netlist_entity(size_t i) {
  return getRuleContext<SPECTREParser::Netlist_entityContext>(i);
}


size_t SPECTREParser::NetlistContext::getRuleIndex() const {
  return SPECTREParser::RuleNetlist;
}

void SPECTREParser::NetlistContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNetlist(this);
}

void SPECTREParser::NetlistContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNetlist(this);
}


antlrcpp::Any SPECTREParser::NetlistContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNetlist(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::NetlistContext* SPECTREParser::netlist() {
  NetlistContext *_localctx = _tracker.createInstance<NetlistContext>(_ctx, getState());
  enterRule(_localctx, 0, SPECTREParser::RuleNetlist);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(261);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(258);
      match(SPECTREParser::NL);
      setState(263);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(273);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::GLOBAL)
      | (1ULL << SPECTREParser::INCLUDE)
      | (1ULL << SPECTREParser::CPP_INCLUDE)
      | (1ULL << SPECTREParser::AHDL_INCLUDE)
      | (1ULL << SPECTREParser::LIBRARY)
      | (1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SUBCKT)
      | (1ULL << SPECTREParser::INLINE_SUBCKT)
      | (1ULL << SPECTREParser::SIMULATOR)
      | (1ULL << SPECTREParser::MODEL)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(264);
      netlist_entity();
      setState(268);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == SPECTREParser::NL) {
        setState(265);
        match(SPECTREParser::NL);
        setState(270);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(275);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(276);
    match(SPECTREParser::EOF);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Netlist_titleContext ------------------------------------------------------------------

SPECTREParser::Netlist_titleContext::Netlist_titleContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Netlist_titleContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Netlist_titleContext::ID() {
  return getTokens(SPECTREParser::ID);
}

tree::TerminalNode* SPECTREParser::Netlist_titleContext::ID(size_t i) {
  return getToken(SPECTREParser::ID, i);
}

std::vector<tree::TerminalNode *> SPECTREParser::Netlist_titleContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Netlist_titleContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Netlist_titleContext::getRuleIndex() const {
  return SPECTREParser::RuleNetlist_title;
}

void SPECTREParser::Netlist_titleContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNetlist_title(this);
}

void SPECTREParser::Netlist_titleContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNetlist_title(this);
}


antlrcpp::Any SPECTREParser::Netlist_titleContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNetlist_title(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Netlist_titleContext* SPECTREParser::netlist_title() {
  Netlist_titleContext *_localctx = _tracker.createInstance<Netlist_titleContext>(_ctx, getState());
  enterRule(_localctx, 2, SPECTREParser::RuleNetlist_title);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(279); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(278);
      match(SPECTREParser::ID);
      setState(281); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == SPECTREParser::ID);
    setState(289);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(284); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(283);
          match(SPECTREParser::NL);
          setState(286); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(288);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Netlist_entityContext ------------------------------------------------------------------

SPECTREParser::Netlist_entityContext::Netlist_entityContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::IncludeContext* SPECTREParser::Netlist_entityContext::include() {
  return getRuleContext<SPECTREParser::IncludeContext>(0);
}

SPECTREParser::LibraryContext* SPECTREParser::Netlist_entityContext::library() {
  return getRuleContext<SPECTREParser::LibraryContext>(0);
}

SPECTREParser::SubcktContext* SPECTREParser::Netlist_entityContext::subckt() {
  return getRuleContext<SPECTREParser::SubcktContext>(0);
}

SPECTREParser::AnalysisContext* SPECTREParser::Netlist_entityContext::analysis() {
  return getRuleContext<SPECTREParser::AnalysisContext>(0);
}

SPECTREParser::GlobalContext* SPECTREParser::Netlist_entityContext::global() {
  return getRuleContext<SPECTREParser::GlobalContext>(0);
}

SPECTREParser::ModelContext* SPECTREParser::Netlist_entityContext::model() {
  return getRuleContext<SPECTREParser::ModelContext>(0);
}

SPECTREParser::Global_declarationsContext* SPECTREParser::Netlist_entityContext::global_declarations() {
  return getRuleContext<SPECTREParser::Global_declarationsContext>(0);
}

SPECTREParser::ControlContext* SPECTREParser::Netlist_entityContext::control() {
  return getRuleContext<SPECTREParser::ControlContext>(0);
}

SPECTREParser::Lang_statementContext* SPECTREParser::Netlist_entityContext::lang_statement() {
  return getRuleContext<SPECTREParser::Lang_statementContext>(0);
}

SPECTREParser::ComponentContext* SPECTREParser::Netlist_entityContext::component() {
  return getRuleContext<SPECTREParser::ComponentContext>(0);
}

SPECTREParser::SectionContext* SPECTREParser::Netlist_entityContext::section() {
  return getRuleContext<SPECTREParser::SectionContext>(0);
}

SPECTREParser::AnalogmodelContext* SPECTREParser::Netlist_entityContext::analogmodel() {
  return getRuleContext<SPECTREParser::AnalogmodelContext>(0);
}

SPECTREParser::StatisticsContext* SPECTREParser::Netlist_entityContext::statistics() {
  return getRuleContext<SPECTREParser::StatisticsContext>(0);
}


size_t SPECTREParser::Netlist_entityContext::getRuleIndex() const {
  return SPECTREParser::RuleNetlist_entity;
}

void SPECTREParser::Netlist_entityContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNetlist_entity(this);
}

void SPECTREParser::Netlist_entityContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNetlist_entity(this);
}


antlrcpp::Any SPECTREParser::Netlist_entityContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNetlist_entity(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Netlist_entityContext* SPECTREParser::netlist_entity() {
  Netlist_entityContext *_localctx = _tracker.createInstance<Netlist_entityContext>(_ctx, getState());
  enterRule(_localctx, 4, SPECTREParser::RuleNetlist_entity);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(304);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 6, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(291);
      include();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(292);
      library();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(293);
      subckt();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(294);
      analysis();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(295);
      global();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(296);
      model();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(297);
      global_declarations();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(298);
      control();
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(299);
      lang_statement();
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(300);
      component();
      break;
    }

    case 11: {
      enterOuterAlt(_localctx, 11);
      setState(301);
      section();
      break;
    }

    case 12: {
      enterOuterAlt(_localctx, 12);
      setState(302);
      analogmodel();
      break;
    }

    case 13: {
      enterOuterAlt(_localctx, 13);
      setState(303);
      statistics();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- IncludeContext ------------------------------------------------------------------

SPECTREParser::IncludeContext::IncludeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Standard_includeContext* SPECTREParser::IncludeContext::standard_include() {
  return getRuleContext<SPECTREParser::Standard_includeContext>(0);
}

SPECTREParser::Cpp_includeContext* SPECTREParser::IncludeContext::cpp_include() {
  return getRuleContext<SPECTREParser::Cpp_includeContext>(0);
}

SPECTREParser::Ahdl_includeContext* SPECTREParser::IncludeContext::ahdl_include() {
  return getRuleContext<SPECTREParser::Ahdl_includeContext>(0);
}


size_t SPECTREParser::IncludeContext::getRuleIndex() const {
  return SPECTREParser::RuleInclude;
}

void SPECTREParser::IncludeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterInclude(this);
}

void SPECTREParser::IncludeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitInclude(this);
}


antlrcpp::Any SPECTREParser::IncludeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitInclude(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::IncludeContext* SPECTREParser::include() {
  IncludeContext *_localctx = _tracker.createInstance<IncludeContext>(_ctx, getState());
  enterRule(_localctx, 6, SPECTREParser::RuleInclude);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(309);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::INCLUDE: {
        enterOuterAlt(_localctx, 1);
        setState(306);
        standard_include();
        break;
      }

      case SPECTREParser::CPP_INCLUDE: {
        enterOuterAlt(_localctx, 2);
        setState(307);
        cpp_include();
        break;
      }

      case SPECTREParser::AHDL_INCLUDE: {
        enterOuterAlt(_localctx, 3);
        setState(308);
        ahdl_include();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Standard_includeContext ------------------------------------------------------------------

SPECTREParser::Standard_includeContext::Standard_includeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Standard_includeContext::INCLUDE() {
  return getToken(SPECTREParser::INCLUDE, 0);
}

SPECTREParser::FilepathContext* SPECTREParser::Standard_includeContext::filepath() {
  return getRuleContext<SPECTREParser::FilepathContext>(0);
}

tree::TerminalNode* SPECTREParser::Standard_includeContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_assignContext* SPECTREParser::Standard_includeContext::parameter_assign() {
  return getRuleContext<SPECTREParser::Parameter_assignContext>(0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Standard_includeContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Standard_includeContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Standard_includeContext::getRuleIndex() const {
  return SPECTREParser::RuleStandard_include;
}

void SPECTREParser::Standard_includeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStandard_include(this);
}

void SPECTREParser::Standard_includeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStandard_include(this);
}


antlrcpp::Any SPECTREParser::Standard_includeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitStandard_include(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Standard_includeContext* SPECTREParser::standard_include() {
  Standard_includeContext *_localctx = _tracker.createInstance<Standard_includeContext>(_ctx, getState());
  enterRule(_localctx, 8, SPECTREParser::RuleStandard_include);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(311);
    match(SPECTREParser::INCLUDE);
    setState(312);
    filepath();
    setState(314);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(313);
      parameter_assign();
    }
    setState(322);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(317); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(316);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(319); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 9, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(321);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Cpp_includeContext ------------------------------------------------------------------

SPECTREParser::Cpp_includeContext::Cpp_includeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Cpp_includeContext::CPP_INCLUDE() {
  return getToken(SPECTREParser::CPP_INCLUDE, 0);
}

SPECTREParser::FilepathContext* SPECTREParser::Cpp_includeContext::filepath() {
  return getRuleContext<SPECTREParser::FilepathContext>(0);
}

tree::TerminalNode* SPECTREParser::Cpp_includeContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Cpp_includeContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Cpp_includeContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Cpp_includeContext::getRuleIndex() const {
  return SPECTREParser::RuleCpp_include;
}

void SPECTREParser::Cpp_includeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCpp_include(this);
}

void SPECTREParser::Cpp_includeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCpp_include(this);
}


antlrcpp::Any SPECTREParser::Cpp_includeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitCpp_include(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Cpp_includeContext* SPECTREParser::cpp_include() {
  Cpp_includeContext *_localctx = _tracker.createInstance<Cpp_includeContext>(_ctx, getState());
  enterRule(_localctx, 10, SPECTREParser::RuleCpp_include);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(324);
    match(SPECTREParser::CPP_INCLUDE);
    setState(325);
    filepath();
    setState(332);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(327); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(326);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(329); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 11, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(331);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Ahdl_includeContext ------------------------------------------------------------------

SPECTREParser::Ahdl_includeContext::Ahdl_includeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Ahdl_includeContext::AHDL_INCLUDE() {
  return getToken(SPECTREParser::AHDL_INCLUDE, 0);
}

SPECTREParser::FilepathContext* SPECTREParser::Ahdl_includeContext::filepath() {
  return getRuleContext<SPECTREParser::FilepathContext>(0);
}

tree::TerminalNode* SPECTREParser::Ahdl_includeContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

tree::TerminalNode* SPECTREParser::Ahdl_includeContext::MINUS() {
  return getToken(SPECTREParser::MINUS, 0);
}

tree::TerminalNode* SPECTREParser::Ahdl_includeContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Ahdl_includeContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Ahdl_includeContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Ahdl_includeContext::getRuleIndex() const {
  return SPECTREParser::RuleAhdl_include;
}

void SPECTREParser::Ahdl_includeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAhdl_include(this);
}

void SPECTREParser::Ahdl_includeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAhdl_include(this);
}


antlrcpp::Any SPECTREParser::Ahdl_includeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAhdl_include(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Ahdl_includeContext* SPECTREParser::ahdl_include() {
  Ahdl_includeContext *_localctx = _tracker.createInstance<Ahdl_includeContext>(_ctx, getState());
  enterRule(_localctx, 12, SPECTREParser::RuleAhdl_include);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(334);
    match(SPECTREParser::AHDL_INCLUDE);
    setState(335);
    filepath();
    setState(337);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::MINUS) {
      setState(336);
      match(SPECTREParser::MINUS);
    }
    setState(340);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::ID) {
      setState(339);
      match(SPECTREParser::ID);
    }
    setState(348);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(343); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(342);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(345); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 15, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(347);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- LangContext ------------------------------------------------------------------

SPECTREParser::LangContext::LangContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::LangContext::SIMULATOR() {
  return getToken(SPECTREParser::SIMULATOR, 0);
}

tree::TerminalNode* SPECTREParser::LangContext::LANGUAGE() {
  return getToken(SPECTREParser::LANGUAGE, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::LangContext::EQUAL() {
  return getTokens(SPECTREParser::EQUAL);
}

tree::TerminalNode* SPECTREParser::LangContext::EQUAL(size_t i) {
  return getToken(SPECTREParser::EQUAL, i);
}

tree::TerminalNode* SPECTREParser::LangContext::SPICE() {
  return getToken(SPECTREParser::SPICE, 0);
}

tree::TerminalNode* SPECTREParser::LangContext::SPECTRE() {
  return getToken(SPECTREParser::SPECTRE, 0);
}

tree::TerminalNode* SPECTREParser::LangContext::INSENSITIVE() {
  return getToken(SPECTREParser::INSENSITIVE, 0);
}

tree::TerminalNode* SPECTREParser::LangContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}


size_t SPECTREParser::LangContext::getRuleIndex() const {
  return SPECTREParser::RuleLang;
}

void SPECTREParser::LangContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLang(this);
}

void SPECTREParser::LangContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLang(this);
}


antlrcpp::Any SPECTREParser::LangContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitLang(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::LangContext* SPECTREParser::lang() {
  LangContext *_localctx = _tracker.createInstance<LangContext>(_ctx, getState());
  enterRule(_localctx, 14, SPECTREParser::RuleLang);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(363);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 18, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(350);
      match(SPECTREParser::SIMULATOR);
      setState(351);
      match(SPECTREParser::LANGUAGE);
      setState(352);
      match(SPECTREParser::EQUAL);
      setState(353);
      match(SPECTREParser::SPICE);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(354);
      match(SPECTREParser::SIMULATOR);
      setState(355);
      match(SPECTREParser::LANGUAGE);
      setState(356);
      match(SPECTREParser::EQUAL);
      setState(357);
      match(SPECTREParser::SPECTRE);
      setState(361);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == SPECTREParser::INSENSITIVE) {
        setState(358);
        match(SPECTREParser::INSENSITIVE);
        setState(359);
        match(SPECTREParser::EQUAL);
        setState(360);
        match(SPECTREParser::ID);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Lang_statementContext ------------------------------------------------------------------

SPECTREParser::Lang_statementContext::Lang_statementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::LangContext* SPECTREParser::Lang_statementContext::lang() {
  return getRuleContext<SPECTREParser::LangContext>(0);
}

tree::TerminalNode* SPECTREParser::Lang_statementContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Lang_statementContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Lang_statementContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Lang_statementContext::getRuleIndex() const {
  return SPECTREParser::RuleLang_statement;
}

void SPECTREParser::Lang_statementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLang_statement(this);
}

void SPECTREParser::Lang_statementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLang_statement(this);
}


antlrcpp::Any SPECTREParser::Lang_statementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitLang_statement(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Lang_statementContext* SPECTREParser::lang_statement() {
  Lang_statementContext *_localctx = _tracker.createInstance<Lang_statementContext>(_ctx, getState());
  enterRule(_localctx, 16, SPECTREParser::RuleLang_statement);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(365);
    lang();
    setState(372);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(367); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(366);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(369); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 19, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(371);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- LibraryContext ------------------------------------------------------------------

SPECTREParser::LibraryContext::LibraryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Library_headerContext* SPECTREParser::LibraryContext::library_header() {
  return getRuleContext<SPECTREParser::Library_headerContext>(0);
}

SPECTREParser::Library_footerContext* SPECTREParser::LibraryContext::library_footer() {
  return getRuleContext<SPECTREParser::Library_footerContext>(0);
}

std::vector<SPECTREParser::Library_contentContext *> SPECTREParser::LibraryContext::library_content() {
  return getRuleContexts<SPECTREParser::Library_contentContext>();
}

SPECTREParser::Library_contentContext* SPECTREParser::LibraryContext::library_content(size_t i) {
  return getRuleContext<SPECTREParser::Library_contentContext>(i);
}


size_t SPECTREParser::LibraryContext::getRuleIndex() const {
  return SPECTREParser::RuleLibrary;
}

void SPECTREParser::LibraryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLibrary(this);
}

void SPECTREParser::LibraryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLibrary(this);
}


antlrcpp::Any SPECTREParser::LibraryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitLibrary(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::LibraryContext* SPECTREParser::library() {
  LibraryContext *_localctx = _tracker.createInstance<LibraryContext>(_ctx, getState());
  enterRule(_localctx, 18, SPECTREParser::RuleLibrary);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(374);
    library_header();
    setState(378);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::GLOBAL)
      | (1ULL << SPECTREParser::INCLUDE)
      | (1ULL << SPECTREParser::CPP_INCLUDE)
      | (1ULL << SPECTREParser::AHDL_INCLUDE)
      | (1ULL << SPECTREParser::LIBRARY)
      | (1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SUBCKT)
      | (1ULL << SPECTREParser::INLINE_SUBCKT)
      | (1ULL << SPECTREParser::SIMULATOR)
      | (1ULL << SPECTREParser::MODEL)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(375);
      library_content();
      setState(380);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(381);
    library_footer();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Library_headerContext ------------------------------------------------------------------

SPECTREParser::Library_headerContext::Library_headerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Library_headerContext::LIBRARY() {
  return getToken(SPECTREParser::LIBRARY, 0);
}

tree::TerminalNode* SPECTREParser::Library_headerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Library_headerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Library_headerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Library_headerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Library_headerContext::getRuleIndex() const {
  return SPECTREParser::RuleLibrary_header;
}

void SPECTREParser::Library_headerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLibrary_header(this);
}

void SPECTREParser::Library_headerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLibrary_header(this);
}


antlrcpp::Any SPECTREParser::Library_headerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitLibrary_header(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Library_headerContext* SPECTREParser::library_header() {
  Library_headerContext *_localctx = _tracker.createInstance<Library_headerContext>(_ctx, getState());
  enterRule(_localctx, 20, SPECTREParser::RuleLibrary_header);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(383);
    match(SPECTREParser::LIBRARY);
    setState(384);
    match(SPECTREParser::ID);
    setState(391);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(386); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(385);
          match(SPECTREParser::NL);
          setState(388); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(390);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Library_contentContext ------------------------------------------------------------------

SPECTREParser::Library_contentContext::Library_contentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Netlist_entityContext* SPECTREParser::Library_contentContext::netlist_entity() {
  return getRuleContext<SPECTREParser::Netlist_entityContext>(0);
}


size_t SPECTREParser::Library_contentContext::getRuleIndex() const {
  return SPECTREParser::RuleLibrary_content;
}

void SPECTREParser::Library_contentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLibrary_content(this);
}

void SPECTREParser::Library_contentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLibrary_content(this);
}


antlrcpp::Any SPECTREParser::Library_contentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitLibrary_content(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Library_contentContext* SPECTREParser::library_content() {
  Library_contentContext *_localctx = _tracker.createInstance<Library_contentContext>(_ctx, getState());
  enterRule(_localctx, 22, SPECTREParser::RuleLibrary_content);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(393);
    netlist_entity();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Library_footerContext ------------------------------------------------------------------

SPECTREParser::Library_footerContext::Library_footerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Library_footerContext::LIBRARY_END() {
  return getToken(SPECTREParser::LIBRARY_END, 0);
}

tree::TerminalNode* SPECTREParser::Library_footerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

tree::TerminalNode* SPECTREParser::Library_footerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Library_footerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Library_footerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Library_footerContext::getRuleIndex() const {
  return SPECTREParser::RuleLibrary_footer;
}

void SPECTREParser::Library_footerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterLibrary_footer(this);
}

void SPECTREParser::Library_footerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitLibrary_footer(this);
}


antlrcpp::Any SPECTREParser::Library_footerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitLibrary_footer(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Library_footerContext* SPECTREParser::library_footer() {
  Library_footerContext *_localctx = _tracker.createInstance<Library_footerContext>(_ctx, getState());
  enterRule(_localctx, 24, SPECTREParser::RuleLibrary_footer);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(395);
    match(SPECTREParser::LIBRARY_END);
    setState(397);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::ID) {
      setState(396);
      match(SPECTREParser::ID);
    }
    setState(405);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(400); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(399);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(402); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 25, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(404);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SectionContext ------------------------------------------------------------------

SPECTREParser::SectionContext::SectionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Section_headerContext* SPECTREParser::SectionContext::section_header() {
  return getRuleContext<SPECTREParser::Section_headerContext>(0);
}

SPECTREParser::Section_footerContext* SPECTREParser::SectionContext::section_footer() {
  return getRuleContext<SPECTREParser::Section_footerContext>(0);
}

std::vector<SPECTREParser::Section_contentContext *> SPECTREParser::SectionContext::section_content() {
  return getRuleContexts<SPECTREParser::Section_contentContext>();
}

SPECTREParser::Section_contentContext* SPECTREParser::SectionContext::section_content(size_t i) {
  return getRuleContext<SPECTREParser::Section_contentContext>(i);
}


size_t SPECTREParser::SectionContext::getRuleIndex() const {
  return SPECTREParser::RuleSection;
}

void SPECTREParser::SectionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSection(this);
}

void SPECTREParser::SectionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSection(this);
}


antlrcpp::Any SPECTREParser::SectionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSection(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::SectionContext* SPECTREParser::section() {
  SectionContext *_localctx = _tracker.createInstance<SectionContext>(_ctx, getState());
  enterRule(_localctx, 26, SPECTREParser::RuleSection);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(407);
    section_header();
    setState(411);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::GLOBAL)
      | (1ULL << SPECTREParser::INCLUDE)
      | (1ULL << SPECTREParser::CPP_INCLUDE)
      | (1ULL << SPECTREParser::AHDL_INCLUDE)
      | (1ULL << SPECTREParser::LIBRARY)
      | (1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SUBCKT)
      | (1ULL << SPECTREParser::INLINE_SUBCKT)
      | (1ULL << SPECTREParser::SIMULATOR)
      | (1ULL << SPECTREParser::MODEL)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(408);
      section_content();
      setState(413);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(414);
    section_footer();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Section_headerContext ------------------------------------------------------------------

SPECTREParser::Section_headerContext::Section_headerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Section_headerContext::SECTION() {
  return getToken(SPECTREParser::SECTION, 0);
}

tree::TerminalNode* SPECTREParser::Section_headerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Section_headerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Section_headerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Section_headerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Section_headerContext::getRuleIndex() const {
  return SPECTREParser::RuleSection_header;
}

void SPECTREParser::Section_headerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSection_header(this);
}

void SPECTREParser::Section_headerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSection_header(this);
}


antlrcpp::Any SPECTREParser::Section_headerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSection_header(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Section_headerContext* SPECTREParser::section_header() {
  Section_headerContext *_localctx = _tracker.createInstance<Section_headerContext>(_ctx, getState());
  enterRule(_localctx, 28, SPECTREParser::RuleSection_header);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(416);
    match(SPECTREParser::SECTION);
    setState(417);
    match(SPECTREParser::ID);
    setState(424);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(419); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(418);
          match(SPECTREParser::NL);
          setState(421); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(423);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Section_contentContext ------------------------------------------------------------------

SPECTREParser::Section_contentContext::Section_contentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Netlist_entityContext* SPECTREParser::Section_contentContext::netlist_entity() {
  return getRuleContext<SPECTREParser::Netlist_entityContext>(0);
}


size_t SPECTREParser::Section_contentContext::getRuleIndex() const {
  return SPECTREParser::RuleSection_content;
}

void SPECTREParser::Section_contentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSection_content(this);
}

void SPECTREParser::Section_contentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSection_content(this);
}


antlrcpp::Any SPECTREParser::Section_contentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSection_content(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Section_contentContext* SPECTREParser::section_content() {
  Section_contentContext *_localctx = _tracker.createInstance<Section_contentContext>(_ctx, getState());
  enterRule(_localctx, 30, SPECTREParser::RuleSection_content);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(426);
    netlist_entity();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Section_footerContext ------------------------------------------------------------------

SPECTREParser::Section_footerContext::Section_footerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Section_footerContext::SECTION_END() {
  return getToken(SPECTREParser::SECTION_END, 0);
}

tree::TerminalNode* SPECTREParser::Section_footerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

tree::TerminalNode* SPECTREParser::Section_footerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Section_footerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Section_footerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Section_footerContext::getRuleIndex() const {
  return SPECTREParser::RuleSection_footer;
}

void SPECTREParser::Section_footerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSection_footer(this);
}

void SPECTREParser::Section_footerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSection_footer(this);
}


antlrcpp::Any SPECTREParser::Section_footerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSection_footer(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Section_footerContext* SPECTREParser::section_footer() {
  Section_footerContext *_localctx = _tracker.createInstance<Section_footerContext>(_ctx, getState());
  enterRule(_localctx, 32, SPECTREParser::RuleSection_footer);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(428);
    match(SPECTREParser::SECTION_END);
    setState(430);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::ID) {
      setState(429);
      match(SPECTREParser::ID);
    }
    setState(438);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(433); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(432);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(435); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 31, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(437);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AnalogmodelContext ------------------------------------------------------------------

SPECTREParser::AnalogmodelContext::AnalogmodelContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::AnalogmodelContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::AnalogmodelContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

tree::TerminalNode* SPECTREParser::AnalogmodelContext::ANALOGMODEL() {
  return getToken(SPECTREParser::ANALOGMODEL, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::AnalogmodelContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::AnalogmodelContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::AnalogmodelContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::AnalogmodelContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::AnalogmodelContext::getRuleIndex() const {
  return SPECTREParser::RuleAnalogmodel;
}

void SPECTREParser::AnalogmodelContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAnalogmodel(this);
}

void SPECTREParser::AnalogmodelContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAnalogmodel(this);
}


antlrcpp::Any SPECTREParser::AnalogmodelContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAnalogmodel(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::AnalogmodelContext* SPECTREParser::analogmodel() {
  AnalogmodelContext *_localctx = _tracker.createInstance<AnalogmodelContext>(_ctx, getState());
  enterRule(_localctx, 34, SPECTREParser::RuleAnalogmodel);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(463);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 37, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(440);
      match(SPECTREParser::ID);
      setState(441);
      node_list();
      setState(442);
      match(SPECTREParser::ANALOGMODEL);
      setState(443);
      parameter_list();
      setState(450);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(445); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(444);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(447); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 33, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(449);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(452);
      match(SPECTREParser::ID);
      setState(453);
      node_list();
      setState(454);
      match(SPECTREParser::ANALOGMODEL);
      setState(461);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(456); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(455);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(458); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 35, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(460);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SubcktContext ------------------------------------------------------------------

SPECTREParser::SubcktContext::SubcktContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Subckt_headerContext* SPECTREParser::SubcktContext::subckt_header() {
  return getRuleContext<SPECTREParser::Subckt_headerContext>(0);
}

SPECTREParser::Subckt_footerContext* SPECTREParser::SubcktContext::subckt_footer() {
  return getRuleContext<SPECTREParser::Subckt_footerContext>(0);
}

std::vector<SPECTREParser::Subckt_contentContext *> SPECTREParser::SubcktContext::subckt_content() {
  return getRuleContexts<SPECTREParser::Subckt_contentContext>();
}

SPECTREParser::Subckt_contentContext* SPECTREParser::SubcktContext::subckt_content(size_t i) {
  return getRuleContext<SPECTREParser::Subckt_contentContext>(i);
}


size_t SPECTREParser::SubcktContext::getRuleIndex() const {
  return SPECTREParser::RuleSubckt;
}

void SPECTREParser::SubcktContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSubckt(this);
}

void SPECTREParser::SubcktContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSubckt(this);
}


antlrcpp::Any SPECTREParser::SubcktContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSubckt(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::SubcktContext* SPECTREParser::subckt() {
  SubcktContext *_localctx = _tracker.createInstance<SubcktContext>(_ctx, getState());
  enterRule(_localctx, 36, SPECTREParser::RuleSubckt);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(465);
    subckt_header();
    setState(469);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::GLOBAL)
      | (1ULL << SPECTREParser::INCLUDE)
      | (1ULL << SPECTREParser::CPP_INCLUDE)
      | (1ULL << SPECTREParser::AHDL_INCLUDE)
      | (1ULL << SPECTREParser::LIBRARY)
      | (1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SUBCKT)
      | (1ULL << SPECTREParser::INLINE_SUBCKT)
      | (1ULL << SPECTREParser::SIMULATOR)
      | (1ULL << SPECTREParser::MODEL)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(466);
      subckt_content();
      setState(471);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(472);
    subckt_footer();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Subckt_headerContext ------------------------------------------------------------------

SPECTREParser::Subckt_headerContext::Subckt_headerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Subckt_headerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Subckt_headerContext::INLINE_SUBCKT() {
  return getToken(SPECTREParser::INLINE_SUBCKT, 0);
}

tree::TerminalNode* SPECTREParser::Subckt_headerContext::SUBCKT() {
  return getToken(SPECTREParser::SUBCKT, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::Subckt_headerContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Subckt_headerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Subckt_headerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Subckt_headerContext::getRuleIndex() const {
  return SPECTREParser::RuleSubckt_header;
}

void SPECTREParser::Subckt_headerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSubckt_header(this);
}

void SPECTREParser::Subckt_headerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSubckt_header(this);
}


antlrcpp::Any SPECTREParser::Subckt_headerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSubckt_header(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Subckt_headerContext* SPECTREParser::subckt_header() {
  Subckt_headerContext *_localctx = _tracker.createInstance<Subckt_headerContext>(_ctx, getState());
  enterRule(_localctx, 38, SPECTREParser::RuleSubckt_header);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(474);
    _la = _input->LA(1);
    if (!(_la == SPECTREParser::SUBCKT

    || _la == SPECTREParser::INLINE_SUBCKT)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(475);
    match(SPECTREParser::ID);
    setState(477);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(476);
      node_list();
    }
    setState(480); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(479);
      match(SPECTREParser::NL);
      setState(482); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (_la == SPECTREParser::NL);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Subckt_contentContext ------------------------------------------------------------------

SPECTREParser::Subckt_contentContext::Subckt_contentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Netlist_entityContext* SPECTREParser::Subckt_contentContext::netlist_entity() {
  return getRuleContext<SPECTREParser::Netlist_entityContext>(0);
}


size_t SPECTREParser::Subckt_contentContext::getRuleIndex() const {
  return SPECTREParser::RuleSubckt_content;
}

void SPECTREParser::Subckt_contentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSubckt_content(this);
}

void SPECTREParser::Subckt_contentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSubckt_content(this);
}


antlrcpp::Any SPECTREParser::Subckt_contentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSubckt_content(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Subckt_contentContext* SPECTREParser::subckt_content() {
  Subckt_contentContext *_localctx = _tracker.createInstance<Subckt_contentContext>(_ctx, getState());
  enterRule(_localctx, 40, SPECTREParser::RuleSubckt_content);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(484);
    netlist_entity();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Subckt_footerContext ------------------------------------------------------------------

SPECTREParser::Subckt_footerContext::Subckt_footerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Subckt_footerContext::SUBCKT_END() {
  return getToken(SPECTREParser::SUBCKT_END, 0);
}

tree::TerminalNode* SPECTREParser::Subckt_footerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

tree::TerminalNode* SPECTREParser::Subckt_footerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Subckt_footerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Subckt_footerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Subckt_footerContext::getRuleIndex() const {
  return SPECTREParser::RuleSubckt_footer;
}

void SPECTREParser::Subckt_footerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSubckt_footer(this);
}

void SPECTREParser::Subckt_footerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSubckt_footer(this);
}


antlrcpp::Any SPECTREParser::Subckt_footerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSubckt_footer(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Subckt_footerContext* SPECTREParser::subckt_footer() {
  Subckt_footerContext *_localctx = _tracker.createInstance<Subckt_footerContext>(_ctx, getState());
  enterRule(_localctx, 42, SPECTREParser::RuleSubckt_footer);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(486);
    match(SPECTREParser::SUBCKT_END);
    setState(488);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::ID) {
      setState(487);
      match(SPECTREParser::ID);
    }
    setState(496);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(491); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(490);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(493); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 42, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(495);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- If_statementContext ------------------------------------------------------------------

SPECTREParser::If_statementContext::If_statementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::If_statementContext::IF() {
  return getToken(SPECTREParser::IF, 0);
}

SPECTREParser::ExpressionContext* SPECTREParser::If_statementContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

SPECTREParser::If_bodyContext* SPECTREParser::If_statementContext::if_body() {
  return getRuleContext<SPECTREParser::If_bodyContext>(0);
}

SPECTREParser::If_alternativeContext* SPECTREParser::If_statementContext::if_alternative() {
  return getRuleContext<SPECTREParser::If_alternativeContext>(0);
}


size_t SPECTREParser::If_statementContext::getRuleIndex() const {
  return SPECTREParser::RuleIf_statement;
}

void SPECTREParser::If_statementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIf_statement(this);
}

void SPECTREParser::If_statementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIf_statement(this);
}


antlrcpp::Any SPECTREParser::If_statementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitIf_statement(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::If_statementContext* SPECTREParser::if_statement() {
  If_statementContext *_localctx = _tracker.createInstance<If_statementContext>(_ctx, getState());
  enterRule(_localctx, 44, SPECTREParser::RuleIf_statement);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(498);
    match(SPECTREParser::IF);
    setState(499);
    expression(0);
    setState(500);
    if_body();
    setState(502);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::ELSE) {
      setState(501);
      if_alternative();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- If_alternativeContext ------------------------------------------------------------------

SPECTREParser::If_alternativeContext::If_alternativeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::If_alternativeContext::ELSE() {
  return getToken(SPECTREParser::ELSE, 0);
}

SPECTREParser::If_bodyContext* SPECTREParser::If_alternativeContext::if_body() {
  return getRuleContext<SPECTREParser::If_bodyContext>(0);
}


size_t SPECTREParser::If_alternativeContext::getRuleIndex() const {
  return SPECTREParser::RuleIf_alternative;
}

void SPECTREParser::If_alternativeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIf_alternative(this);
}

void SPECTREParser::If_alternativeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIf_alternative(this);
}


antlrcpp::Any SPECTREParser::If_alternativeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitIf_alternative(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::If_alternativeContext* SPECTREParser::if_alternative() {
  If_alternativeContext *_localctx = _tracker.createInstance<If_alternativeContext>(_ctx, getState());
  enterRule(_localctx, 46, SPECTREParser::RuleIf_alternative);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(504);
    match(SPECTREParser::ELSE);
    setState(505);
    if_body();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- If_bodyContext ------------------------------------------------------------------

SPECTREParser::If_bodyContext::If_bodyContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::If_bodyContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

tree::TerminalNode* SPECTREParser::If_bodyContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

std::vector<SPECTREParser::ComponentContext *> SPECTREParser::If_bodyContext::component() {
  return getRuleContexts<SPECTREParser::ComponentContext>();
}

SPECTREParser::ComponentContext* SPECTREParser::If_bodyContext::component(size_t i) {
  return getRuleContext<SPECTREParser::ComponentContext>(i);
}

std::vector<SPECTREParser::AnalysisContext *> SPECTREParser::If_bodyContext::analysis() {
  return getRuleContexts<SPECTREParser::AnalysisContext>();
}

SPECTREParser::AnalysisContext* SPECTREParser::If_bodyContext::analysis(size_t i) {
  return getRuleContext<SPECTREParser::AnalysisContext>(i);
}

std::vector<SPECTREParser::ControlContext *> SPECTREParser::If_bodyContext::control() {
  return getRuleContexts<SPECTREParser::ControlContext>();
}

SPECTREParser::ControlContext* SPECTREParser::If_bodyContext::control(size_t i) {
  return getRuleContext<SPECTREParser::ControlContext>(i);
}

std::vector<SPECTREParser::If_statementContext *> SPECTREParser::If_bodyContext::if_statement() {
  return getRuleContexts<SPECTREParser::If_statementContext>();
}

SPECTREParser::If_statementContext* SPECTREParser::If_bodyContext::if_statement(size_t i) {
  return getRuleContext<SPECTREParser::If_statementContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::If_bodyContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::If_bodyContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}

tree::TerminalNode* SPECTREParser::If_bodyContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}


size_t SPECTREParser::If_bodyContext::getRuleIndex() const {
  return SPECTREParser::RuleIf_body;
}

void SPECTREParser::If_bodyContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIf_body(this);
}

void SPECTREParser::If_bodyContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIf_body(this);
}


antlrcpp::Any SPECTREParser::If_bodyContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitIf_body(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::If_bodyContext* SPECTREParser::if_body() {
  If_bodyContext *_localctx = _tracker.createInstance<If_bodyContext>(_ctx, getState());
  enterRule(_localctx, 48, SPECTREParser::RuleIf_body);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(520);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 47, _ctx)) {
    case 1: {
      setState(510);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == SPECTREParser::NL) {
        setState(507);
        match(SPECTREParser::NL);
        setState(512);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(513);
      match(SPECTREParser::OPEN_CURLY);
      setState(517);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 46, _ctx);
      while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
        if (alt == 1) {
          setState(514);
          match(SPECTREParser::NL); 
        }
        setState(519);
        _errHandler->sync(this);
        alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 46, _ctx);
      }
      break;
    }

    }
    setState(527); 
    _errHandler->sync(this);
    alt = 1;
    do {
      switch (alt) {
        case 1: {
              setState(527);
              _errHandler->sync(this);
              switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 48, _ctx)) {
              case 1: {
                setState(522);
                component();
                break;
              }

              case 2: {
                setState(523);
                analysis();
                break;
              }

              case 3: {
                setState(524);
                control();
                break;
              }

              case 4: {
                setState(525);
                if_statement();
                break;
              }

              case 5: {
                setState(526);
                match(SPECTREParser::NL);
                break;
              }

              }
              break;
            }

      default:
        throw NoViableAltException(this);
      }
      setState(529); 
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 49, _ctx);
    } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
    setState(538);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 51, _ctx)) {
    case 1: {
      setState(534);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while (_la == SPECTREParser::NL) {
        setState(531);
        match(SPECTREParser::NL);
        setState(536);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(537);
      match(SPECTREParser::CLOSE_CURLY);
      break;
    }

    }
    setState(546);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(541); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(540);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(543); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 52, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(545);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AnalysisContext ------------------------------------------------------------------

SPECTREParser::AnalysisContext::AnalysisContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::AcContext* SPECTREParser::AnalysisContext::ac() {
  return getRuleContext<SPECTREParser::AcContext>(0);
}

SPECTREParser::AcmatchContext* SPECTREParser::AnalysisContext::acmatch() {
  return getRuleContext<SPECTREParser::AcmatchContext>(0);
}

SPECTREParser::DcContext* SPECTREParser::AnalysisContext::dc() {
  return getRuleContext<SPECTREParser::DcContext>(0);
}

SPECTREParser::DcmatchContext* SPECTREParser::AnalysisContext::dcmatch() {
  return getRuleContext<SPECTREParser::DcmatchContext>(0);
}

SPECTREParser::EnvlpContext* SPECTREParser::AnalysisContext::envlp() {
  return getRuleContext<SPECTREParser::EnvlpContext>(0);
}

SPECTREParser::SpContext* SPECTREParser::AnalysisContext::sp() {
  return getRuleContext<SPECTREParser::SpContext>(0);
}

SPECTREParser::StbContext* SPECTREParser::AnalysisContext::stb() {
  return getRuleContext<SPECTREParser::StbContext>(0);
}

SPECTREParser::SweepContext* SPECTREParser::AnalysisContext::sweep() {
  return getRuleContext<SPECTREParser::SweepContext>(0);
}

SPECTREParser::TdrContext* SPECTREParser::AnalysisContext::tdr() {
  return getRuleContext<SPECTREParser::TdrContext>(0);
}

SPECTREParser::TranContext* SPECTREParser::AnalysisContext::tran() {
  return getRuleContext<SPECTREParser::TranContext>(0);
}

SPECTREParser::XfContext* SPECTREParser::AnalysisContext::xf() {
  return getRuleContext<SPECTREParser::XfContext>(0);
}

SPECTREParser::PacContext* SPECTREParser::AnalysisContext::pac() {
  return getRuleContext<SPECTREParser::PacContext>(0);
}

SPECTREParser::PdistoContext* SPECTREParser::AnalysisContext::pdisto() {
  return getRuleContext<SPECTREParser::PdistoContext>(0);
}

SPECTREParser::PnoiseContext* SPECTREParser::AnalysisContext::pnoise() {
  return getRuleContext<SPECTREParser::PnoiseContext>(0);
}

SPECTREParser::PspContext* SPECTREParser::AnalysisContext::psp() {
  return getRuleContext<SPECTREParser::PspContext>(0);
}

SPECTREParser::PssContext* SPECTREParser::AnalysisContext::pss() {
  return getRuleContext<SPECTREParser::PssContext>(0);
}

SPECTREParser::PxfContext* SPECTREParser::AnalysisContext::pxf() {
  return getRuleContext<SPECTREParser::PxfContext>(0);
}

SPECTREParser::PzContext* SPECTREParser::AnalysisContext::pz() {
  return getRuleContext<SPECTREParser::PzContext>(0);
}

SPECTREParser::QpacContext* SPECTREParser::AnalysisContext::qpac() {
  return getRuleContext<SPECTREParser::QpacContext>(0);
}

SPECTREParser::QpnoiseContext* SPECTREParser::AnalysisContext::qpnoise() {
  return getRuleContext<SPECTREParser::QpnoiseContext>(0);
}

SPECTREParser::QpspContext* SPECTREParser::AnalysisContext::qpsp() {
  return getRuleContext<SPECTREParser::QpspContext>(0);
}

SPECTREParser::QpssContext* SPECTREParser::AnalysisContext::qpss() {
  return getRuleContext<SPECTREParser::QpssContext>(0);
}

SPECTREParser::QpxfContext* SPECTREParser::AnalysisContext::qpxf() {
  return getRuleContext<SPECTREParser::QpxfContext>(0);
}

SPECTREParser::SensContext* SPECTREParser::AnalysisContext::sens() {
  return getRuleContext<SPECTREParser::SensContext>(0);
}

SPECTREParser::MontecarloContext* SPECTREParser::AnalysisContext::montecarlo() {
  return getRuleContext<SPECTREParser::MontecarloContext>(0);
}

SPECTREParser::NoiseContext* SPECTREParser::AnalysisContext::noise() {
  return getRuleContext<SPECTREParser::NoiseContext>(0);
}

SPECTREParser::ChecklimitContext* SPECTREParser::AnalysisContext::checklimit() {
  return getRuleContext<SPECTREParser::ChecklimitContext>(0);
}

SPECTREParser::ReliabilityContext* SPECTREParser::AnalysisContext::reliability() {
  return getRuleContext<SPECTREParser::ReliabilityContext>(0);
}


size_t SPECTREParser::AnalysisContext::getRuleIndex() const {
  return SPECTREParser::RuleAnalysis;
}

void SPECTREParser::AnalysisContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAnalysis(this);
}

void SPECTREParser::AnalysisContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAnalysis(this);
}


antlrcpp::Any SPECTREParser::AnalysisContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAnalysis(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::AnalysisContext* SPECTREParser::analysis() {
  AnalysisContext *_localctx = _tracker.createInstance<AnalysisContext>(_ctx, getState());
  enterRule(_localctx, 50, SPECTREParser::RuleAnalysis);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(576);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 54, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(548);
      ac();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(549);
      acmatch();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(550);
      dc();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(551);
      dcmatch();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(552);
      envlp();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(553);
      sp();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(554);
      stb();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(555);
      sweep();
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(556);
      tdr();
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(557);
      tran();
      break;
    }

    case 11: {
      enterOuterAlt(_localctx, 11);
      setState(558);
      xf();
      break;
    }

    case 12: {
      enterOuterAlt(_localctx, 12);
      setState(559);
      pac();
      break;
    }

    case 13: {
      enterOuterAlt(_localctx, 13);
      setState(560);
      pdisto();
      break;
    }

    case 14: {
      enterOuterAlt(_localctx, 14);
      setState(561);
      pnoise();
      break;
    }

    case 15: {
      enterOuterAlt(_localctx, 15);
      setState(562);
      psp();
      break;
    }

    case 16: {
      enterOuterAlt(_localctx, 16);
      setState(563);
      pss();
      break;
    }

    case 17: {
      enterOuterAlt(_localctx, 17);
      setState(564);
      pxf();
      break;
    }

    case 18: {
      enterOuterAlt(_localctx, 18);
      setState(565);
      pz();
      break;
    }

    case 19: {
      enterOuterAlt(_localctx, 19);
      setState(566);
      qpac();
      break;
    }

    case 20: {
      enterOuterAlt(_localctx, 20);
      setState(567);
      qpnoise();
      break;
    }

    case 21: {
      enterOuterAlt(_localctx, 21);
      setState(568);
      qpsp();
      break;
    }

    case 22: {
      enterOuterAlt(_localctx, 22);
      setState(569);
      qpss();
      break;
    }

    case 23: {
      enterOuterAlt(_localctx, 23);
      setState(570);
      qpxf();
      break;
    }

    case 24: {
      enterOuterAlt(_localctx, 24);
      setState(571);
      sens();
      break;
    }

    case 25: {
      enterOuterAlt(_localctx, 25);
      setState(572);
      montecarlo();
      break;
    }

    case 26: {
      enterOuterAlt(_localctx, 26);
      setState(573);
      noise();
      break;
    }

    case 27: {
      enterOuterAlt(_localctx, 27);
      setState(574);
      checklimit();
      break;
    }

    case 28: {
      enterOuterAlt(_localctx, 28);
      setState(575);
      reliability();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AcContext ------------------------------------------------------------------

SPECTREParser::AcContext::AcContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::AcContext::AC() {
  return getTokens(SPECTREParser::AC);
}

tree::TerminalNode* SPECTREParser::AcContext::AC(size_t i) {
  return getToken(SPECTREParser::AC, i);
}

tree::TerminalNode* SPECTREParser::AcContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::AcContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::AcContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::AcContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::AcContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::AcContext::getRuleIndex() const {
  return SPECTREParser::RuleAc;
}

void SPECTREParser::AcContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAc(this);
}

void SPECTREParser::AcContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAc(this);
}


antlrcpp::Any SPECTREParser::AcContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAc(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::AcContext* SPECTREParser::ac() {
  AcContext *_localctx = _tracker.createInstance<AcContext>(_ctx, getState());
  enterRule(_localctx, 52, SPECTREParser::RuleAc);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(579);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 55, _ctx)) {
    case 1: {
      setState(578);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::AC || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(581);
    match(SPECTREParser::AC);
    setState(583);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(582);
      parameter_list();
    }
    setState(591);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(586); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(585);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(588); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 57, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(590);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AcmatchContext ------------------------------------------------------------------

SPECTREParser::AcmatchContext::AcmatchContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::AcmatchContext::ACMATCH() {
  return getTokens(SPECTREParser::ACMATCH);
}

tree::TerminalNode* SPECTREParser::AcmatchContext::ACMATCH(size_t i) {
  return getToken(SPECTREParser::ACMATCH, i);
}

tree::TerminalNode* SPECTREParser::AcmatchContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::AcmatchContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::AcmatchContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::AcmatchContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::AcmatchContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::AcmatchContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::AcmatchContext::getRuleIndex() const {
  return SPECTREParser::RuleAcmatch;
}

void SPECTREParser::AcmatchContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAcmatch(this);
}

void SPECTREParser::AcmatchContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAcmatch(this);
}


antlrcpp::Any SPECTREParser::AcmatchContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAcmatch(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::AcmatchContext* SPECTREParser::acmatch() {
  AcmatchContext *_localctx = _tracker.createInstance<AcmatchContext>(_ctx, getState());
  enterRule(_localctx, 54, SPECTREParser::RuleAcmatch);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(594);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 59, _ctx)) {
    case 1: {
      setState(593);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::ACMATCH || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(597);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(596);
      node_list();
    }
    setState(599);
    match(SPECTREParser::ACMATCH);
    setState(601);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(600);
      parameter_list();
    }
    setState(609);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(604); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(603);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(606); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 62, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(608);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DcContext ------------------------------------------------------------------

SPECTREParser::DcContext::DcContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::DcContext::DC() {
  return getTokens(SPECTREParser::DC);
}

tree::TerminalNode* SPECTREParser::DcContext::DC(size_t i) {
  return getToken(SPECTREParser::DC, i);
}

tree::TerminalNode* SPECTREParser::DcContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::DcContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::DcContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::DcContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::DcContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::DcContext::getRuleIndex() const {
  return SPECTREParser::RuleDc;
}

void SPECTREParser::DcContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDc(this);
}

void SPECTREParser::DcContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDc(this);
}


antlrcpp::Any SPECTREParser::DcContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitDc(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::DcContext* SPECTREParser::dc() {
  DcContext *_localctx = _tracker.createInstance<DcContext>(_ctx, getState());
  enterRule(_localctx, 56, SPECTREParser::RuleDc);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(612);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 64, _ctx)) {
    case 1: {
      setState(611);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::DC || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(614);
    match(SPECTREParser::DC);
    setState(616);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(615);
      parameter_list();
    }
    setState(624);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(619); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(618);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(621); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 66, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(623);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- DcmatchContext ------------------------------------------------------------------

SPECTREParser::DcmatchContext::DcmatchContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::DcmatchContext::DCMATCH() {
  return getTokens(SPECTREParser::DCMATCH);
}

tree::TerminalNode* SPECTREParser::DcmatchContext::DCMATCH(size_t i) {
  return getToken(SPECTREParser::DCMATCH, i);
}

tree::TerminalNode* SPECTREParser::DcmatchContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::DcmatchContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::DcmatchContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::DcmatchContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::DcmatchContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::DcmatchContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::DcmatchContext::getRuleIndex() const {
  return SPECTREParser::RuleDcmatch;
}

void SPECTREParser::DcmatchContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterDcmatch(this);
}

void SPECTREParser::DcmatchContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitDcmatch(this);
}


antlrcpp::Any SPECTREParser::DcmatchContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitDcmatch(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::DcmatchContext* SPECTREParser::dcmatch() {
  DcmatchContext *_localctx = _tracker.createInstance<DcmatchContext>(_ctx, getState());
  enterRule(_localctx, 58, SPECTREParser::RuleDcmatch);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(627);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 68, _ctx)) {
    case 1: {
      setState(626);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::DCMATCH || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(630);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(629);
      node_list();
    }
    setState(632);
    match(SPECTREParser::DCMATCH);
    setState(634);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(633);
      parameter_list();
    }
    setState(642);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(637); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(636);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(639); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 71, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(641);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- EnvlpContext ------------------------------------------------------------------

SPECTREParser::EnvlpContext::EnvlpContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::EnvlpContext::ENVLP() {
  return getTokens(SPECTREParser::ENVLP);
}

tree::TerminalNode* SPECTREParser::EnvlpContext::ENVLP(size_t i) {
  return getToken(SPECTREParser::ENVLP, i);
}

tree::TerminalNode* SPECTREParser::EnvlpContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::EnvlpContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::EnvlpContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::EnvlpContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::EnvlpContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::EnvlpContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::EnvlpContext::getRuleIndex() const {
  return SPECTREParser::RuleEnvlp;
}

void SPECTREParser::EnvlpContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterEnvlp(this);
}

void SPECTREParser::EnvlpContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitEnvlp(this);
}


antlrcpp::Any SPECTREParser::EnvlpContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitEnvlp(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::EnvlpContext* SPECTREParser::envlp() {
  EnvlpContext *_localctx = _tracker.createInstance<EnvlpContext>(_ctx, getState());
  enterRule(_localctx, 60, SPECTREParser::RuleEnvlp);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(645);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 73, _ctx)) {
    case 1: {
      setState(644);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::ENVLP || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(648);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(647);
      node_list();
    }
    setState(650);
    match(SPECTREParser::ENVLP);
    setState(652);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(651);
      parameter_list();
    }
    setState(660);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(655); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(654);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(657); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 76, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(659);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SpContext ------------------------------------------------------------------

SPECTREParser::SpContext::SpContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::SpContext::SP() {
  return getTokens(SPECTREParser::SP);
}

tree::TerminalNode* SPECTREParser::SpContext::SP(size_t i) {
  return getToken(SPECTREParser::SP, i);
}

tree::TerminalNode* SPECTREParser::SpContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::SpContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::SpContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::SpContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::SpContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::SpContext::getRuleIndex() const {
  return SPECTREParser::RuleSp;
}

void SPECTREParser::SpContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSp(this);
}

void SPECTREParser::SpContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSp(this);
}


antlrcpp::Any SPECTREParser::SpContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSp(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::SpContext* SPECTREParser::sp() {
  SpContext *_localctx = _tracker.createInstance<SpContext>(_ctx, getState());
  enterRule(_localctx, 62, SPECTREParser::RuleSp);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(663);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 78, _ctx)) {
    case 1: {
      setState(662);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::SP || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(665);
    match(SPECTREParser::SP);
    setState(667);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(666);
      parameter_list();
    }
    setState(675);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(670); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(669);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(672); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 80, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(674);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StbContext ------------------------------------------------------------------

SPECTREParser::StbContext::StbContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::StbContext::STB() {
  return getTokens(SPECTREParser::STB);
}

tree::TerminalNode* SPECTREParser::StbContext::STB(size_t i) {
  return getToken(SPECTREParser::STB, i);
}

tree::TerminalNode* SPECTREParser::StbContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::StbContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::StbContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::StbContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::StbContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::StbContext::getRuleIndex() const {
  return SPECTREParser::RuleStb;
}

void SPECTREParser::StbContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStb(this);
}

void SPECTREParser::StbContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStb(this);
}


antlrcpp::Any SPECTREParser::StbContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitStb(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::StbContext* SPECTREParser::stb() {
  StbContext *_localctx = _tracker.createInstance<StbContext>(_ctx, getState());
  enterRule(_localctx, 64, SPECTREParser::RuleStb);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(678);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 82, _ctx)) {
    case 1: {
      setState(677);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::STB || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(680);
    match(SPECTREParser::STB);
    setState(682);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(681);
      parameter_list();
    }
    setState(690);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(685); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(684);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(687); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 84, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(689);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SweepContext ------------------------------------------------------------------

SPECTREParser::SweepContext::SweepContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Sweep_headerContext* SPECTREParser::SweepContext::sweep_header() {
  return getRuleContext<SPECTREParser::Sweep_headerContext>(0);
}

SPECTREParser::Sweep_footerContext* SPECTREParser::SweepContext::sweep_footer() {
  return getRuleContext<SPECTREParser::Sweep_footerContext>(0);
}

std::vector<SPECTREParser::Sweep_contentContext *> SPECTREParser::SweepContext::sweep_content() {
  return getRuleContexts<SPECTREParser::Sweep_contentContext>();
}

SPECTREParser::Sweep_contentContext* SPECTREParser::SweepContext::sweep_content(size_t i) {
  return getRuleContext<SPECTREParser::Sweep_contentContext>(i);
}


size_t SPECTREParser::SweepContext::getRuleIndex() const {
  return SPECTREParser::RuleSweep;
}

void SPECTREParser::SweepContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSweep(this);
}

void SPECTREParser::SweepContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSweep(this);
}


antlrcpp::Any SPECTREParser::SweepContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSweep(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::SweepContext* SPECTREParser::sweep() {
  SweepContext *_localctx = _tracker.createInstance<SweepContext>(_ctx, getState());
  enterRule(_localctx, 66, SPECTREParser::RuleSweep);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(692);
    sweep_header();
    setState(694); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(693);
      sweep_content();
      setState(696); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::GLOBAL)
      | (1ULL << SPECTREParser::INCLUDE)
      | (1ULL << SPECTREParser::CPP_INCLUDE)
      | (1ULL << SPECTREParser::AHDL_INCLUDE)
      | (1ULL << SPECTREParser::LIBRARY)
      | (1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SUBCKT)
      | (1ULL << SPECTREParser::INLINE_SUBCKT)
      | (1ULL << SPECTREParser::SIMULATOR)
      | (1ULL << SPECTREParser::MODEL)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0));
    setState(698);
    sweep_footer();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sweep_headerContext ------------------------------------------------------------------

SPECTREParser::Sweep_headerContext::Sweep_headerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::Sweep_headerContext::SWEEP() {
  return getTokens(SPECTREParser::SWEEP);
}

tree::TerminalNode* SPECTREParser::Sweep_headerContext::SWEEP(size_t i) {
  return getToken(SPECTREParser::SWEEP, i);
}

tree::TerminalNode* SPECTREParser::Sweep_headerContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Sweep_headerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Sweep_headerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Sweep_headerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}

std::vector<SPECTREParser::Parameter_listContext *> SPECTREParser::Sweep_headerContext::parameter_list() {
  return getRuleContexts<SPECTREParser::Parameter_listContext>();
}

SPECTREParser::Parameter_listContext* SPECTREParser::Sweep_headerContext::parameter_list(size_t i) {
  return getRuleContext<SPECTREParser::Parameter_listContext>(i);
}

tree::TerminalNode* SPECTREParser::Sweep_headerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}


size_t SPECTREParser::Sweep_headerContext::getRuleIndex() const {
  return SPECTREParser::RuleSweep_header;
}

void SPECTREParser::Sweep_headerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSweep_header(this);
}

void SPECTREParser::Sweep_headerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSweep_header(this);
}


antlrcpp::Any SPECTREParser::Sweep_headerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSweep_header(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Sweep_headerContext* SPECTREParser::sweep_header() {
  Sweep_headerContext *_localctx = _tracker.createInstance<Sweep_headerContext>(_ctx, getState());
  enterRule(_localctx, 68, SPECTREParser::RuleSweep_header);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(701);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 87, _ctx)) {
    case 1: {
      setState(700);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::SWEEP || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(703);
    match(SPECTREParser::SWEEP);
    setState(707);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(704);
      match(SPECTREParser::NL);
      setState(709);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(713);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(710);
      parameter_list();
      setState(715);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(716);
    match(SPECTREParser::OPEN_CURLY);
    setState(723);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(718); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(717);
          match(SPECTREParser::NL);
          setState(720); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(722);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sweep_contentContext ------------------------------------------------------------------

SPECTREParser::Sweep_contentContext::Sweep_contentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Netlist_entityContext* SPECTREParser::Sweep_contentContext::netlist_entity() {
  return getRuleContext<SPECTREParser::Netlist_entityContext>(0);
}


size_t SPECTREParser::Sweep_contentContext::getRuleIndex() const {
  return SPECTREParser::RuleSweep_content;
}

void SPECTREParser::Sweep_contentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSweep_content(this);
}

void SPECTREParser::Sweep_contentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSweep_content(this);
}


antlrcpp::Any SPECTREParser::Sweep_contentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSweep_content(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Sweep_contentContext* SPECTREParser::sweep_content() {
  Sweep_contentContext *_localctx = _tracker.createInstance<Sweep_contentContext>(_ctx, getState());
  enterRule(_localctx, 70, SPECTREParser::RuleSweep_content);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(725);
    netlist_entity();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sweep_footerContext ------------------------------------------------------------------

SPECTREParser::Sweep_footerContext::Sweep_footerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Sweep_footerContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Sweep_footerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Sweep_footerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Sweep_footerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Sweep_footerContext::getRuleIndex() const {
  return SPECTREParser::RuleSweep_footer;
}

void SPECTREParser::Sweep_footerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSweep_footer(this);
}

void SPECTREParser::Sweep_footerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSweep_footer(this);
}


antlrcpp::Any SPECTREParser::Sweep_footerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSweep_footer(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Sweep_footerContext* SPECTREParser::sweep_footer() {
  Sweep_footerContext *_localctx = _tracker.createInstance<Sweep_footerContext>(_ctx, getState());
  enterRule(_localctx, 72, SPECTREParser::RuleSweep_footer);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(727);
    match(SPECTREParser::CLOSE_CURLY);
    setState(734);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(729); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(728);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(731); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 92, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(733);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TdrContext ------------------------------------------------------------------

SPECTREParser::TdrContext::TdrContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::TdrContext::TDR() {
  return getTokens(SPECTREParser::TDR);
}

tree::TerminalNode* SPECTREParser::TdrContext::TDR(size_t i) {
  return getToken(SPECTREParser::TDR, i);
}

tree::TerminalNode* SPECTREParser::TdrContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::TdrContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::TdrContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::TdrContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::TdrContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::TdrContext::getRuleIndex() const {
  return SPECTREParser::RuleTdr;
}

void SPECTREParser::TdrContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTdr(this);
}

void SPECTREParser::TdrContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTdr(this);
}


antlrcpp::Any SPECTREParser::TdrContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitTdr(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::TdrContext* SPECTREParser::tdr() {
  TdrContext *_localctx = _tracker.createInstance<TdrContext>(_ctx, getState());
  enterRule(_localctx, 74, SPECTREParser::RuleTdr);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(737);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 94, _ctx)) {
    case 1: {
      setState(736);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::TDR || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(739);
    match(SPECTREParser::TDR);
    setState(741);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(740);
      parameter_list();
    }
    setState(749);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(744); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(743);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(746); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 96, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(748);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TranContext ------------------------------------------------------------------

SPECTREParser::TranContext::TranContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::TranContext::TRAN() {
  return getTokens(SPECTREParser::TRAN);
}

tree::TerminalNode* SPECTREParser::TranContext::TRAN(size_t i) {
  return getToken(SPECTREParser::TRAN, i);
}

tree::TerminalNode* SPECTREParser::TranContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::TranContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::TranContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::TranContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::TranContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::TranContext::getRuleIndex() const {
  return SPECTREParser::RuleTran;
}

void SPECTREParser::TranContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTran(this);
}

void SPECTREParser::TranContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTran(this);
}


antlrcpp::Any SPECTREParser::TranContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitTran(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::TranContext* SPECTREParser::tran() {
  TranContext *_localctx = _tracker.createInstance<TranContext>(_ctx, getState());
  enterRule(_localctx, 76, SPECTREParser::RuleTran);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(752);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 98, _ctx)) {
    case 1: {
      setState(751);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::TRAN || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(754);
    match(SPECTREParser::TRAN);
    setState(756);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(755);
      parameter_list();
    }
    setState(764);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(759); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(758);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(761); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 100, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(763);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- XfContext ------------------------------------------------------------------

SPECTREParser::XfContext::XfContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::XfContext::XF() {
  return getTokens(SPECTREParser::XF);
}

tree::TerminalNode* SPECTREParser::XfContext::XF(size_t i) {
  return getToken(SPECTREParser::XF, i);
}

tree::TerminalNode* SPECTREParser::XfContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::XfContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::XfContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::XfContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::XfContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::XfContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::XfContext::getRuleIndex() const {
  return SPECTREParser::RuleXf;
}

void SPECTREParser::XfContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterXf(this);
}

void SPECTREParser::XfContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitXf(this);
}


antlrcpp::Any SPECTREParser::XfContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitXf(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::XfContext* SPECTREParser::xf() {
  XfContext *_localctx = _tracker.createInstance<XfContext>(_ctx, getState());
  enterRule(_localctx, 78, SPECTREParser::RuleXf);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(767);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 102, _ctx)) {
    case 1: {
      setState(766);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::XF || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(770);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(769);
      node_list();
    }
    setState(772);
    match(SPECTREParser::XF);
    setState(774);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(773);
      parameter_list();
    }
    setState(782);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(777); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(776);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(779); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 105, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(781);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PacContext ------------------------------------------------------------------

SPECTREParser::PacContext::PacContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::PacContext::PAC() {
  return getTokens(SPECTREParser::PAC);
}

tree::TerminalNode* SPECTREParser::PacContext::PAC(size_t i) {
  return getToken(SPECTREParser::PAC, i);
}

tree::TerminalNode* SPECTREParser::PacContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::PacContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::PacContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::PacContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::PacContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::PacContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::PacContext::getRuleIndex() const {
  return SPECTREParser::RulePac;
}

void SPECTREParser::PacContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPac(this);
}

void SPECTREParser::PacContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPac(this);
}


antlrcpp::Any SPECTREParser::PacContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitPac(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::PacContext* SPECTREParser::pac() {
  PacContext *_localctx = _tracker.createInstance<PacContext>(_ctx, getState());
  enterRule(_localctx, 80, SPECTREParser::RulePac);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(785);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 107, _ctx)) {
    case 1: {
      setState(784);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::PAC || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(788);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(787);
      node_list();
    }
    setState(790);
    match(SPECTREParser::PAC);
    setState(792);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(791);
      parameter_list();
    }
    setState(800);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(795); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(794);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(797); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 110, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(799);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PdistoContext ------------------------------------------------------------------

SPECTREParser::PdistoContext::PdistoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::PdistoContext::PDISTO() {
  return getTokens(SPECTREParser::PDISTO);
}

tree::TerminalNode* SPECTREParser::PdistoContext::PDISTO(size_t i) {
  return getToken(SPECTREParser::PDISTO, i);
}

tree::TerminalNode* SPECTREParser::PdistoContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::PdistoContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::PdistoContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::PdistoContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::PdistoContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::PdistoContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::PdistoContext::getRuleIndex() const {
  return SPECTREParser::RulePdisto;
}

void SPECTREParser::PdistoContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPdisto(this);
}

void SPECTREParser::PdistoContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPdisto(this);
}


antlrcpp::Any SPECTREParser::PdistoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitPdisto(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::PdistoContext* SPECTREParser::pdisto() {
  PdistoContext *_localctx = _tracker.createInstance<PdistoContext>(_ctx, getState());
  enterRule(_localctx, 82, SPECTREParser::RulePdisto);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(803);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 112, _ctx)) {
    case 1: {
      setState(802);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::PDISTO || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(806);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(805);
      node_list();
    }
    setState(808);
    match(SPECTREParser::PDISTO);
    setState(810);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(809);
      parameter_list();
    }
    setState(818);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(813); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(812);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(815); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 115, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(817);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PnoiseContext ------------------------------------------------------------------

SPECTREParser::PnoiseContext::PnoiseContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::PnoiseContext::PNOISE() {
  return getTokens(SPECTREParser::PNOISE);
}

tree::TerminalNode* SPECTREParser::PnoiseContext::PNOISE(size_t i) {
  return getToken(SPECTREParser::PNOISE, i);
}

tree::TerminalNode* SPECTREParser::PnoiseContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::PnoiseContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::PnoiseContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::PnoiseContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::PnoiseContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::PnoiseContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::PnoiseContext::getRuleIndex() const {
  return SPECTREParser::RulePnoise;
}

void SPECTREParser::PnoiseContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPnoise(this);
}

void SPECTREParser::PnoiseContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPnoise(this);
}


antlrcpp::Any SPECTREParser::PnoiseContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitPnoise(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::PnoiseContext* SPECTREParser::pnoise() {
  PnoiseContext *_localctx = _tracker.createInstance<PnoiseContext>(_ctx, getState());
  enterRule(_localctx, 84, SPECTREParser::RulePnoise);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(821);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 117, _ctx)) {
    case 1: {
      setState(820);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::PNOISE || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(824);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(823);
      node_list();
    }
    setState(826);
    match(SPECTREParser::PNOISE);
    setState(828);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(827);
      parameter_list();
    }
    setState(836);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(831); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(830);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(833); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 120, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(835);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PspContext ------------------------------------------------------------------

SPECTREParser::PspContext::PspContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::PspContext::PSP() {
  return getTokens(SPECTREParser::PSP);
}

tree::TerminalNode* SPECTREParser::PspContext::PSP(size_t i) {
  return getToken(SPECTREParser::PSP, i);
}

tree::TerminalNode* SPECTREParser::PspContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::PspContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::PspContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::PspContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::PspContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::PspContext::getRuleIndex() const {
  return SPECTREParser::RulePsp;
}

void SPECTREParser::PspContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPsp(this);
}

void SPECTREParser::PspContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPsp(this);
}


antlrcpp::Any SPECTREParser::PspContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitPsp(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::PspContext* SPECTREParser::psp() {
  PspContext *_localctx = _tracker.createInstance<PspContext>(_ctx, getState());
  enterRule(_localctx, 86, SPECTREParser::RulePsp);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(839);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 122, _ctx)) {
    case 1: {
      setState(838);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::PSP || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(841);
    match(SPECTREParser::PSP);
    setState(843);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(842);
      parameter_list();
    }
    setState(851);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(846); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(845);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(848); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 124, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(850);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PssContext ------------------------------------------------------------------

SPECTREParser::PssContext::PssContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::PssContext::PSS() {
  return getTokens(SPECTREParser::PSS);
}

tree::TerminalNode* SPECTREParser::PssContext::PSS(size_t i) {
  return getToken(SPECTREParser::PSS, i);
}

tree::TerminalNode* SPECTREParser::PssContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::PssContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::PssContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::PssContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::PssContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::PssContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::PssContext::getRuleIndex() const {
  return SPECTREParser::RulePss;
}

void SPECTREParser::PssContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPss(this);
}

void SPECTREParser::PssContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPss(this);
}


antlrcpp::Any SPECTREParser::PssContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitPss(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::PssContext* SPECTREParser::pss() {
  PssContext *_localctx = _tracker.createInstance<PssContext>(_ctx, getState());
  enterRule(_localctx, 88, SPECTREParser::RulePss);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(854);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 126, _ctx)) {
    case 1: {
      setState(853);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::PSS || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(857);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(856);
      node_list();
    }
    setState(859);
    match(SPECTREParser::PSS);
    setState(861);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(860);
      parameter_list();
    }
    setState(869);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(864); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(863);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(866); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 129, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(868);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PxfContext ------------------------------------------------------------------

SPECTREParser::PxfContext::PxfContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::PxfContext::PXF() {
  return getTokens(SPECTREParser::PXF);
}

tree::TerminalNode* SPECTREParser::PxfContext::PXF(size_t i) {
  return getToken(SPECTREParser::PXF, i);
}

tree::TerminalNode* SPECTREParser::PxfContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::PxfContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::PxfContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::PxfContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::PxfContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::PxfContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::PxfContext::getRuleIndex() const {
  return SPECTREParser::RulePxf;
}

void SPECTREParser::PxfContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPxf(this);
}

void SPECTREParser::PxfContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPxf(this);
}


antlrcpp::Any SPECTREParser::PxfContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitPxf(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::PxfContext* SPECTREParser::pxf() {
  PxfContext *_localctx = _tracker.createInstance<PxfContext>(_ctx, getState());
  enterRule(_localctx, 90, SPECTREParser::RulePxf);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(872);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 131, _ctx)) {
    case 1: {
      setState(871);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::PXF || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(875);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(874);
      node_list();
    }
    setState(877);
    match(SPECTREParser::PXF);
    setState(879);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(878);
      parameter_list();
    }
    setState(887);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(882); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(881);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(884); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 134, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(886);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- PzContext ------------------------------------------------------------------

SPECTREParser::PzContext::PzContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::PzContext::PZ() {
  return getTokens(SPECTREParser::PZ);
}

tree::TerminalNode* SPECTREParser::PzContext::PZ(size_t i) {
  return getToken(SPECTREParser::PZ, i);
}

tree::TerminalNode* SPECTREParser::PzContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::PzContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::PzContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::PzContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::PzContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::PzContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::PzContext::getRuleIndex() const {
  return SPECTREParser::RulePz;
}

void SPECTREParser::PzContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterPz(this);
}

void SPECTREParser::PzContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitPz(this);
}


antlrcpp::Any SPECTREParser::PzContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitPz(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::PzContext* SPECTREParser::pz() {
  PzContext *_localctx = _tracker.createInstance<PzContext>(_ctx, getState());
  enterRule(_localctx, 92, SPECTREParser::RulePz);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(890);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 136, _ctx)) {
    case 1: {
      setState(889);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::PZ || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(893);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(892);
      node_list();
    }
    setState(895);
    match(SPECTREParser::PZ);
    setState(897);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(896);
      parameter_list();
    }
    setState(905);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(900); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(899);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(902); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 139, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(904);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- QpacContext ------------------------------------------------------------------

SPECTREParser::QpacContext::QpacContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::QpacContext::QPAC() {
  return getTokens(SPECTREParser::QPAC);
}

tree::TerminalNode* SPECTREParser::QpacContext::QPAC(size_t i) {
  return getToken(SPECTREParser::QPAC, i);
}

tree::TerminalNode* SPECTREParser::QpacContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::QpacContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::QpacContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::QpacContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::QpacContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::QpacContext::getRuleIndex() const {
  return SPECTREParser::RuleQpac;
}

void SPECTREParser::QpacContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterQpac(this);
}

void SPECTREParser::QpacContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitQpac(this);
}


antlrcpp::Any SPECTREParser::QpacContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitQpac(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::QpacContext* SPECTREParser::qpac() {
  QpacContext *_localctx = _tracker.createInstance<QpacContext>(_ctx, getState());
  enterRule(_localctx, 94, SPECTREParser::RuleQpac);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(908);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 141, _ctx)) {
    case 1: {
      setState(907);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::QPAC || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(910);
    match(SPECTREParser::QPAC);
    setState(912);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(911);
      parameter_list();
    }
    setState(920);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(915); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(914);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(917); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 143, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(919);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- QpnoiseContext ------------------------------------------------------------------

SPECTREParser::QpnoiseContext::QpnoiseContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::QpnoiseContext::QPNOISE() {
  return getTokens(SPECTREParser::QPNOISE);
}

tree::TerminalNode* SPECTREParser::QpnoiseContext::QPNOISE(size_t i) {
  return getToken(SPECTREParser::QPNOISE, i);
}

tree::TerminalNode* SPECTREParser::QpnoiseContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::QpnoiseContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::QpnoiseContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::QpnoiseContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::QpnoiseContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::QpnoiseContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::QpnoiseContext::getRuleIndex() const {
  return SPECTREParser::RuleQpnoise;
}

void SPECTREParser::QpnoiseContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterQpnoise(this);
}

void SPECTREParser::QpnoiseContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitQpnoise(this);
}


antlrcpp::Any SPECTREParser::QpnoiseContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitQpnoise(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::QpnoiseContext* SPECTREParser::qpnoise() {
  QpnoiseContext *_localctx = _tracker.createInstance<QpnoiseContext>(_ctx, getState());
  enterRule(_localctx, 96, SPECTREParser::RuleQpnoise);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(923);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 145, _ctx)) {
    case 1: {
      setState(922);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::QPNOISE || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(926);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(925);
      node_list();
    }
    setState(928);
    match(SPECTREParser::QPNOISE);
    setState(930);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(929);
      parameter_list();
    }
    setState(938);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(933); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(932);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(935); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 148, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(937);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- QpspContext ------------------------------------------------------------------

SPECTREParser::QpspContext::QpspContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::QpspContext::QPSP() {
  return getTokens(SPECTREParser::QPSP);
}

tree::TerminalNode* SPECTREParser::QpspContext::QPSP(size_t i) {
  return getToken(SPECTREParser::QPSP, i);
}

tree::TerminalNode* SPECTREParser::QpspContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::QpspContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::QpspContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::QpspContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::QpspContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::QpspContext::getRuleIndex() const {
  return SPECTREParser::RuleQpsp;
}

void SPECTREParser::QpspContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterQpsp(this);
}

void SPECTREParser::QpspContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitQpsp(this);
}


antlrcpp::Any SPECTREParser::QpspContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitQpsp(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::QpspContext* SPECTREParser::qpsp() {
  QpspContext *_localctx = _tracker.createInstance<QpspContext>(_ctx, getState());
  enterRule(_localctx, 98, SPECTREParser::RuleQpsp);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(941);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 150, _ctx)) {
    case 1: {
      setState(940);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::QPSP || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(943);
    match(SPECTREParser::QPSP);
    setState(945);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(944);
      parameter_list();
    }
    setState(953);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(948); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(947);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(950); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 152, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(952);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- QpssContext ------------------------------------------------------------------

SPECTREParser::QpssContext::QpssContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::QpssContext::QPSS() {
  return getTokens(SPECTREParser::QPSS);
}

tree::TerminalNode* SPECTREParser::QpssContext::QPSS(size_t i) {
  return getToken(SPECTREParser::QPSS, i);
}

tree::TerminalNode* SPECTREParser::QpssContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::QpssContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::QpssContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::QpssContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::QpssContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::QpssContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::QpssContext::getRuleIndex() const {
  return SPECTREParser::RuleQpss;
}

void SPECTREParser::QpssContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterQpss(this);
}

void SPECTREParser::QpssContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitQpss(this);
}


antlrcpp::Any SPECTREParser::QpssContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitQpss(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::QpssContext* SPECTREParser::qpss() {
  QpssContext *_localctx = _tracker.createInstance<QpssContext>(_ctx, getState());
  enterRule(_localctx, 100, SPECTREParser::RuleQpss);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(956);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 154, _ctx)) {
    case 1: {
      setState(955);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::QPSS || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(959);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(958);
      node_list();
    }
    setState(961);
    match(SPECTREParser::QPSS);
    setState(963);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(962);
      parameter_list();
    }
    setState(971);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(966); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(965);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(968); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 157, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(970);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- QpxfContext ------------------------------------------------------------------

SPECTREParser::QpxfContext::QpxfContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::QpxfContext::QPXF() {
  return getTokens(SPECTREParser::QPXF);
}

tree::TerminalNode* SPECTREParser::QpxfContext::QPXF(size_t i) {
  return getToken(SPECTREParser::QPXF, i);
}

tree::TerminalNode* SPECTREParser::QpxfContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::QpxfContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::QpxfContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::QpxfContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::QpxfContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::QpxfContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::QpxfContext::getRuleIndex() const {
  return SPECTREParser::RuleQpxf;
}

void SPECTREParser::QpxfContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterQpxf(this);
}

void SPECTREParser::QpxfContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitQpxf(this);
}


antlrcpp::Any SPECTREParser::QpxfContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitQpxf(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::QpxfContext* SPECTREParser::qpxf() {
  QpxfContext *_localctx = _tracker.createInstance<QpxfContext>(_ctx, getState());
  enterRule(_localctx, 102, SPECTREParser::RuleQpxf);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(974);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 159, _ctx)) {
    case 1: {
      setState(973);
      _la = _input->LA(1);
      if (!(_la == SPECTREParser::QPXF || _la == SPECTREParser::ID)) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      break;
    }

    }
    setState(977);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(976);
      node_list();
    }
    setState(979);
    match(SPECTREParser::QPXF);
    setState(981);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(980);
      parameter_list();
    }
    setState(989);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(984); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(983);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(986); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 162, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(988);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SensContext ------------------------------------------------------------------

SPECTREParser::SensContext::SensContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::SensContext::SENS() {
  return getToken(SPECTREParser::SENS, 0);
}

tree::TerminalNode* SPECTREParser::SensContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Sens_output_variables_listContext* SPECTREParser::SensContext::sens_output_variables_list() {
  return getRuleContext<SPECTREParser::Sens_output_variables_listContext>(0);
}

std::vector<tree::TerminalNode *> SPECTREParser::SensContext::ID() {
  return getTokens(SPECTREParser::ID);
}

tree::TerminalNode* SPECTREParser::SensContext::ID(size_t i) {
  return getToken(SPECTREParser::ID, i);
}

std::vector<SPECTREParser::Sens_design_parameters_listContext *> SPECTREParser::SensContext::sens_design_parameters_list() {
  return getRuleContexts<SPECTREParser::Sens_design_parameters_listContext>();
}

SPECTREParser::Sens_design_parameters_listContext* SPECTREParser::SensContext::sens_design_parameters_list(size_t i) {
  return getRuleContext<SPECTREParser::Sens_design_parameters_listContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::SensContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::SensContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::SensContext::getRuleIndex() const {
  return SPECTREParser::RuleSens;
}

void SPECTREParser::SensContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSens(this);
}

void SPECTREParser::SensContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSens(this);
}


antlrcpp::Any SPECTREParser::SensContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSens(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::SensContext* SPECTREParser::sens() {
  SensContext *_localctx = _tracker.createInstance<SensContext>(_ctx, getState());
  enterRule(_localctx, 104, SPECTREParser::RuleSens);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(991);
    match(SPECTREParser::SENS);
    setState(993);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::OPEN_ROUND) {
      setState(992);
      sens_output_variables_list();
    }
    setState(997);
    _errHandler->sync(this);

    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 165, _ctx)) {
    case 1: {
      setState(995);
      match(SPECTREParser::ID);
      setState(996);
      sens_design_parameters_list();
      break;
    }

    }
    setState(1001);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::ID) {
      setState(999);
      match(SPECTREParser::ID);
      setState(1000);
      sens_design_parameters_list();
    }
    setState(1009);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1004); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1003);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1006); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 167, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1008);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sens_output_variables_listContext ------------------------------------------------------------------

SPECTREParser::Sens_output_variables_listContext::Sens_output_variables_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Sens_output_variables_listContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Sens_output_variables_listContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

std::vector<SPECTREParser::Node_listContext *> SPECTREParser::Sens_output_variables_listContext::node_list() {
  return getRuleContexts<SPECTREParser::Node_listContext>();
}

SPECTREParser::Node_listContext* SPECTREParser::Sens_output_variables_listContext::node_list(size_t i) {
  return getRuleContext<SPECTREParser::Node_listContext>(i);
}


size_t SPECTREParser::Sens_output_variables_listContext::getRuleIndex() const {
  return SPECTREParser::RuleSens_output_variables_list;
}

void SPECTREParser::Sens_output_variables_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSens_output_variables_list(this);
}

void SPECTREParser::Sens_output_variables_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSens_output_variables_list(this);
}


antlrcpp::Any SPECTREParser::Sens_output_variables_listContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSens_output_variables_list(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Sens_output_variables_listContext* SPECTREParser::sens_output_variables_list() {
  Sens_output_variables_listContext *_localctx = _tracker.createInstance<Sens_output_variables_listContext>(_ctx, getState());
  enterRule(_localctx, 106, SPECTREParser::RuleSens_output_variables_list);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1011);
    match(SPECTREParser::OPEN_ROUND);
    setState(1013); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1012);
      node_list();
      setState(1015); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0));
    setState(1017);
    match(SPECTREParser::CLOSE_ROUND);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sens_design_parameters_listContext ------------------------------------------------------------------

SPECTREParser::Sens_design_parameters_listContext::Sens_design_parameters_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Sens_design_parameters_listContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Sens_design_parameters_listContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

std::vector<SPECTREParser::Node_listContext *> SPECTREParser::Sens_design_parameters_listContext::node_list() {
  return getRuleContexts<SPECTREParser::Node_listContext>();
}

SPECTREParser::Node_listContext* SPECTREParser::Sens_design_parameters_listContext::node_list(size_t i) {
  return getRuleContext<SPECTREParser::Node_listContext>(i);
}


size_t SPECTREParser::Sens_design_parameters_listContext::getRuleIndex() const {
  return SPECTREParser::RuleSens_design_parameters_list;
}

void SPECTREParser::Sens_design_parameters_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSens_design_parameters_list(this);
}

void SPECTREParser::Sens_design_parameters_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSens_design_parameters_list(this);
}


antlrcpp::Any SPECTREParser::Sens_design_parameters_listContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSens_design_parameters_list(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Sens_design_parameters_listContext* SPECTREParser::sens_design_parameters_list() {
  Sens_design_parameters_listContext *_localctx = _tracker.createInstance<Sens_design_parameters_listContext>(_ctx, getState());
  enterRule(_localctx, 108, SPECTREParser::RuleSens_design_parameters_list);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1019);
    match(SPECTREParser::OPEN_ROUND);
    setState(1021); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1020);
      node_list();
      setState(1023); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0));
    setState(1025);
    match(SPECTREParser::CLOSE_ROUND);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Sens_analyses_listContext ------------------------------------------------------------------

SPECTREParser::Sens_analyses_listContext::Sens_analyses_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Sens_analyses_listContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Sens_analyses_listContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

std::vector<SPECTREParser::Node_listContext *> SPECTREParser::Sens_analyses_listContext::node_list() {
  return getRuleContexts<SPECTREParser::Node_listContext>();
}

SPECTREParser::Node_listContext* SPECTREParser::Sens_analyses_listContext::node_list(size_t i) {
  return getRuleContext<SPECTREParser::Node_listContext>(i);
}


size_t SPECTREParser::Sens_analyses_listContext::getRuleIndex() const {
  return SPECTREParser::RuleSens_analyses_list;
}

void SPECTREParser::Sens_analyses_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSens_analyses_list(this);
}

void SPECTREParser::Sens_analyses_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSens_analyses_list(this);
}


antlrcpp::Any SPECTREParser::Sens_analyses_listContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSens_analyses_list(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Sens_analyses_listContext* SPECTREParser::sens_analyses_list() {
  Sens_analyses_listContext *_localctx = _tracker.createInstance<Sens_analyses_listContext>(_ctx, getState());
  enterRule(_localctx, 110, SPECTREParser::RuleSens_analyses_list);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1027);
    match(SPECTREParser::OPEN_ROUND);
    setState(1029); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1028);
      node_list();
      setState(1031); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0));
    setState(1033);
    match(SPECTREParser::CLOSE_ROUND);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MontecarloContext ------------------------------------------------------------------

SPECTREParser::MontecarloContext::MontecarloContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Montecarlo_headerContext* SPECTREParser::MontecarloContext::montecarlo_header() {
  return getRuleContext<SPECTREParser::Montecarlo_headerContext>(0);
}

SPECTREParser::Montecarlo_exportContext* SPECTREParser::MontecarloContext::montecarlo_export() {
  return getRuleContext<SPECTREParser::Montecarlo_exportContext>(0);
}

SPECTREParser::Montecarlo_footerContext* SPECTREParser::MontecarloContext::montecarlo_footer() {
  return getRuleContext<SPECTREParser::Montecarlo_footerContext>(0);
}

std::vector<SPECTREParser::Montecarlo_contentContext *> SPECTREParser::MontecarloContext::montecarlo_content() {
  return getRuleContexts<SPECTREParser::Montecarlo_contentContext>();
}

SPECTREParser::Montecarlo_contentContext* SPECTREParser::MontecarloContext::montecarlo_content(size_t i) {
  return getRuleContext<SPECTREParser::Montecarlo_contentContext>(i);
}


size_t SPECTREParser::MontecarloContext::getRuleIndex() const {
  return SPECTREParser::RuleMontecarlo;
}

void SPECTREParser::MontecarloContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMontecarlo(this);
}

void SPECTREParser::MontecarloContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMontecarlo(this);
}


antlrcpp::Any SPECTREParser::MontecarloContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitMontecarlo(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::MontecarloContext* SPECTREParser::montecarlo() {
  MontecarloContext *_localctx = _tracker.createInstance<MontecarloContext>(_ctx, getState());
  enterRule(_localctx, 112, SPECTREParser::RuleMontecarlo);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1035);
    montecarlo_header();
    setState(1037); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1036);
      montecarlo_content();
      setState(1039); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::GLOBAL)
      | (1ULL << SPECTREParser::INCLUDE)
      | (1ULL << SPECTREParser::CPP_INCLUDE)
      | (1ULL << SPECTREParser::AHDL_INCLUDE)
      | (1ULL << SPECTREParser::LIBRARY)
      | (1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SUBCKT)
      | (1ULL << SPECTREParser::INLINE_SUBCKT)
      | (1ULL << SPECTREParser::SIMULATOR)
      | (1ULL << SPECTREParser::MODEL)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0));
    setState(1041);
    montecarlo_export();
    setState(1042);
    montecarlo_footer();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Montecarlo_headerContext ------------------------------------------------------------------

SPECTREParser::Montecarlo_headerContext::Montecarlo_headerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::Montecarlo_headerContext::MONTECARLO() {
  return getTokens(SPECTREParser::MONTECARLO);
}

tree::TerminalNode* SPECTREParser::Montecarlo_headerContext::MONTECARLO(size_t i) {
  return getToken(SPECTREParser::MONTECARLO, i);
}

tree::TerminalNode* SPECTREParser::Montecarlo_headerContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Montecarlo_headerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Montecarlo_headerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Montecarlo_headerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Montecarlo_headerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}

std::vector<SPECTREParser::Parameter_listContext *> SPECTREParser::Montecarlo_headerContext::parameter_list() {
  return getRuleContexts<SPECTREParser::Parameter_listContext>();
}

SPECTREParser::Parameter_listContext* SPECTREParser::Montecarlo_headerContext::parameter_list(size_t i) {
  return getRuleContext<SPECTREParser::Parameter_listContext>(i);
}


size_t SPECTREParser::Montecarlo_headerContext::getRuleIndex() const {
  return SPECTREParser::RuleMontecarlo_header;
}

void SPECTREParser::Montecarlo_headerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMontecarlo_header(this);
}

void SPECTREParser::Montecarlo_headerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMontecarlo_header(this);
}


antlrcpp::Any SPECTREParser::Montecarlo_headerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitMontecarlo_header(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Montecarlo_headerContext* SPECTREParser::montecarlo_header() {
  Montecarlo_headerContext *_localctx = _tracker.createInstance<Montecarlo_headerContext>(_ctx, getState());
  enterRule(_localctx, 114, SPECTREParser::RuleMontecarlo_header);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1044);
    _la = _input->LA(1);
    if (!(_la == SPECTREParser::MONTECARLO || _la == SPECTREParser::ID)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(1045);
    match(SPECTREParser::MONTECARLO);
    setState(1049);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1046);
      match(SPECTREParser::NL);
      setState(1051);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1055);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(1052);
      parameter_list();
      setState(1057);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1058);
    match(SPECTREParser::OPEN_CURLY);
    setState(1065);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1060); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(1059);
          match(SPECTREParser::NL);
          setState(1062); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1064);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Montecarlo_contentContext ------------------------------------------------------------------

SPECTREParser::Montecarlo_contentContext::Montecarlo_contentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Netlist_entityContext* SPECTREParser::Montecarlo_contentContext::netlist_entity() {
  return getRuleContext<SPECTREParser::Netlist_entityContext>(0);
}


size_t SPECTREParser::Montecarlo_contentContext::getRuleIndex() const {
  return SPECTREParser::RuleMontecarlo_content;
}

void SPECTREParser::Montecarlo_contentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMontecarlo_content(this);
}

void SPECTREParser::Montecarlo_contentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMontecarlo_content(this);
}


antlrcpp::Any SPECTREParser::Montecarlo_contentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitMontecarlo_content(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Montecarlo_contentContext* SPECTREParser::montecarlo_content() {
  Montecarlo_contentContext *_localctx = _tracker.createInstance<Montecarlo_contentContext>(_ctx, getState());
  enterRule(_localctx, 116, SPECTREParser::RuleMontecarlo_content);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1067);
    netlist_entity();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Montecarlo_exportContext ------------------------------------------------------------------

SPECTREParser::Montecarlo_exportContext::Montecarlo_exportContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Montecarlo_exportContext::EXPORT() {
  return getToken(SPECTREParser::EXPORT, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::Montecarlo_exportContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::Montecarlo_exportContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Montecarlo_exportContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Montecarlo_exportContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Montecarlo_exportContext::getRuleIndex() const {
  return SPECTREParser::RuleMontecarlo_export;
}

void SPECTREParser::Montecarlo_exportContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMontecarlo_export(this);
}

void SPECTREParser::Montecarlo_exportContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMontecarlo_export(this);
}


antlrcpp::Any SPECTREParser::Montecarlo_exportContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitMontecarlo_export(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Montecarlo_exportContext* SPECTREParser::montecarlo_export() {
  Montecarlo_exportContext *_localctx = _tracker.createInstance<Montecarlo_exportContext>(_ctx, getState());
  enterRule(_localctx, 118, SPECTREParser::RuleMontecarlo_export);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1069);
    match(SPECTREParser::EXPORT);
    setState(1070);
    parameter_list();
    setState(1077);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1072); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(1071);
          match(SPECTREParser::NL);
          setState(1074); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1076);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Montecarlo_footerContext ------------------------------------------------------------------

SPECTREParser::Montecarlo_footerContext::Montecarlo_footerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Montecarlo_footerContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Montecarlo_footerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Montecarlo_footerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Montecarlo_footerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Montecarlo_footerContext::getRuleIndex() const {
  return SPECTREParser::RuleMontecarlo_footer;
}

void SPECTREParser::Montecarlo_footerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMontecarlo_footer(this);
}

void SPECTREParser::Montecarlo_footerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMontecarlo_footer(this);
}


antlrcpp::Any SPECTREParser::Montecarlo_footerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitMontecarlo_footer(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Montecarlo_footerContext* SPECTREParser::montecarlo_footer() {
  Montecarlo_footerContext *_localctx = _tracker.createInstance<Montecarlo_footerContext>(_ctx, getState());
  enterRule(_localctx, 120, SPECTREParser::RuleMontecarlo_footer);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1079);
    match(SPECTREParser::CLOSE_CURLY);
    setState(1086);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1081); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1080);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1083); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 179, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1085);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NoiseContext ------------------------------------------------------------------

SPECTREParser::NoiseContext::NoiseContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::NoiseContext::NOISE() {
  return getTokens(SPECTREParser::NOISE);
}

tree::TerminalNode* SPECTREParser::NoiseContext::NOISE(size_t i) {
  return getToken(SPECTREParser::NOISE, i);
}

tree::TerminalNode* SPECTREParser::NoiseContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::NoiseContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::NoiseContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::NoiseContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

std::vector<tree::TerminalNode *> SPECTREParser::NoiseContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::NoiseContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::NoiseContext::getRuleIndex() const {
  return SPECTREParser::RuleNoise;
}

void SPECTREParser::NoiseContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNoise(this);
}

void SPECTREParser::NoiseContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNoise(this);
}


antlrcpp::Any SPECTREParser::NoiseContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNoise(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::NoiseContext* SPECTREParser::noise() {
  NoiseContext *_localctx = _tracker.createInstance<NoiseContext>(_ctx, getState());
  enterRule(_localctx, 122, SPECTREParser::RuleNoise);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1088);
    _la = _input->LA(1);
    if (!(_la == SPECTREParser::NOISE || _la == SPECTREParser::ID)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(1090);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0)) {
      setState(1089);
      node_list();
    }
    setState(1092);
    match(SPECTREParser::NOISE);
    setState(1094);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(1093);
      parameter_list();
    }
    setState(1102);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1097); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1096);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1099); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 183, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1101);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ChecklimitContext ------------------------------------------------------------------

SPECTREParser::ChecklimitContext::ChecklimitContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::ChecklimitContext::CHECKLIMIT() {
  return getTokens(SPECTREParser::CHECKLIMIT);
}

tree::TerminalNode* SPECTREParser::ChecklimitContext::CHECKLIMIT(size_t i) {
  return getToken(SPECTREParser::CHECKLIMIT, i);
}

tree::TerminalNode* SPECTREParser::ChecklimitContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::ChecklimitContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::ChecklimitContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

std::vector<tree::TerminalNode *> SPECTREParser::ChecklimitContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::ChecklimitContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::ChecklimitContext::getRuleIndex() const {
  return SPECTREParser::RuleChecklimit;
}

void SPECTREParser::ChecklimitContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterChecklimit(this);
}

void SPECTREParser::ChecklimitContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitChecklimit(this);
}


antlrcpp::Any SPECTREParser::ChecklimitContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitChecklimit(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::ChecklimitContext* SPECTREParser::checklimit() {
  ChecklimitContext *_localctx = _tracker.createInstance<ChecklimitContext>(_ctx, getState());
  enterRule(_localctx, 124, SPECTREParser::RuleChecklimit);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1104);
    _la = _input->LA(1);
    if (!(_la == SPECTREParser::CHECKLIMIT || _la == SPECTREParser::ID)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(1105);
    match(SPECTREParser::CHECKLIMIT);
    setState(1107);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(1106);
      parameter_list();
    }
    setState(1115);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1110); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1109);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1112); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 186, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1114);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- GlobalContext ------------------------------------------------------------------

SPECTREParser::GlobalContext::GlobalContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::GlobalContext::GLOBAL() {
  return getToken(SPECTREParser::GLOBAL, 0);
}

SPECTREParser::Node_listContext* SPECTREParser::GlobalContext::node_list() {
  return getRuleContext<SPECTREParser::Node_listContext>(0);
}

tree::TerminalNode* SPECTREParser::GlobalContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::GlobalContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::GlobalContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::GlobalContext::getRuleIndex() const {
  return SPECTREParser::RuleGlobal;
}

void SPECTREParser::GlobalContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterGlobal(this);
}

void SPECTREParser::GlobalContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitGlobal(this);
}


antlrcpp::Any SPECTREParser::GlobalContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitGlobal(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::GlobalContext* SPECTREParser::global() {
  GlobalContext *_localctx = _tracker.createInstance<GlobalContext>(_ctx, getState());
  enterRule(_localctx, 126, SPECTREParser::RuleGlobal);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1117);
    match(SPECTREParser::GLOBAL);
    setState(1118);
    node_list();
    setState(1125);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1120); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1119);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1122); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 188, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1124);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ModelContext ------------------------------------------------------------------

SPECTREParser::ModelContext::ModelContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::ModelContext::MODEL() {
  return getToken(SPECTREParser::MODEL, 0);
}

SPECTREParser::Model_nameContext* SPECTREParser::ModelContext::model_name() {
  return getRuleContext<SPECTREParser::Model_nameContext>(0);
}

SPECTREParser::Model_masterContext* SPECTREParser::ModelContext::model_master() {
  return getRuleContext<SPECTREParser::Model_masterContext>(0);
}

tree::TerminalNode* SPECTREParser::ModelContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<SPECTREParser::Parameter_assignContext *> SPECTREParser::ModelContext::parameter_assign() {
  return getRuleContexts<SPECTREParser::Parameter_assignContext>();
}

SPECTREParser::Parameter_assignContext* SPECTREParser::ModelContext::parameter_assign(size_t i) {
  return getRuleContext<SPECTREParser::Parameter_assignContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::ModelContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::ModelContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::ModelContext::getRuleIndex() const {
  return SPECTREParser::RuleModel;
}

void SPECTREParser::ModelContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterModel(this);
}

void SPECTREParser::ModelContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitModel(this);
}


antlrcpp::Any SPECTREParser::ModelContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitModel(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::ModelContext* SPECTREParser::model() {
  ModelContext *_localctx = _tracker.createInstance<ModelContext>(_ctx, getState());
  enterRule(_localctx, 128, SPECTREParser::RuleModel);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1127);
    match(SPECTREParser::MODEL);
    setState(1128);
    model_name();
    setState(1129);
    model_master();
    setState(1133);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(1130);
      parameter_assign();
      setState(1135);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1142);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1137); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1136);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1139); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 191, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1141);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Model_nameContext ------------------------------------------------------------------

SPECTREParser::Model_nameContext::Model_nameContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Model_nameContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}


size_t SPECTREParser::Model_nameContext::getRuleIndex() const {
  return SPECTREParser::RuleModel_name;
}

void SPECTREParser::Model_nameContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterModel_name(this);
}

void SPECTREParser::Model_nameContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitModel_name(this);
}


antlrcpp::Any SPECTREParser::Model_nameContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitModel_name(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Model_nameContext* SPECTREParser::model_name() {
  Model_nameContext *_localctx = _tracker.createInstance<Model_nameContext>(_ctx, getState());
  enterRule(_localctx, 130, SPECTREParser::RuleModel_name);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1144);
    match(SPECTREParser::ID);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Model_masterContext ------------------------------------------------------------------

SPECTREParser::Model_masterContext::Model_masterContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Model_masterContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

SPECTREParser::Component_typeContext* SPECTREParser::Model_masterContext::component_type() {
  return getRuleContext<SPECTREParser::Component_typeContext>(0);
}


size_t SPECTREParser::Model_masterContext::getRuleIndex() const {
  return SPECTREParser::RuleModel_master;
}

void SPECTREParser::Model_masterContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterModel_master(this);
}

void SPECTREParser::Model_masterContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitModel_master(this);
}


antlrcpp::Any SPECTREParser::Model_masterContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitModel_master(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Model_masterContext* SPECTREParser::model_master() {
  Model_masterContext *_localctx = _tracker.createInstance<Model_masterContext>(_ctx, getState());
  enterRule(_localctx, 132, SPECTREParser::RuleModel_master);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1148);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::ID: {
        enterOuterAlt(_localctx, 1);
        setState(1146);
        match(SPECTREParser::ID);
        break;
      }

      case SPECTREParser::A2D:
      case SPECTREParser::B3SOIPD:
      case SPECTREParser::BJT:
      case SPECTREParser::BJT301:
      case SPECTREParser::BJT500:
      case SPECTREParser::BJT503:
      case SPECTREParser::BJT504:
      case SPECTREParser::BJT504T:
      case SPECTREParser::BSIM1:
      case SPECTREParser::BSIM2:
      case SPECTREParser::BSIM3:
      case SPECTREParser::BSIM3V3:
      case SPECTREParser::BSIM4:
      case SPECTREParser::BSIMSOI:
      case SPECTREParser::BTASOI:
      case SPECTREParser::CAPACITOR:
      case SPECTREParser::CCCS:
      case SPECTREParser::CCVS:
      case SPECTREParser::CKTROM:
      case SPECTREParser::CORE:
      case SPECTREParser::D2A:
      case SPECTREParser::DELAY:
      case SPECTREParser::DIO500:
      case SPECTREParser::DIODE:
      case SPECTREParser::EKV:
      case SPECTREParser::FOURIER:
      case SPECTREParser::GAAS:
      case SPECTREParser::HBT:
      case SPECTREParser::HISIM:
      case SPECTREParser::HVMOS:
      case SPECTREParser::INDUCTOR:
      case SPECTREParser::INTCAP:
      case SPECTREParser::IPROBE:
      case SPECTREParser::ISOURCE:
      case SPECTREParser::JFET:
      case SPECTREParser::JUNCAP:
      case SPECTREParser::MISNAN:
      case SPECTREParser::MOS11011:
      case SPECTREParser::MOS11010:
      case SPECTREParser::MOS3002:
      case SPECTREParser::MOS3100:
      case SPECTREParser::MOS1000:
      case SPECTREParser::MOS1100:
      case SPECTREParser::MUTUAL_INDUCTOR:
      case SPECTREParser::MSLINE:
      case SPECTREParser::MTLINE:
      case SPECTREParser::MOS705:
      case SPECTREParser::MOS902:
      case SPECTREParser::MOS903:
      case SPECTREParser::MOS30:
      case SPECTREParser::MOS40:
      case SPECTREParser::MOS15:
      case SPECTREParser::MOS0:
      case SPECTREParser::MOS1:
      case SPECTREParser::MOS2:
      case SPECTREParser::MOS3:
      case SPECTREParser::NODCAP:
      case SPECTREParser::NODE:
      case SPECTREParser::NPORT:
      case SPECTREParser::PARAMTEST:
      case SPECTREParser::PCCCS:
      case SPECTREParser::PCCVS:
      case SPECTREParser::PHY_RES:
      case SPECTREParser::PORT:
      case SPECTREParser::PSITFT:
      case SPECTREParser::PVCCS:
      case SPECTREParser::PVCVS:
      case SPECTREParser::QUANTITY:
      case SPECTREParser::RDIFF:
      case SPECTREParser::RELAY:
      case SPECTREParser::RESISTOR:
      case SPECTREParser::SCCCS:
      case SPECTREParser::SCCVS:
      case SPECTREParser::SVCCS:
      case SPECTREParser::SVCVS:
      case SPECTREParser::SWITCH:
      case SPECTREParser::TLINE:
      case SPECTREParser::TOM2:
      case SPECTREParser::TOM3:
      case SPECTREParser::TRANSFORMER:
      case SPECTREParser::VBIC:
      case SPECTREParser::VCCS:
      case SPECTREParser::VCVS:
      case SPECTREParser::VSOURCE:
      case SPECTREParser::WINDING:
      case SPECTREParser::ZCCCS:
      case SPECTREParser::ZCCVS:
      case SPECTREParser::ZVCCS:
      case SPECTREParser::ZVCVS:
      case SPECTREParser::BSOURCE: {
        enterOuterAlt(_localctx, 2);
        setState(1147);
        component_type();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ControlContext ------------------------------------------------------------------

SPECTREParser::ControlContext::ControlContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::AlterContext* SPECTREParser::ControlContext::alter() {
  return getRuleContext<SPECTREParser::AlterContext>(0);
}

SPECTREParser::AltergroupContext* SPECTREParser::ControlContext::altergroup() {
  return getRuleContext<SPECTREParser::AltergroupContext>(0);
}

SPECTREParser::Assert_statementContext* SPECTREParser::ControlContext::assert_statement() {
  return getRuleContext<SPECTREParser::Assert_statementContext>(0);
}

SPECTREParser::Check_statementContext* SPECTREParser::ControlContext::check_statement() {
  return getRuleContext<SPECTREParser::Check_statementContext>(0);
}

SPECTREParser::SaveContext* SPECTREParser::ControlContext::save() {
  return getRuleContext<SPECTREParser::SaveContext>(0);
}

SPECTREParser::OptionContext* SPECTREParser::ControlContext::option() {
  return getRuleContext<SPECTREParser::OptionContext>(0);
}

SPECTREParser::SetContext* SPECTREParser::ControlContext::set() {
  return getRuleContext<SPECTREParser::SetContext>(0);
}

SPECTREParser::ShellContext* SPECTREParser::ControlContext::shell() {
  return getRuleContext<SPECTREParser::ShellContext>(0);
}

SPECTREParser::InfoContext* SPECTREParser::ControlContext::info() {
  return getRuleContext<SPECTREParser::InfoContext>(0);
}

SPECTREParser::NodesetContext* SPECTREParser::ControlContext::nodeset() {
  return getRuleContext<SPECTREParser::NodesetContext>(0);
}

SPECTREParser::IcContext* SPECTREParser::ControlContext::ic() {
  return getRuleContext<SPECTREParser::IcContext>(0);
}


size_t SPECTREParser::ControlContext::getRuleIndex() const {
  return SPECTREParser::RuleControl;
}

void SPECTREParser::ControlContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterControl(this);
}

void SPECTREParser::ControlContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitControl(this);
}


antlrcpp::Any SPECTREParser::ControlContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitControl(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::ControlContext* SPECTREParser::control() {
  ControlContext *_localctx = _tracker.createInstance<ControlContext>(_ctx, getState());
  enterRule(_localctx, 134, SPECTREParser::RuleControl);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1161);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 194, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1150);
      alter();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1151);
      altergroup();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(1152);
      assert_statement();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(1153);
      check_statement();
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(1154);
      save();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(1155);
      option();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(1156);
      set();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(1157);
      shell();
      break;
    }

    case 9: {
      enterOuterAlt(_localctx, 9);
      setState(1158);
      info();
      break;
    }

    case 10: {
      enterOuterAlt(_localctx, 10);
      setState(1159);
      nodeset();
      break;
    }

    case 11: {
      enterOuterAlt(_localctx, 11);
      setState(1160);
      ic();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AlterContext ------------------------------------------------------------------

SPECTREParser::AlterContext::AlterContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::AlterContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::AlterContext::ALTER() {
  return getToken(SPECTREParser::ALTER, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::AlterContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::AlterContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::AlterContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::AlterContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::AlterContext::getRuleIndex() const {
  return SPECTREParser::RuleAlter;
}

void SPECTREParser::AlterContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAlter(this);
}

void SPECTREParser::AlterContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAlter(this);
}


antlrcpp::Any SPECTREParser::AlterContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAlter(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::AlterContext* SPECTREParser::alter() {
  AlterContext *_localctx = _tracker.createInstance<AlterContext>(_ctx, getState());
  enterRule(_localctx, 136, SPECTREParser::RuleAlter);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1184);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 199, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1163);
      match(SPECTREParser::ID);
      setState(1164);
      match(SPECTREParser::ALTER);
      setState(1165);
      parameter_list();
      setState(1172);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1167); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1166);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1169); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 195, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1171);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1174);
      match(SPECTREParser::ID);
      setState(1175);
      match(SPECTREParser::ALTER);
      setState(1182);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1177); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1176);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1179); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 197, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1181);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- AltergroupContext ------------------------------------------------------------------

SPECTREParser::AltergroupContext::AltergroupContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Altergroup_headerContext* SPECTREParser::AltergroupContext::altergroup_header() {
  return getRuleContext<SPECTREParser::Altergroup_headerContext>(0);
}

SPECTREParser::Global_declarationsContext* SPECTREParser::AltergroupContext::global_declarations() {
  return getRuleContext<SPECTREParser::Global_declarationsContext>(0);
}

SPECTREParser::Altergroup_footerContext* SPECTREParser::AltergroupContext::altergroup_footer() {
  return getRuleContext<SPECTREParser::Altergroup_footerContext>(0);
}

std::vector<SPECTREParser::Altergroup_contentContext *> SPECTREParser::AltergroupContext::altergroup_content() {
  return getRuleContexts<SPECTREParser::Altergroup_contentContext>();
}

SPECTREParser::Altergroup_contentContext* SPECTREParser::AltergroupContext::altergroup_content(size_t i) {
  return getRuleContext<SPECTREParser::Altergroup_contentContext>(i);
}


size_t SPECTREParser::AltergroupContext::getRuleIndex() const {
  return SPECTREParser::RuleAltergroup;
}

void SPECTREParser::AltergroupContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAltergroup(this);
}

void SPECTREParser::AltergroupContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAltergroup(this);
}


antlrcpp::Any SPECTREParser::AltergroupContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAltergroup(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::AltergroupContext* SPECTREParser::altergroup() {
  AltergroupContext *_localctx = _tracker.createInstance<AltergroupContext>(_ctx, getState());
  enterRule(_localctx, 138, SPECTREParser::RuleAltergroup);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1186);
    altergroup_header();
    setState(1187);
    global_declarations();
    setState(1189); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1188);
      altergroup_content();
      setState(1191); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::GLOBAL)
      | (1ULL << SPECTREParser::INCLUDE)
      | (1ULL << SPECTREParser::CPP_INCLUDE)
      | (1ULL << SPECTREParser::AHDL_INCLUDE)
      | (1ULL << SPECTREParser::LIBRARY)
      | (1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SUBCKT)
      | (1ULL << SPECTREParser::INLINE_SUBCKT)
      | (1ULL << SPECTREParser::SIMULATOR)
      | (1ULL << SPECTREParser::MODEL)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0));
    setState(1193);
    altergroup_footer();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Altergroup_headerContext ------------------------------------------------------------------

SPECTREParser::Altergroup_headerContext::Altergroup_headerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Altergroup_headerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Altergroup_headerContext::ALTERGROUP() {
  return getToken(SPECTREParser::ALTERGROUP, 0);
}

tree::TerminalNode* SPECTREParser::Altergroup_headerContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Altergroup_headerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Altergroup_headerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Altergroup_headerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Altergroup_headerContext::getRuleIndex() const {
  return SPECTREParser::RuleAltergroup_header;
}

void SPECTREParser::Altergroup_headerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAltergroup_header(this);
}

void SPECTREParser::Altergroup_headerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAltergroup_header(this);
}


antlrcpp::Any SPECTREParser::Altergroup_headerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAltergroup_header(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Altergroup_headerContext* SPECTREParser::altergroup_header() {
  Altergroup_headerContext *_localctx = _tracker.createInstance<Altergroup_headerContext>(_ctx, getState());
  enterRule(_localctx, 140, SPECTREParser::RuleAltergroup_header);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1195);
    match(SPECTREParser::ID);
    setState(1196);
    match(SPECTREParser::ALTERGROUP);
    setState(1200);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1197);
      match(SPECTREParser::NL);
      setState(1202);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1203);
    match(SPECTREParser::OPEN_CURLY);
    setState(1210);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1205); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(1204);
          match(SPECTREParser::NL);
          setState(1207); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1209);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Altergroup_contentContext ------------------------------------------------------------------

SPECTREParser::Altergroup_contentContext::Altergroup_contentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Netlist_entityContext* SPECTREParser::Altergroup_contentContext::netlist_entity() {
  return getRuleContext<SPECTREParser::Netlist_entityContext>(0);
}


size_t SPECTREParser::Altergroup_contentContext::getRuleIndex() const {
  return SPECTREParser::RuleAltergroup_content;
}

void SPECTREParser::Altergroup_contentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAltergroup_content(this);
}

void SPECTREParser::Altergroup_contentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAltergroup_content(this);
}


antlrcpp::Any SPECTREParser::Altergroup_contentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAltergroup_content(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Altergroup_contentContext* SPECTREParser::altergroup_content() {
  Altergroup_contentContext *_localctx = _tracker.createInstance<Altergroup_contentContext>(_ctx, getState());
  enterRule(_localctx, 142, SPECTREParser::RuleAltergroup_content);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1212);
    netlist_entity();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Altergroup_footerContext ------------------------------------------------------------------

SPECTREParser::Altergroup_footerContext::Altergroup_footerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Altergroup_footerContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Altergroup_footerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Altergroup_footerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Altergroup_footerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Altergroup_footerContext::getRuleIndex() const {
  return SPECTREParser::RuleAltergroup_footer;
}

void SPECTREParser::Altergroup_footerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAltergroup_footer(this);
}

void SPECTREParser::Altergroup_footerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAltergroup_footer(this);
}


antlrcpp::Any SPECTREParser::Altergroup_footerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAltergroup_footer(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Altergroup_footerContext* SPECTREParser::altergroup_footer() {
  Altergroup_footerContext *_localctx = _tracker.createInstance<Altergroup_footerContext>(_ctx, getState());
  enterRule(_localctx, 144, SPECTREParser::RuleAltergroup_footer);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1214);
    match(SPECTREParser::CLOSE_CURLY);
    setState(1221);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1216); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1215);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1218); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 204, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1220);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Assert_statementContext ------------------------------------------------------------------

SPECTREParser::Assert_statementContext::Assert_statementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Assert_statementContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Assert_statementContext::ASSERT() {
  return getToken(SPECTREParser::ASSERT, 0);
}

SPECTREParser::Parameter_assignContext* SPECTREParser::Assert_statementContext::parameter_assign() {
  return getRuleContext<SPECTREParser::Parameter_assignContext>(0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::Assert_statementContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::Assert_statementContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Assert_statementContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Assert_statementContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Assert_statementContext::getRuleIndex() const {
  return SPECTREParser::RuleAssert_statement;
}

void SPECTREParser::Assert_statementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAssert_statement(this);
}

void SPECTREParser::Assert_statementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAssert_statement(this);
}


antlrcpp::Any SPECTREParser::Assert_statementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAssert_statement(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Assert_statementContext* SPECTREParser::assert_statement() {
  Assert_statementContext *_localctx = _tracker.createInstance<Assert_statementContext>(_ctx, getState());
  enterRule(_localctx, 146, SPECTREParser::RuleAssert_statement);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1246);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 210, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1223);
      match(SPECTREParser::ID);
      setState(1224);
      match(SPECTREParser::ASSERT);
      setState(1225);
      parameter_assign();
      setState(1226);
      parameter_list();
      setState(1233);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1228); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1227);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1230); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 206, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1232);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1235);
      match(SPECTREParser::ID);
      setState(1236);
      match(SPECTREParser::ASSERT);
      setState(1237);
      parameter_assign();
      setState(1244);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1239); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1238);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1241); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 208, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1243);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Check_statementContext ------------------------------------------------------------------

SPECTREParser::Check_statementContext::Check_statementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Check_statementContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Check_statementContext::CHECK() {
  return getToken(SPECTREParser::CHECK, 0);
}

SPECTREParser::Parameter_assignContext* SPECTREParser::Check_statementContext::parameter_assign() {
  return getRuleContext<SPECTREParser::Parameter_assignContext>(0);
}

tree::TerminalNode* SPECTREParser::Check_statementContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Check_statementContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Check_statementContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Check_statementContext::getRuleIndex() const {
  return SPECTREParser::RuleCheck_statement;
}

void SPECTREParser::Check_statementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCheck_statement(this);
}

void SPECTREParser::Check_statementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCheck_statement(this);
}


antlrcpp::Any SPECTREParser::Check_statementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitCheck_statement(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Check_statementContext* SPECTREParser::check_statement() {
  Check_statementContext *_localctx = _tracker.createInstance<Check_statementContext>(_ctx, getState());
  enterRule(_localctx, 148, SPECTREParser::RuleCheck_statement);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1248);
    match(SPECTREParser::ID);
    setState(1249);
    match(SPECTREParser::CHECK);
    setState(1250);
    parameter_assign();
    setState(1257);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1252); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1251);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1254); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 211, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1256);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SaveContext ------------------------------------------------------------------

SPECTREParser::SaveContext::SaveContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::SaveContext::SAVE() {
  return getToken(SPECTREParser::SAVE, 0);
}

tree::TerminalNode* SPECTREParser::SaveContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::SaveContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::SaveContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::SaveContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::SaveContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::SaveContext::getRuleIndex() const {
  return SPECTREParser::RuleSave;
}

void SPECTREParser::SaveContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSave(this);
}

void SPECTREParser::SaveContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSave(this);
}


antlrcpp::Any SPECTREParser::SaveContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSave(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::SaveContext* SPECTREParser::save() {
  SaveContext *_localctx = _tracker.createInstance<SaveContext>(_ctx, getState());
  enterRule(_localctx, 150, SPECTREParser::RuleSave);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1280);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 217, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1259);
      match(SPECTREParser::SAVE);
      setState(1260);
      match(SPECTREParser::ID);
      setState(1261);
      parameter_list();
      setState(1268);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1263); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1262);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1265); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 213, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1267);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1270);
      match(SPECTREParser::SAVE);
      setState(1271);
      match(SPECTREParser::ID);
      setState(1278);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1273); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1272);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1275); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 215, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1277);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- OptionContext ------------------------------------------------------------------

SPECTREParser::OptionContext::OptionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::OptionContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::OptionContext::OPTIONS() {
  return getToken(SPECTREParser::OPTIONS, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::OptionContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::OptionContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::OptionContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::OptionContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::OptionContext::getRuleIndex() const {
  return SPECTREParser::RuleOption;
}

void SPECTREParser::OptionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterOption(this);
}

void SPECTREParser::OptionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitOption(this);
}


antlrcpp::Any SPECTREParser::OptionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitOption(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::OptionContext* SPECTREParser::option() {
  OptionContext *_localctx = _tracker.createInstance<OptionContext>(_ctx, getState());
  enterRule(_localctx, 152, SPECTREParser::RuleOption);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1303);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 222, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1282);
      match(SPECTREParser::ID);
      setState(1283);
      match(SPECTREParser::OPTIONS);
      setState(1284);
      parameter_list();
      setState(1291);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1286); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1285);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1288); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 218, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1290);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1293);
      match(SPECTREParser::ID);
      setState(1294);
      match(SPECTREParser::OPTIONS);
      setState(1301);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1296); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1295);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1298); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 220, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1300);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- SetContext ------------------------------------------------------------------

SPECTREParser::SetContext::SetContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::SetContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::SetContext::SET() {
  return getToken(SPECTREParser::SET, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::SetContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::SetContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::SetContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::SetContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::SetContext::getRuleIndex() const {
  return SPECTREParser::RuleSet;
}

void SPECTREParser::SetContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterSet(this);
}

void SPECTREParser::SetContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitSet(this);
}


antlrcpp::Any SPECTREParser::SetContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitSet(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::SetContext* SPECTREParser::set() {
  SetContext *_localctx = _tracker.createInstance<SetContext>(_ctx, getState());
  enterRule(_localctx, 154, SPECTREParser::RuleSet);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1326);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 227, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1305);
      match(SPECTREParser::ID);
      setState(1306);
      match(SPECTREParser::SET);
      setState(1307);
      parameter_list();
      setState(1314);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1309); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1308);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1311); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 223, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1313);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1316);
      match(SPECTREParser::ID);
      setState(1317);
      match(SPECTREParser::SET);
      setState(1324);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1319); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1318);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1321); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 225, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1323);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ShellContext ------------------------------------------------------------------

SPECTREParser::ShellContext::ShellContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::ShellContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::ShellContext::SHELL() {
  return getToken(SPECTREParser::SHELL, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::ShellContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::ShellContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::ShellContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::ShellContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::ShellContext::getRuleIndex() const {
  return SPECTREParser::RuleShell;
}

void SPECTREParser::ShellContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterShell(this);
}

void SPECTREParser::ShellContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitShell(this);
}


antlrcpp::Any SPECTREParser::ShellContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitShell(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::ShellContext* SPECTREParser::shell() {
  ShellContext *_localctx = _tracker.createInstance<ShellContext>(_ctx, getState());
  enterRule(_localctx, 156, SPECTREParser::RuleShell);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1349);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 232, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1328);
      match(SPECTREParser::ID);
      setState(1329);
      match(SPECTREParser::SHELL);
      setState(1330);
      parameter_list();
      setState(1337);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1332); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1331);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1334); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 228, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1336);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1339);
      match(SPECTREParser::ID);
      setState(1340);
      match(SPECTREParser::SHELL);
      setState(1347);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1342); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1341);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1344); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 230, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1346);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- InfoContext ------------------------------------------------------------------

SPECTREParser::InfoContext::InfoContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::InfoContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::InfoContext::INFO() {
  return getToken(SPECTREParser::INFO, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::InfoContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::InfoContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::InfoContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::InfoContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::InfoContext::getRuleIndex() const {
  return SPECTREParser::RuleInfo;
}

void SPECTREParser::InfoContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterInfo(this);
}

void SPECTREParser::InfoContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitInfo(this);
}


antlrcpp::Any SPECTREParser::InfoContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitInfo(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::InfoContext* SPECTREParser::info() {
  InfoContext *_localctx = _tracker.createInstance<InfoContext>(_ctx, getState());
  enterRule(_localctx, 158, SPECTREParser::RuleInfo);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1372);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 237, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1351);
      match(SPECTREParser::ID);
      setState(1352);
      match(SPECTREParser::INFO);
      setState(1353);
      parameter_list();
      setState(1360);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1355); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1354);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1357); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 233, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1359);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1362);
      match(SPECTREParser::ID);
      setState(1363);
      match(SPECTREParser::INFO);
      setState(1370);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1365); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1364);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1367); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 235, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1369);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NodesetContext ------------------------------------------------------------------

SPECTREParser::NodesetContext::NodesetContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::NodesetContext::NODESET() {
  return getToken(SPECTREParser::NODESET, 0);
}

tree::TerminalNode* SPECTREParser::NodesetContext::EQUAL() {
  return getToken(SPECTREParser::EQUAL, 0);
}

SPECTREParser::ExpressionContext* SPECTREParser::NodesetContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

tree::TerminalNode* SPECTREParser::NodesetContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

SPECTREParser::Parameter_accessContext* SPECTREParser::NodesetContext::parameter_access() {
  return getRuleContext<SPECTREParser::Parameter_accessContext>(0);
}

std::vector<tree::TerminalNode *> SPECTREParser::NodesetContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::NodesetContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::NodesetContext::getRuleIndex() const {
  return SPECTREParser::RuleNodeset;
}

void SPECTREParser::NodesetContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNodeset(this);
}

void SPECTREParser::NodesetContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNodeset(this);
}


antlrcpp::Any SPECTREParser::NodesetContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNodeset(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::NodesetContext* SPECTREParser::nodeset() {
  NodesetContext *_localctx = _tracker.createInstance<NodesetContext>(_ctx, getState());
  enterRule(_localctx, 160, SPECTREParser::RuleNodeset);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1374);
    match(SPECTREParser::NODESET);
    setState(1376);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::COLON) {
      setState(1375);
      parameter_access();
    }
    setState(1378);
    match(SPECTREParser::EQUAL);
    setState(1379);
    expression(0);
    setState(1386);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1381); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1380);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1383); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 239, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1385);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- IcContext ------------------------------------------------------------------

SPECTREParser::IcContext::IcContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::IcContext::IC() {
  return getToken(SPECTREParser::IC, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::IcContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::IcContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::IcContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::IcContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::IcContext::getRuleIndex() const {
  return SPECTREParser::RuleIc;
}

void SPECTREParser::IcContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterIc(this);
}

void SPECTREParser::IcContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitIc(this);
}


antlrcpp::Any SPECTREParser::IcContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitIc(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::IcContext* SPECTREParser::ic() {
  IcContext *_localctx = _tracker.createInstance<IcContext>(_ctx, getState());
  enterRule(_localctx, 162, SPECTREParser::RuleIc);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1407);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 245, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1388);
      match(SPECTREParser::IC);
      setState(1389);
      parameter_list();
      setState(1396);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1391); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1390);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1393); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 241, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1395);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1398);
      match(SPECTREParser::IC);
      setState(1405);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1400); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1399);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1402); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 243, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1404);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- StatisticsContext ------------------------------------------------------------------

SPECTREParser::StatisticsContext::StatisticsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Statistics_headerContext* SPECTREParser::StatisticsContext::statistics_header() {
  return getRuleContext<SPECTREParser::Statistics_headerContext>(0);
}

SPECTREParser::Statistics_footerContext* SPECTREParser::StatisticsContext::statistics_footer() {
  return getRuleContext<SPECTREParser::Statistics_footerContext>(0);
}

std::vector<SPECTREParser::Statistics_contentContext *> SPECTREParser::StatisticsContext::statistics_content() {
  return getRuleContexts<SPECTREParser::Statistics_contentContext>();
}

SPECTREParser::Statistics_contentContext* SPECTREParser::StatisticsContext::statistics_content(size_t i) {
  return getRuleContext<SPECTREParser::Statistics_contentContext>(i);
}


size_t SPECTREParser::StatisticsContext::getRuleIndex() const {
  return SPECTREParser::RuleStatistics;
}

void SPECTREParser::StatisticsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatistics(this);
}

void SPECTREParser::StatisticsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatistics(this);
}


antlrcpp::Any SPECTREParser::StatisticsContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitStatistics(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::StatisticsContext* SPECTREParser::statistics() {
  StatisticsContext *_localctx = _tracker.createInstance<StatisticsContext>(_ctx, getState());
  enterRule(_localctx, 164, SPECTREParser::RuleStatistics);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1409);
    statistics_header();
    setState(1411); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1410);
      statistics_content();
      setState(1413); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY))) != 0));
    setState(1415);
    statistics_footer();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Statistics_headerContext ------------------------------------------------------------------

SPECTREParser::Statistics_headerContext::Statistics_headerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Statistics_headerContext::STATISTICS() {
  return getToken(SPECTREParser::STATISTICS, 0);
}

tree::TerminalNode* SPECTREParser::Statistics_headerContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Statistics_headerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Statistics_headerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Statistics_headerContext::getRuleIndex() const {
  return SPECTREParser::RuleStatistics_header;
}

void SPECTREParser::Statistics_headerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatistics_header(this);
}

void SPECTREParser::Statistics_headerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatistics_header(this);
}


antlrcpp::Any SPECTREParser::Statistics_headerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitStatistics_header(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Statistics_headerContext* SPECTREParser::statistics_header() {
  Statistics_headerContext *_localctx = _tracker.createInstance<Statistics_headerContext>(_ctx, getState());
  enterRule(_localctx, 166, SPECTREParser::RuleStatistics_header);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1417);
    match(SPECTREParser::STATISTICS);
    setState(1421);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1418);
      match(SPECTREParser::NL);
      setState(1423);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1424);
    match(SPECTREParser::OPEN_CURLY);
    setState(1428);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1425);
      match(SPECTREParser::NL);
      setState(1430);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Statistics_contentContext ------------------------------------------------------------------

SPECTREParser::Statistics_contentContext::Statistics_contentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::ProcessContext* SPECTREParser::Statistics_contentContext::process() {
  return getRuleContext<SPECTREParser::ProcessContext>(0);
}

SPECTREParser::MismatchContext* SPECTREParser::Statistics_contentContext::mismatch() {
  return getRuleContext<SPECTREParser::MismatchContext>(0);
}

SPECTREParser::VaryContext* SPECTREParser::Statistics_contentContext::vary() {
  return getRuleContext<SPECTREParser::VaryContext>(0);
}

SPECTREParser::CorrelateContext* SPECTREParser::Statistics_contentContext::correlate() {
  return getRuleContext<SPECTREParser::CorrelateContext>(0);
}

SPECTREParser::TruncateContext* SPECTREParser::Statistics_contentContext::truncate() {
  return getRuleContext<SPECTREParser::TruncateContext>(0);
}


size_t SPECTREParser::Statistics_contentContext::getRuleIndex() const {
  return SPECTREParser::RuleStatistics_content;
}

void SPECTREParser::Statistics_contentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatistics_content(this);
}

void SPECTREParser::Statistics_contentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatistics_content(this);
}


antlrcpp::Any SPECTREParser::Statistics_contentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitStatistics_content(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Statistics_contentContext* SPECTREParser::statistics_content() {
  Statistics_contentContext *_localctx = _tracker.createInstance<Statistics_contentContext>(_ctx, getState());
  enterRule(_localctx, 168, SPECTREParser::RuleStatistics_content);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1436);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::PROCESS: {
        enterOuterAlt(_localctx, 1);
        setState(1431);
        process();
        break;
      }

      case SPECTREParser::MISMATCH: {
        enterOuterAlt(_localctx, 2);
        setState(1432);
        mismatch();
        break;
      }

      case SPECTREParser::VARY: {
        enterOuterAlt(_localctx, 3);
        setState(1433);
        vary();
        break;
      }

      case SPECTREParser::CORRELATE: {
        enterOuterAlt(_localctx, 4);
        setState(1434);
        correlate();
        break;
      }

      case SPECTREParser::TRUNCATE: {
        enterOuterAlt(_localctx, 5);
        setState(1435);
        truncate();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Statistics_footerContext ------------------------------------------------------------------

SPECTREParser::Statistics_footerContext::Statistics_footerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Statistics_footerContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Statistics_footerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Statistics_footerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Statistics_footerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Statistics_footerContext::getRuleIndex() const {
  return SPECTREParser::RuleStatistics_footer;
}

void SPECTREParser::Statistics_footerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterStatistics_footer(this);
}

void SPECTREParser::Statistics_footerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitStatistics_footer(this);
}


antlrcpp::Any SPECTREParser::Statistics_footerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitStatistics_footer(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Statistics_footerContext* SPECTREParser::statistics_footer() {
  Statistics_footerContext *_localctx = _tracker.createInstance<Statistics_footerContext>(_ctx, getState());
  enterRule(_localctx, 170, SPECTREParser::RuleStatistics_footer);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1438);
    match(SPECTREParser::CLOSE_CURLY);
    setState(1445);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1440); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1439);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1442); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 250, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1444);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ProcessContext ------------------------------------------------------------------

SPECTREParser::ProcessContext::ProcessContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::ProcessContext::PROCESS() {
  return getToken(SPECTREParser::PROCESS, 0);
}

tree::TerminalNode* SPECTREParser::ProcessContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::ProcessContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::ProcessContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::ProcessContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::ProcessContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}

std::vector<SPECTREParser::Statistics_contentContext *> SPECTREParser::ProcessContext::statistics_content() {
  return getRuleContexts<SPECTREParser::Statistics_contentContext>();
}

SPECTREParser::Statistics_contentContext* SPECTREParser::ProcessContext::statistics_content(size_t i) {
  return getRuleContext<SPECTREParser::Statistics_contentContext>(i);
}


size_t SPECTREParser::ProcessContext::getRuleIndex() const {
  return SPECTREParser::RuleProcess;
}

void SPECTREParser::ProcessContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterProcess(this);
}

void SPECTREParser::ProcessContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitProcess(this);
}


antlrcpp::Any SPECTREParser::ProcessContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitProcess(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::ProcessContext* SPECTREParser::process() {
  ProcessContext *_localctx = _tracker.createInstance<ProcessContext>(_ctx, getState());
  enterRule(_localctx, 172, SPECTREParser::RuleProcess);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1447);
    match(SPECTREParser::PROCESS);
    setState(1451);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1448);
      match(SPECTREParser::NL);
      setState(1453);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1454);
    match(SPECTREParser::OPEN_CURLY);
    setState(1458);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1455);
      match(SPECTREParser::NL);
      setState(1460);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1462); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1461);
      statistics_content();
      setState(1464); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY))) != 0));
    setState(1466);
    match(SPECTREParser::CLOSE_CURLY);
    setState(1473);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1468); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(1467);
          match(SPECTREParser::NL);
          setState(1470); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1472);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- MismatchContext ------------------------------------------------------------------

SPECTREParser::MismatchContext::MismatchContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::MismatchContext::MISMATCH() {
  return getToken(SPECTREParser::MISMATCH, 0);
}

tree::TerminalNode* SPECTREParser::MismatchContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::MismatchContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::MismatchContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::MismatchContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::MismatchContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}

std::vector<SPECTREParser::Statistics_contentContext *> SPECTREParser::MismatchContext::statistics_content() {
  return getRuleContexts<SPECTREParser::Statistics_contentContext>();
}

SPECTREParser::Statistics_contentContext* SPECTREParser::MismatchContext::statistics_content(size_t i) {
  return getRuleContext<SPECTREParser::Statistics_contentContext>(i);
}


size_t SPECTREParser::MismatchContext::getRuleIndex() const {
  return SPECTREParser::RuleMismatch;
}

void SPECTREParser::MismatchContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterMismatch(this);
}

void SPECTREParser::MismatchContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitMismatch(this);
}


antlrcpp::Any SPECTREParser::MismatchContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitMismatch(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::MismatchContext* SPECTREParser::mismatch() {
  MismatchContext *_localctx = _tracker.createInstance<MismatchContext>(_ctx, getState());
  enterRule(_localctx, 174, SPECTREParser::RuleMismatch);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1475);
    match(SPECTREParser::MISMATCH);
    setState(1479);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1476);
      match(SPECTREParser::NL);
      setState(1481);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1482);
    match(SPECTREParser::OPEN_CURLY);
    setState(1486);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1483);
      match(SPECTREParser::NL);
      setState(1488);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1490); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1489);
      statistics_content();
      setState(1492); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY))) != 0));
    setState(1494);
    match(SPECTREParser::CLOSE_CURLY);
    setState(1501);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1496); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(1495);
          match(SPECTREParser::NL);
          setState(1498); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1500);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- CorrelateContext ------------------------------------------------------------------

SPECTREParser::CorrelateContext::CorrelateContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::CorrelateContext::CORRELATE() {
  return getToken(SPECTREParser::CORRELATE, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::CorrelateContext::ID() {
  return getTokens(SPECTREParser::ID);
}

tree::TerminalNode* SPECTREParser::CorrelateContext::ID(size_t i) {
  return getToken(SPECTREParser::ID, i);
}

std::vector<tree::TerminalNode *> SPECTREParser::CorrelateContext::EQUAL() {
  return getTokens(SPECTREParser::EQUAL);
}

tree::TerminalNode* SPECTREParser::CorrelateContext::EQUAL(size_t i) {
  return getToken(SPECTREParser::EQUAL, i);
}

std::vector<tree::TerminalNode *> SPECTREParser::CorrelateContext::OPEN_SQUARE() {
  return getTokens(SPECTREParser::OPEN_SQUARE);
}

tree::TerminalNode* SPECTREParser::CorrelateContext::OPEN_SQUARE(size_t i) {
  return getToken(SPECTREParser::OPEN_SQUARE, i);
}

std::vector<tree::TerminalNode *> SPECTREParser::CorrelateContext::CLOSE_SQUARE() {
  return getTokens(SPECTREParser::CLOSE_SQUARE);
}

tree::TerminalNode* SPECTREParser::CorrelateContext::CLOSE_SQUARE(size_t i) {
  return getToken(SPECTREParser::CLOSE_SQUARE, i);
}

tree::TerminalNode* SPECTREParser::CorrelateContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<SPECTREParser::Parameter_idContext *> SPECTREParser::CorrelateContext::parameter_id() {
  return getRuleContexts<SPECTREParser::Parameter_idContext>();
}

SPECTREParser::Parameter_idContext* SPECTREParser::CorrelateContext::parameter_id(size_t i) {
  return getRuleContext<SPECTREParser::Parameter_idContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::CorrelateContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::CorrelateContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}

SPECTREParser::Parameter_assignContext* SPECTREParser::CorrelateContext::parameter_assign() {
  return getRuleContext<SPECTREParser::Parameter_assignContext>(0);
}


size_t SPECTREParser::CorrelateContext::getRuleIndex() const {
  return SPECTREParser::RuleCorrelate;
}

void SPECTREParser::CorrelateContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterCorrelate(this);
}

void SPECTREParser::CorrelateContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitCorrelate(this);
}


antlrcpp::Any SPECTREParser::CorrelateContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitCorrelate(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::CorrelateContext* SPECTREParser::correlate() {
  CorrelateContext *_localctx = _tracker.createInstance<CorrelateContext>(_ctx, getState());
  enterRule(_localctx, 176, SPECTREParser::RuleCorrelate);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1545);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 269, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1503);
      match(SPECTREParser::CORRELATE);
      setState(1504);
      match(SPECTREParser::ID);
      setState(1505);
      match(SPECTREParser::EQUAL);
      setState(1506);
      match(SPECTREParser::OPEN_SQUARE);
      setState(1508); 
      _errHandler->sync(this);
      _la = _input->LA(1);
      do {
        setState(1507);
        parameter_id();
        setState(1510); 
        _errHandler->sync(this);
        _la = _input->LA(1);
      } while ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
        | (1ULL << SPECTREParser::SAVE)
        | (1ULL << SPECTREParser::ALTER)
        | (1ULL << SPECTREParser::ALTERGROUP)
        | (1ULL << SPECTREParser::OPTIONS)
        | (1ULL << SPECTREParser::SET)
        | (1ULL << SPECTREParser::SHELL)
        | (1ULL << SPECTREParser::INFO)
        | (1ULL << SPECTREParser::NODESET)
        | (1ULL << SPECTREParser::IC)
        | (1ULL << SPECTREParser::ASSERT)
        | (1ULL << SPECTREParser::CHECK)
        | (1ULL << SPECTREParser::LANGUAGE)
        | (1ULL << SPECTREParser::PORTS)
        | (1ULL << SPECTREParser::WAVE)
        | (1ULL << SPECTREParser::PWL)
        | (1ULL << SPECTREParser::SIN)
        | (1ULL << SPECTREParser::SFFM)
        | (1ULL << SPECTREParser::PULSE)
        | (1ULL << SPECTREParser::COEFFS)
        | (1ULL << SPECTREParser::INSENSITIVE)
        | (1ULL << SPECTREParser::IF)
        | (1ULL << SPECTREParser::ELSE)
        | (1ULL << SPECTREParser::PARAMETERS)
        | (1ULL << SPECTREParser::ANALOGMODEL)
        | (1ULL << SPECTREParser::CHECKPOINT)
        | (1ULL << SPECTREParser::SPECTRE)
        | (1ULL << SPECTREParser::SPICE)
        | (1ULL << SPECTREParser::STATISTICS)
        | (1ULL << SPECTREParser::PROCESS)
        | (1ULL << SPECTREParser::CORRELATE)
        | (1ULL << SPECTREParser::TRUNCATE)
        | (1ULL << SPECTREParser::MISMATCH)
        | (1ULL << SPECTREParser::VARY)
        | (1ULL << SPECTREParser::RELIABILITY)
        | (1ULL << SPECTREParser::AC)
        | (1ULL << SPECTREParser::ACMATCH)
        | (1ULL << SPECTREParser::DC)
        | (1ULL << SPECTREParser::DCMATCH)
        | (1ULL << SPECTREParser::ENVLP)
        | (1ULL << SPECTREParser::SP)
        | (1ULL << SPECTREParser::STB)
        | (1ULL << SPECTREParser::SWEEP)
        | (1ULL << SPECTREParser::TDR)
        | (1ULL << SPECTREParser::TRAN)
        | (1ULL << SPECTREParser::XF)
        | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
        | (1ULL << (SPECTREParser::PNOISE - 64))
        | (1ULL << (SPECTREParser::PSP - 64))
        | (1ULL << (SPECTREParser::PSS - 64))
        | (1ULL << (SPECTREParser::PXF - 64))
        | (1ULL << (SPECTREParser::PZ - 64))
        | (1ULL << (SPECTREParser::QPAC - 64))
        | (1ULL << (SPECTREParser::QPNOISE - 64))
        | (1ULL << (SPECTREParser::QPSP - 64))
        | (1ULL << (SPECTREParser::QPSS - 64))
        | (1ULL << (SPECTREParser::QPXF - 64))
        | (1ULL << (SPECTREParser::SENS - 64))
        | (1ULL << (SPECTREParser::MONTECARLO - 64))
        | (1ULL << (SPECTREParser::NOISE - 64))
        | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
        | (1ULL << (SPECTREParser::A2D - 64))
        | (1ULL << (SPECTREParser::B3SOIPD - 64))
        | (1ULL << (SPECTREParser::BJT - 64))
        | (1ULL << (SPECTREParser::BJT301 - 64))
        | (1ULL << (SPECTREParser::BJT500 - 64))
        | (1ULL << (SPECTREParser::BJT503 - 64))
        | (1ULL << (SPECTREParser::BJT504 - 64))
        | (1ULL << (SPECTREParser::BJT504T - 64))
        | (1ULL << (SPECTREParser::BSIM1 - 64))
        | (1ULL << (SPECTREParser::BSIM2 - 64))
        | (1ULL << (SPECTREParser::BSIM3 - 64))
        | (1ULL << (SPECTREParser::BSIM3V3 - 64))
        | (1ULL << (SPECTREParser::BSIM4 - 64))
        | (1ULL << (SPECTREParser::BSIMSOI - 64))
        | (1ULL << (SPECTREParser::BTASOI - 64))
        | (1ULL << (SPECTREParser::CAPACITOR - 64))
        | (1ULL << (SPECTREParser::CCCS - 64))
        | (1ULL << (SPECTREParser::CCVS - 64))
        | (1ULL << (SPECTREParser::CKTROM - 64))
        | (1ULL << (SPECTREParser::CORE - 64))
        | (1ULL << (SPECTREParser::D2A - 64))
        | (1ULL << (SPECTREParser::DELAY - 64))
        | (1ULL << (SPECTREParser::DIO500 - 64))
        | (1ULL << (SPECTREParser::DIODE - 64))
        | (1ULL << (SPECTREParser::EKV - 64))
        | (1ULL << (SPECTREParser::FOURIER - 64))
        | (1ULL << (SPECTREParser::GAAS - 64))
        | (1ULL << (SPECTREParser::HBT - 64))
        | (1ULL << (SPECTREParser::HISIM - 64))
        | (1ULL << (SPECTREParser::HVMOS - 64))
        | (1ULL << (SPECTREParser::INDUCTOR - 64))
        | (1ULL << (SPECTREParser::INTCAP - 64))
        | (1ULL << (SPECTREParser::IPROBE - 64))
        | (1ULL << (SPECTREParser::ISOURCE - 64))
        | (1ULL << (SPECTREParser::JFET - 64))
        | (1ULL << (SPECTREParser::JUNCAP - 64))
        | (1ULL << (SPECTREParser::MISNAN - 64))
        | (1ULL << (SPECTREParser::MOS11011 - 64))
        | (1ULL << (SPECTREParser::MOS11010 - 64))
        | (1ULL << (SPECTREParser::MOS3002 - 64))
        | (1ULL << (SPECTREParser::MOS3100 - 64))
        | (1ULL << (SPECTREParser::MOS1000 - 64))
        | (1ULL << (SPECTREParser::MOS1100 - 64))
        | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
        | (1ULL << (SPECTREParser::MSLINE - 64))
        | (1ULL << (SPECTREParser::MTLINE - 64))
        | (1ULL << (SPECTREParser::MOS705 - 64))
        | (1ULL << (SPECTREParser::MOS902 - 64))
        | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
        | (1ULL << (SPECTREParser::MOS40 - 128))
        | (1ULL << (SPECTREParser::MOS15 - 128))
        | (1ULL << (SPECTREParser::MOS0 - 128))
        | (1ULL << (SPECTREParser::MOS1 - 128))
        | (1ULL << (SPECTREParser::MOS2 - 128))
        | (1ULL << (SPECTREParser::MOS3 - 128))
        | (1ULL << (SPECTREParser::NODCAP - 128))
        | (1ULL << (SPECTREParser::NODE - 128))
        | (1ULL << (SPECTREParser::NPORT - 128))
        | (1ULL << (SPECTREParser::PARAMTEST - 128))
        | (1ULL << (SPECTREParser::PCCCS - 128))
        | (1ULL << (SPECTREParser::PCCVS - 128))
        | (1ULL << (SPECTREParser::PHY_RES - 128))
        | (1ULL << (SPECTREParser::PORT - 128))
        | (1ULL << (SPECTREParser::PSITFT - 128))
        | (1ULL << (SPECTREParser::PVCCS - 128))
        | (1ULL << (SPECTREParser::PVCVS - 128))
        | (1ULL << (SPECTREParser::QUANTITY - 128))
        | (1ULL << (SPECTREParser::RDIFF - 128))
        | (1ULL << (SPECTREParser::RELAY - 128))
        | (1ULL << (SPECTREParser::RESISTOR - 128))
        | (1ULL << (SPECTREParser::SCCCS - 128))
        | (1ULL << (SPECTREParser::SCCVS - 128))
        | (1ULL << (SPECTREParser::SVCCS - 128))
        | (1ULL << (SPECTREParser::SVCVS - 128))
        | (1ULL << (SPECTREParser::SWITCH - 128))
        | (1ULL << (SPECTREParser::TLINE - 128))
        | (1ULL << (SPECTREParser::TOM2 - 128))
        | (1ULL << (SPECTREParser::TOM3 - 128))
        | (1ULL << (SPECTREParser::TRANSFORMER - 128))
        | (1ULL << (SPECTREParser::VBIC - 128))
        | (1ULL << (SPECTREParser::VCCS - 128))
        | (1ULL << (SPECTREParser::VCVS - 128))
        | (1ULL << (SPECTREParser::VSOURCE - 128))
        | (1ULL << (SPECTREParser::WINDING - 128))
        | (1ULL << (SPECTREParser::ZCCCS - 128))
        | (1ULL << (SPECTREParser::ZCCVS - 128))
        | (1ULL << (SPECTREParser::ZVCCS - 128))
        | (1ULL << (SPECTREParser::ZVCVS - 128))
        | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID);
      setState(1512);
      match(SPECTREParser::CLOSE_SQUARE);
      setState(1519);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1514); 
          _errHandler->sync(this);
          _la = _input->LA(1);
          do {
            setState(1513);
            match(SPECTREParser::NL);
            setState(1516); 
            _errHandler->sync(this);
            _la = _input->LA(1);
          } while (_la == SPECTREParser::NL);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1518);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1521);
      match(SPECTREParser::CORRELATE);
      setState(1532); 
      _errHandler->sync(this);
      alt = 1;
      do {
        switch (alt) {
          case 1: {
                setState(1522);
                match(SPECTREParser::ID);
                setState(1523);
                match(SPECTREParser::EQUAL);
                setState(1524);
                match(SPECTREParser::OPEN_SQUARE);
                setState(1526); 
                _errHandler->sync(this);
                _la = _input->LA(1);
                do {
                  setState(1525);
                  parameter_id();
                  setState(1528); 
                  _errHandler->sync(this);
                  _la = _input->LA(1);
                } while ((((_la & ~ 0x3fULL) == 0) &&
                  ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
                  | (1ULL << SPECTREParser::SAVE)
                  | (1ULL << SPECTREParser::ALTER)
                  | (1ULL << SPECTREParser::ALTERGROUP)
                  | (1ULL << SPECTREParser::OPTIONS)
                  | (1ULL << SPECTREParser::SET)
                  | (1ULL << SPECTREParser::SHELL)
                  | (1ULL << SPECTREParser::INFO)
                  | (1ULL << SPECTREParser::NODESET)
                  | (1ULL << SPECTREParser::IC)
                  | (1ULL << SPECTREParser::ASSERT)
                  | (1ULL << SPECTREParser::CHECK)
                  | (1ULL << SPECTREParser::LANGUAGE)
                  | (1ULL << SPECTREParser::PORTS)
                  | (1ULL << SPECTREParser::WAVE)
                  | (1ULL << SPECTREParser::PWL)
                  | (1ULL << SPECTREParser::SIN)
                  | (1ULL << SPECTREParser::SFFM)
                  | (1ULL << SPECTREParser::PULSE)
                  | (1ULL << SPECTREParser::COEFFS)
                  | (1ULL << SPECTREParser::INSENSITIVE)
                  | (1ULL << SPECTREParser::IF)
                  | (1ULL << SPECTREParser::ELSE)
                  | (1ULL << SPECTREParser::PARAMETERS)
                  | (1ULL << SPECTREParser::ANALOGMODEL)
                  | (1ULL << SPECTREParser::CHECKPOINT)
                  | (1ULL << SPECTREParser::SPECTRE)
                  | (1ULL << SPECTREParser::SPICE)
                  | (1ULL << SPECTREParser::STATISTICS)
                  | (1ULL << SPECTREParser::PROCESS)
                  | (1ULL << SPECTREParser::CORRELATE)
                  | (1ULL << SPECTREParser::TRUNCATE)
                  | (1ULL << SPECTREParser::MISMATCH)
                  | (1ULL << SPECTREParser::VARY)
                  | (1ULL << SPECTREParser::RELIABILITY)
                  | (1ULL << SPECTREParser::AC)
                  | (1ULL << SPECTREParser::ACMATCH)
                  | (1ULL << SPECTREParser::DC)
                  | (1ULL << SPECTREParser::DCMATCH)
                  | (1ULL << SPECTREParser::ENVLP)
                  | (1ULL << SPECTREParser::SP)
                  | (1ULL << SPECTREParser::STB)
                  | (1ULL << SPECTREParser::SWEEP)
                  | (1ULL << SPECTREParser::TDR)
                  | (1ULL << SPECTREParser::TRAN)
                  | (1ULL << SPECTREParser::XF)
                  | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
                  ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
                  | (1ULL << (SPECTREParser::PNOISE - 64))
                  | (1ULL << (SPECTREParser::PSP - 64))
                  | (1ULL << (SPECTREParser::PSS - 64))
                  | (1ULL << (SPECTREParser::PXF - 64))
                  | (1ULL << (SPECTREParser::PZ - 64))
                  | (1ULL << (SPECTREParser::QPAC - 64))
                  | (1ULL << (SPECTREParser::QPNOISE - 64))
                  | (1ULL << (SPECTREParser::QPSP - 64))
                  | (1ULL << (SPECTREParser::QPSS - 64))
                  | (1ULL << (SPECTREParser::QPXF - 64))
                  | (1ULL << (SPECTREParser::SENS - 64))
                  | (1ULL << (SPECTREParser::MONTECARLO - 64))
                  | (1ULL << (SPECTREParser::NOISE - 64))
                  | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
                  | (1ULL << (SPECTREParser::A2D - 64))
                  | (1ULL << (SPECTREParser::B3SOIPD - 64))
                  | (1ULL << (SPECTREParser::BJT - 64))
                  | (1ULL << (SPECTREParser::BJT301 - 64))
                  | (1ULL << (SPECTREParser::BJT500 - 64))
                  | (1ULL << (SPECTREParser::BJT503 - 64))
                  | (1ULL << (SPECTREParser::BJT504 - 64))
                  | (1ULL << (SPECTREParser::BJT504T - 64))
                  | (1ULL << (SPECTREParser::BSIM1 - 64))
                  | (1ULL << (SPECTREParser::BSIM2 - 64))
                  | (1ULL << (SPECTREParser::BSIM3 - 64))
                  | (1ULL << (SPECTREParser::BSIM3V3 - 64))
                  | (1ULL << (SPECTREParser::BSIM4 - 64))
                  | (1ULL << (SPECTREParser::BSIMSOI - 64))
                  | (1ULL << (SPECTREParser::BTASOI - 64))
                  | (1ULL << (SPECTREParser::CAPACITOR - 64))
                  | (1ULL << (SPECTREParser::CCCS - 64))
                  | (1ULL << (SPECTREParser::CCVS - 64))
                  | (1ULL << (SPECTREParser::CKTROM - 64))
                  | (1ULL << (SPECTREParser::CORE - 64))
                  | (1ULL << (SPECTREParser::D2A - 64))
                  | (1ULL << (SPECTREParser::DELAY - 64))
                  | (1ULL << (SPECTREParser::DIO500 - 64))
                  | (1ULL << (SPECTREParser::DIODE - 64))
                  | (1ULL << (SPECTREParser::EKV - 64))
                  | (1ULL << (SPECTREParser::FOURIER - 64))
                  | (1ULL << (SPECTREParser::GAAS - 64))
                  | (1ULL << (SPECTREParser::HBT - 64))
                  | (1ULL << (SPECTREParser::HISIM - 64))
                  | (1ULL << (SPECTREParser::HVMOS - 64))
                  | (1ULL << (SPECTREParser::INDUCTOR - 64))
                  | (1ULL << (SPECTREParser::INTCAP - 64))
                  | (1ULL << (SPECTREParser::IPROBE - 64))
                  | (1ULL << (SPECTREParser::ISOURCE - 64))
                  | (1ULL << (SPECTREParser::JFET - 64))
                  | (1ULL << (SPECTREParser::JUNCAP - 64))
                  | (1ULL << (SPECTREParser::MISNAN - 64))
                  | (1ULL << (SPECTREParser::MOS11011 - 64))
                  | (1ULL << (SPECTREParser::MOS11010 - 64))
                  | (1ULL << (SPECTREParser::MOS3002 - 64))
                  | (1ULL << (SPECTREParser::MOS3100 - 64))
                  | (1ULL << (SPECTREParser::MOS1000 - 64))
                  | (1ULL << (SPECTREParser::MOS1100 - 64))
                  | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
                  | (1ULL << (SPECTREParser::MSLINE - 64))
                  | (1ULL << (SPECTREParser::MTLINE - 64))
                  | (1ULL << (SPECTREParser::MOS705 - 64))
                  | (1ULL << (SPECTREParser::MOS902 - 64))
                  | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
                  ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
                  | (1ULL << (SPECTREParser::MOS40 - 128))
                  | (1ULL << (SPECTREParser::MOS15 - 128))
                  | (1ULL << (SPECTREParser::MOS0 - 128))
                  | (1ULL << (SPECTREParser::MOS1 - 128))
                  | (1ULL << (SPECTREParser::MOS2 - 128))
                  | (1ULL << (SPECTREParser::MOS3 - 128))
                  | (1ULL << (SPECTREParser::NODCAP - 128))
                  | (1ULL << (SPECTREParser::NODE - 128))
                  | (1ULL << (SPECTREParser::NPORT - 128))
                  | (1ULL << (SPECTREParser::PARAMTEST - 128))
                  | (1ULL << (SPECTREParser::PCCCS - 128))
                  | (1ULL << (SPECTREParser::PCCVS - 128))
                  | (1ULL << (SPECTREParser::PHY_RES - 128))
                  | (1ULL << (SPECTREParser::PORT - 128))
                  | (1ULL << (SPECTREParser::PSITFT - 128))
                  | (1ULL << (SPECTREParser::PVCCS - 128))
                  | (1ULL << (SPECTREParser::PVCVS - 128))
                  | (1ULL << (SPECTREParser::QUANTITY - 128))
                  | (1ULL << (SPECTREParser::RDIFF - 128))
                  | (1ULL << (SPECTREParser::RELAY - 128))
                  | (1ULL << (SPECTREParser::RESISTOR - 128))
                  | (1ULL << (SPECTREParser::SCCCS - 128))
                  | (1ULL << (SPECTREParser::SCCVS - 128))
                  | (1ULL << (SPECTREParser::SVCCS - 128))
                  | (1ULL << (SPECTREParser::SVCVS - 128))
                  | (1ULL << (SPECTREParser::SWITCH - 128))
                  | (1ULL << (SPECTREParser::TLINE - 128))
                  | (1ULL << (SPECTREParser::TOM2 - 128))
                  | (1ULL << (SPECTREParser::TOM3 - 128))
                  | (1ULL << (SPECTREParser::TRANSFORMER - 128))
                  | (1ULL << (SPECTREParser::VBIC - 128))
                  | (1ULL << (SPECTREParser::VCCS - 128))
                  | (1ULL << (SPECTREParser::VCVS - 128))
                  | (1ULL << (SPECTREParser::VSOURCE - 128))
                  | (1ULL << (SPECTREParser::WINDING - 128))
                  | (1ULL << (SPECTREParser::ZCCCS - 128))
                  | (1ULL << (SPECTREParser::ZCCVS - 128))
                  | (1ULL << (SPECTREParser::ZVCCS - 128))
                  | (1ULL << (SPECTREParser::ZVCVS - 128))
                  | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID);
                setState(1530);
                match(SPECTREParser::CLOSE_SQUARE);
                break;
              }

        default:
          throw NoViableAltException(this);
        }
        setState(1534); 
        _errHandler->sync(this);
        alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 266, _ctx);
      } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
      setState(1536);
      parameter_assign();
      setState(1543);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1538); 
          _errHandler->sync(this);
          _la = _input->LA(1);
          do {
            setState(1537);
            match(SPECTREParser::NL);
            setState(1540); 
            _errHandler->sync(this);
            _la = _input->LA(1);
          } while (_la == SPECTREParser::NL);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1542);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- TruncateContext ------------------------------------------------------------------

SPECTREParser::TruncateContext::TruncateContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::TruncateContext::TRUNCATE() {
  return getToken(SPECTREParser::TRUNCATE, 0);
}

SPECTREParser::Parameter_assignContext* SPECTREParser::TruncateContext::parameter_assign() {
  return getRuleContext<SPECTREParser::Parameter_assignContext>(0);
}

tree::TerminalNode* SPECTREParser::TruncateContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::TruncateContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::TruncateContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::TruncateContext::getRuleIndex() const {
  return SPECTREParser::RuleTruncate;
}

void SPECTREParser::TruncateContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTruncate(this);
}

void SPECTREParser::TruncateContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTruncate(this);
}


antlrcpp::Any SPECTREParser::TruncateContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitTruncate(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::TruncateContext* SPECTREParser::truncate() {
  TruncateContext *_localctx = _tracker.createInstance<TruncateContext>(_ctx, getState());
  enterRule(_localctx, 178, SPECTREParser::RuleTruncate);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1547);
    match(SPECTREParser::TRUNCATE);
    setState(1548);
    parameter_assign();
    setState(1555);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1550); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(1549);
          match(SPECTREParser::NL);
          setState(1552); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1554);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- VaryContext ------------------------------------------------------------------

SPECTREParser::VaryContext::VaryContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::VaryContext::VARY() {
  return getToken(SPECTREParser::VARY, 0);
}

tree::TerminalNode* SPECTREParser::VaryContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::VaryContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::VaryContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::VaryContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::VaryContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::VaryContext::getRuleIndex() const {
  return SPECTREParser::RuleVary;
}

void SPECTREParser::VaryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterVary(this);
}

void SPECTREParser::VaryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitVary(this);
}


antlrcpp::Any SPECTREParser::VaryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitVary(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::VaryContext* SPECTREParser::vary() {
  VaryContext *_localctx = _tracker.createInstance<VaryContext>(_ctx, getState());
  enterRule(_localctx, 180, SPECTREParser::RuleVary);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1578);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 276, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1557);
      match(SPECTREParser::VARY);
      setState(1558);
      match(SPECTREParser::ID);
      setState(1559);
      parameter_list();
      setState(1566);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1561); 
          _errHandler->sync(this);
          _la = _input->LA(1);
          do {
            setState(1560);
            match(SPECTREParser::NL);
            setState(1563); 
            _errHandler->sync(this);
            _la = _input->LA(1);
          } while (_la == SPECTREParser::NL);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1565);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1568);
      match(SPECTREParser::VARY);
      setState(1569);
      match(SPECTREParser::ID);
      setState(1576);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1571); 
          _errHandler->sync(this);
          _la = _input->LA(1);
          do {
            setState(1570);
            match(SPECTREParser::NL);
            setState(1573); 
            _errHandler->sync(this);
            _la = _input->LA(1);
          } while (_la == SPECTREParser::NL);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1575);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ReliabilityContext ------------------------------------------------------------------

SPECTREParser::ReliabilityContext::ReliabilityContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Reliability_headerContext* SPECTREParser::ReliabilityContext::reliability_header() {
  return getRuleContext<SPECTREParser::Reliability_headerContext>(0);
}

SPECTREParser::Reliability_footerContext* SPECTREParser::ReliabilityContext::reliability_footer() {
  return getRuleContext<SPECTREParser::Reliability_footerContext>(0);
}

std::vector<SPECTREParser::Reliability_contentContext *> SPECTREParser::ReliabilityContext::reliability_content() {
  return getRuleContexts<SPECTREParser::Reliability_contentContext>();
}

SPECTREParser::Reliability_contentContext* SPECTREParser::ReliabilityContext::reliability_content(size_t i) {
  return getRuleContext<SPECTREParser::Reliability_contentContext>(i);
}


size_t SPECTREParser::ReliabilityContext::getRuleIndex() const {
  return SPECTREParser::RuleReliability;
}

void SPECTREParser::ReliabilityContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterReliability(this);
}

void SPECTREParser::ReliabilityContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitReliability(this);
}


antlrcpp::Any SPECTREParser::ReliabilityContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitReliability(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::ReliabilityContext* SPECTREParser::reliability() {
  ReliabilityContext *_localctx = _tracker.createInstance<ReliabilityContext>(_ctx, getState());
  enterRule(_localctx, 182, SPECTREParser::RuleReliability);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1580);
    reliability_header();
    setState(1582); 
    _errHandler->sync(this);
    _la = _input->LA(1);
    do {
      setState(1581);
      reliability_content();
      setState(1584); 
      _errHandler->sync(this);
      _la = _input->LA(1);
    } while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::GLOBAL)
      | (1ULL << SPECTREParser::INCLUDE)
      | (1ULL << SPECTREParser::CPP_INCLUDE)
      | (1ULL << SPECTREParser::AHDL_INCLUDE)
      | (1ULL << SPECTREParser::LIBRARY)
      | (1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SUBCKT)
      | (1ULL << SPECTREParser::INLINE_SUBCKT)
      | (1ULL << SPECTREParser::SIMULATOR)
      | (1ULL << SPECTREParser::MODEL)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192)))) != 0));
    setState(1586);
    reliability_footer();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Reliability_headerContext ------------------------------------------------------------------

SPECTREParser::Reliability_headerContext::Reliability_headerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Reliability_headerContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Reliability_headerContext::RELIABILITY() {
  return getToken(SPECTREParser::RELIABILITY, 0);
}

tree::TerminalNode* SPECTREParser::Reliability_headerContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::Reliability_headerContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Reliability_headerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Reliability_headerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Reliability_headerContext::getRuleIndex() const {
  return SPECTREParser::RuleReliability_header;
}

void SPECTREParser::Reliability_headerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterReliability_header(this);
}

void SPECTREParser::Reliability_headerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitReliability_header(this);
}


antlrcpp::Any SPECTREParser::Reliability_headerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitReliability_header(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Reliability_headerContext* SPECTREParser::reliability_header() {
  Reliability_headerContext *_localctx = _tracker.createInstance<Reliability_headerContext>(_ctx, getState());
  enterRule(_localctx, 184, SPECTREParser::RuleReliability_header);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1588);
    match(SPECTREParser::ID);
    setState(1589);
    match(SPECTREParser::RELIABILITY);
    setState(1591);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(1590);
      parameter_list();
    }
    setState(1596);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1593);
      match(SPECTREParser::NL);
      setState(1598);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1599);
    match(SPECTREParser::OPEN_CURLY);
    setState(1603);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::NL) {
      setState(1600);
      match(SPECTREParser::NL);
      setState(1605);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Reliability_contentContext ------------------------------------------------------------------

SPECTREParser::Reliability_contentContext::Reliability_contentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Reliability_controlContext* SPECTREParser::Reliability_contentContext::reliability_control() {
  return getRuleContext<SPECTREParser::Reliability_controlContext>(0);
}

SPECTREParser::Netlist_entityContext* SPECTREParser::Reliability_contentContext::netlist_entity() {
  return getRuleContext<SPECTREParser::Netlist_entityContext>(0);
}


size_t SPECTREParser::Reliability_contentContext::getRuleIndex() const {
  return SPECTREParser::RuleReliability_content;
}

void SPECTREParser::Reliability_contentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterReliability_content(this);
}

void SPECTREParser::Reliability_contentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitReliability_content(this);
}


antlrcpp::Any SPECTREParser::Reliability_contentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitReliability_content(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Reliability_contentContext* SPECTREParser::reliability_content() {
  Reliability_contentContext *_localctx = _tracker.createInstance<Reliability_contentContext>(_ctx, getState());
  enterRule(_localctx, 186, SPECTREParser::RuleReliability_content);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1608);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 281, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1606);
      reliability_control();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1607);
      netlist_entity();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Reliability_footerContext ------------------------------------------------------------------

SPECTREParser::Reliability_footerContext::Reliability_footerContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Reliability_footerContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Reliability_footerContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Reliability_footerContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Reliability_footerContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Reliability_footerContext::getRuleIndex() const {
  return SPECTREParser::RuleReliability_footer;
}

void SPECTREParser::Reliability_footerContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterReliability_footer(this);
}

void SPECTREParser::Reliability_footerContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitReliability_footer(this);
}


antlrcpp::Any SPECTREParser::Reliability_footerContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitReliability_footer(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Reliability_footerContext* SPECTREParser::reliability_footer() {
  Reliability_footerContext *_localctx = _tracker.createInstance<Reliability_footerContext>(_ctx, getState());
  enterRule(_localctx, 188, SPECTREParser::RuleReliability_footer);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1610);
    match(SPECTREParser::CLOSE_CURLY);
    setState(1617);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1612); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1611);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1614); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 282, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1616);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Reliability_controlContext ------------------------------------------------------------------

SPECTREParser::Reliability_controlContext::Reliability_controlContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Reliability_controlContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

SPECTREParser::Parameter_listContext* SPECTREParser::Reliability_controlContext::parameter_list() {
  return getRuleContext<SPECTREParser::Parameter_listContext>(0);
}

tree::TerminalNode* SPECTREParser::Reliability_controlContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Reliability_controlContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Reliability_controlContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Reliability_controlContext::getRuleIndex() const {
  return SPECTREParser::RuleReliability_control;
}

void SPECTREParser::Reliability_controlContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterReliability_control(this);
}

void SPECTREParser::Reliability_controlContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitReliability_control(this);
}


antlrcpp::Any SPECTREParser::Reliability_controlContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitReliability_control(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Reliability_controlContext* SPECTREParser::reliability_control() {
  Reliability_controlContext *_localctx = _tracker.createInstance<Reliability_controlContext>(_ctx, getState());
  enterRule(_localctx, 190, SPECTREParser::RuleReliability_control);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1619);
    match(SPECTREParser::ID);
    setState(1620);
    parameter_list();
    setState(1627);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1622); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(1621);
          match(SPECTREParser::NL);
          setState(1624); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NL);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1626);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Global_declarationsContext ------------------------------------------------------------------

SPECTREParser::Global_declarationsContext::Global_declarationsContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Global_declarationsContext::PARAMETERS() {
  return getToken(SPECTREParser::PARAMETERS, 0);
}

tree::TerminalNode* SPECTREParser::Global_declarationsContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Global_declarationsContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Global_declarationsContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<SPECTREParser::Parameter_list_itemContext *> SPECTREParser::Global_declarationsContext::parameter_list_item() {
  return getRuleContexts<SPECTREParser::Parameter_list_itemContext>();
}

SPECTREParser::Parameter_list_itemContext* SPECTREParser::Global_declarationsContext::parameter_list_item(size_t i) {
  return getRuleContext<SPECTREParser::Parameter_list_itemContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::Global_declarationsContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::Global_declarationsContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::Global_declarationsContext::getRuleIndex() const {
  return SPECTREParser::RuleGlobal_declarations;
}

void SPECTREParser::Global_declarationsContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterGlobal_declarations(this);
}

void SPECTREParser::Global_declarationsContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitGlobal_declarations(this);
}


antlrcpp::Any SPECTREParser::Global_declarationsContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitGlobal_declarations(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Global_declarationsContext* SPECTREParser::global_declarations() {
  Global_declarationsContext *_localctx = _tracker.createInstance<Global_declarationsContext>(_ctx, getState());
  enterRule(_localctx, 192, SPECTREParser::RuleGlobal_declarations);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1659);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 292, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1629);
      match(SPECTREParser::PARAMETERS);
      setState(1630);
      match(SPECTREParser::OPEN_ROUND);
      setState(1632); 
      _errHandler->sync(this);
      _la = _input->LA(1);
      do {
        setState(1631);
        parameter_list_item();
        setState(1634); 
        _errHandler->sync(this);
        _la = _input->LA(1);
      } while ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
        | (1ULL << SPECTREParser::SAVE)
        | (1ULL << SPECTREParser::ALTER)
        | (1ULL << SPECTREParser::ALTERGROUP)
        | (1ULL << SPECTREParser::OPTIONS)
        | (1ULL << SPECTREParser::SET)
        | (1ULL << SPECTREParser::SHELL)
        | (1ULL << SPECTREParser::INFO)
        | (1ULL << SPECTREParser::NODESET)
        | (1ULL << SPECTREParser::IC)
        | (1ULL << SPECTREParser::ASSERT)
        | (1ULL << SPECTREParser::CHECK)
        | (1ULL << SPECTREParser::LANGUAGE)
        | (1ULL << SPECTREParser::PORTS)
        | (1ULL << SPECTREParser::WAVE)
        | (1ULL << SPECTREParser::PWL)
        | (1ULL << SPECTREParser::SIN)
        | (1ULL << SPECTREParser::SFFM)
        | (1ULL << SPECTREParser::PULSE)
        | (1ULL << SPECTREParser::COEFFS)
        | (1ULL << SPECTREParser::INSENSITIVE)
        | (1ULL << SPECTREParser::IF)
        | (1ULL << SPECTREParser::ELSE)
        | (1ULL << SPECTREParser::PARAMETERS)
        | (1ULL << SPECTREParser::ANALOGMODEL)
        | (1ULL << SPECTREParser::CHECKPOINT)
        | (1ULL << SPECTREParser::SPECTRE)
        | (1ULL << SPECTREParser::SPICE)
        | (1ULL << SPECTREParser::STATISTICS)
        | (1ULL << SPECTREParser::PROCESS)
        | (1ULL << SPECTREParser::CORRELATE)
        | (1ULL << SPECTREParser::TRUNCATE)
        | (1ULL << SPECTREParser::MISMATCH)
        | (1ULL << SPECTREParser::VARY)
        | (1ULL << SPECTREParser::RELIABILITY)
        | (1ULL << SPECTREParser::AC)
        | (1ULL << SPECTREParser::ACMATCH)
        | (1ULL << SPECTREParser::DC)
        | (1ULL << SPECTREParser::DCMATCH)
        | (1ULL << SPECTREParser::ENVLP)
        | (1ULL << SPECTREParser::SP)
        | (1ULL << SPECTREParser::STB)
        | (1ULL << SPECTREParser::SWEEP)
        | (1ULL << SPECTREParser::TDR)
        | (1ULL << SPECTREParser::TRAN)
        | (1ULL << SPECTREParser::XF)
        | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
        | (1ULL << (SPECTREParser::PNOISE - 64))
        | (1ULL << (SPECTREParser::PSP - 64))
        | (1ULL << (SPECTREParser::PSS - 64))
        | (1ULL << (SPECTREParser::PXF - 64))
        | (1ULL << (SPECTREParser::PZ - 64))
        | (1ULL << (SPECTREParser::QPAC - 64))
        | (1ULL << (SPECTREParser::QPNOISE - 64))
        | (1ULL << (SPECTREParser::QPSP - 64))
        | (1ULL << (SPECTREParser::QPSS - 64))
        | (1ULL << (SPECTREParser::QPXF - 64))
        | (1ULL << (SPECTREParser::SENS - 64))
        | (1ULL << (SPECTREParser::MONTECARLO - 64))
        | (1ULL << (SPECTREParser::NOISE - 64))
        | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
        | (1ULL << (SPECTREParser::A2D - 64))
        | (1ULL << (SPECTREParser::B3SOIPD - 64))
        | (1ULL << (SPECTREParser::BJT - 64))
        | (1ULL << (SPECTREParser::BJT301 - 64))
        | (1ULL << (SPECTREParser::BJT500 - 64))
        | (1ULL << (SPECTREParser::BJT503 - 64))
        | (1ULL << (SPECTREParser::BJT504 - 64))
        | (1ULL << (SPECTREParser::BJT504T - 64))
        | (1ULL << (SPECTREParser::BSIM1 - 64))
        | (1ULL << (SPECTREParser::BSIM2 - 64))
        | (1ULL << (SPECTREParser::BSIM3 - 64))
        | (1ULL << (SPECTREParser::BSIM3V3 - 64))
        | (1ULL << (SPECTREParser::BSIM4 - 64))
        | (1ULL << (SPECTREParser::BSIMSOI - 64))
        | (1ULL << (SPECTREParser::BTASOI - 64))
        | (1ULL << (SPECTREParser::CAPACITOR - 64))
        | (1ULL << (SPECTREParser::CCCS - 64))
        | (1ULL << (SPECTREParser::CCVS - 64))
        | (1ULL << (SPECTREParser::CKTROM - 64))
        | (1ULL << (SPECTREParser::CORE - 64))
        | (1ULL << (SPECTREParser::D2A - 64))
        | (1ULL << (SPECTREParser::DELAY - 64))
        | (1ULL << (SPECTREParser::DIO500 - 64))
        | (1ULL << (SPECTREParser::DIODE - 64))
        | (1ULL << (SPECTREParser::EKV - 64))
        | (1ULL << (SPECTREParser::FOURIER - 64))
        | (1ULL << (SPECTREParser::GAAS - 64))
        | (1ULL << (SPECTREParser::HBT - 64))
        | (1ULL << (SPECTREParser::HISIM - 64))
        | (1ULL << (SPECTREParser::HVMOS - 64))
        | (1ULL << (SPECTREParser::INDUCTOR - 64))
        | (1ULL << (SPECTREParser::INTCAP - 64))
        | (1ULL << (SPECTREParser::IPROBE - 64))
        | (1ULL << (SPECTREParser::ISOURCE - 64))
        | (1ULL << (SPECTREParser::JFET - 64))
        | (1ULL << (SPECTREParser::JUNCAP - 64))
        | (1ULL << (SPECTREParser::MISNAN - 64))
        | (1ULL << (SPECTREParser::MOS11011 - 64))
        | (1ULL << (SPECTREParser::MOS11010 - 64))
        | (1ULL << (SPECTREParser::MOS3002 - 64))
        | (1ULL << (SPECTREParser::MOS3100 - 64))
        | (1ULL << (SPECTREParser::MOS1000 - 64))
        | (1ULL << (SPECTREParser::MOS1100 - 64))
        | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
        | (1ULL << (SPECTREParser::MSLINE - 64))
        | (1ULL << (SPECTREParser::MTLINE - 64))
        | (1ULL << (SPECTREParser::MOS705 - 64))
        | (1ULL << (SPECTREParser::MOS902 - 64))
        | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
        | (1ULL << (SPECTREParser::MOS40 - 128))
        | (1ULL << (SPECTREParser::MOS15 - 128))
        | (1ULL << (SPECTREParser::MOS0 - 128))
        | (1ULL << (SPECTREParser::MOS1 - 128))
        | (1ULL << (SPECTREParser::MOS2 - 128))
        | (1ULL << (SPECTREParser::MOS3 - 128))
        | (1ULL << (SPECTREParser::NODCAP - 128))
        | (1ULL << (SPECTREParser::NODE - 128))
        | (1ULL << (SPECTREParser::NPORT - 128))
        | (1ULL << (SPECTREParser::PARAMTEST - 128))
        | (1ULL << (SPECTREParser::PCCCS - 128))
        | (1ULL << (SPECTREParser::PCCVS - 128))
        | (1ULL << (SPECTREParser::PHY_RES - 128))
        | (1ULL << (SPECTREParser::PORT - 128))
        | (1ULL << (SPECTREParser::PSITFT - 128))
        | (1ULL << (SPECTREParser::PVCCS - 128))
        | (1ULL << (SPECTREParser::PVCVS - 128))
        | (1ULL << (SPECTREParser::QUANTITY - 128))
        | (1ULL << (SPECTREParser::RDIFF - 128))
        | (1ULL << (SPECTREParser::RELAY - 128))
        | (1ULL << (SPECTREParser::RESISTOR - 128))
        | (1ULL << (SPECTREParser::SCCCS - 128))
        | (1ULL << (SPECTREParser::SCCVS - 128))
        | (1ULL << (SPECTREParser::SVCCS - 128))
        | (1ULL << (SPECTREParser::SVCVS - 128))
        | (1ULL << (SPECTREParser::SWITCH - 128))
        | (1ULL << (SPECTREParser::TLINE - 128))
        | (1ULL << (SPECTREParser::TOM2 - 128))
        | (1ULL << (SPECTREParser::TOM3 - 128))
        | (1ULL << (SPECTREParser::TRANSFORMER - 128))
        | (1ULL << (SPECTREParser::VBIC - 128))
        | (1ULL << (SPECTREParser::VCCS - 128))
        | (1ULL << (SPECTREParser::VCVS - 128))
        | (1ULL << (SPECTREParser::VSOURCE - 128))
        | (1ULL << (SPECTREParser::WINDING - 128))
        | (1ULL << (SPECTREParser::ZCCCS - 128))
        | (1ULL << (SPECTREParser::ZCCVS - 128))
        | (1ULL << (SPECTREParser::ZVCCS - 128))
        | (1ULL << (SPECTREParser::ZVCVS - 128))
        | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID);
      setState(1636);
      match(SPECTREParser::CLOSE_ROUND);
      setState(1643);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1638); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1637);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1640); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 287, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1642);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1645);
      match(SPECTREParser::PARAMETERS);
      setState(1647); 
      _errHandler->sync(this);
      _la = _input->LA(1);
      do {
        setState(1646);
        parameter_list_item();
        setState(1649); 
        _errHandler->sync(this);
        _la = _input->LA(1);
      } while ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
        | (1ULL << SPECTREParser::SAVE)
        | (1ULL << SPECTREParser::ALTER)
        | (1ULL << SPECTREParser::ALTERGROUP)
        | (1ULL << SPECTREParser::OPTIONS)
        | (1ULL << SPECTREParser::SET)
        | (1ULL << SPECTREParser::SHELL)
        | (1ULL << SPECTREParser::INFO)
        | (1ULL << SPECTREParser::NODESET)
        | (1ULL << SPECTREParser::IC)
        | (1ULL << SPECTREParser::ASSERT)
        | (1ULL << SPECTREParser::CHECK)
        | (1ULL << SPECTREParser::LANGUAGE)
        | (1ULL << SPECTREParser::PORTS)
        | (1ULL << SPECTREParser::WAVE)
        | (1ULL << SPECTREParser::PWL)
        | (1ULL << SPECTREParser::SIN)
        | (1ULL << SPECTREParser::SFFM)
        | (1ULL << SPECTREParser::PULSE)
        | (1ULL << SPECTREParser::COEFFS)
        | (1ULL << SPECTREParser::INSENSITIVE)
        | (1ULL << SPECTREParser::IF)
        | (1ULL << SPECTREParser::ELSE)
        | (1ULL << SPECTREParser::PARAMETERS)
        | (1ULL << SPECTREParser::ANALOGMODEL)
        | (1ULL << SPECTREParser::CHECKPOINT)
        | (1ULL << SPECTREParser::SPECTRE)
        | (1ULL << SPECTREParser::SPICE)
        | (1ULL << SPECTREParser::STATISTICS)
        | (1ULL << SPECTREParser::PROCESS)
        | (1ULL << SPECTREParser::CORRELATE)
        | (1ULL << SPECTREParser::TRUNCATE)
        | (1ULL << SPECTREParser::MISMATCH)
        | (1ULL << SPECTREParser::VARY)
        | (1ULL << SPECTREParser::RELIABILITY)
        | (1ULL << SPECTREParser::AC)
        | (1ULL << SPECTREParser::ACMATCH)
        | (1ULL << SPECTREParser::DC)
        | (1ULL << SPECTREParser::DCMATCH)
        | (1ULL << SPECTREParser::ENVLP)
        | (1ULL << SPECTREParser::SP)
        | (1ULL << SPECTREParser::STB)
        | (1ULL << SPECTREParser::SWEEP)
        | (1ULL << SPECTREParser::TDR)
        | (1ULL << SPECTREParser::TRAN)
        | (1ULL << SPECTREParser::XF)
        | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
        | (1ULL << (SPECTREParser::PNOISE - 64))
        | (1ULL << (SPECTREParser::PSP - 64))
        | (1ULL << (SPECTREParser::PSS - 64))
        | (1ULL << (SPECTREParser::PXF - 64))
        | (1ULL << (SPECTREParser::PZ - 64))
        | (1ULL << (SPECTREParser::QPAC - 64))
        | (1ULL << (SPECTREParser::QPNOISE - 64))
        | (1ULL << (SPECTREParser::QPSP - 64))
        | (1ULL << (SPECTREParser::QPSS - 64))
        | (1ULL << (SPECTREParser::QPXF - 64))
        | (1ULL << (SPECTREParser::SENS - 64))
        | (1ULL << (SPECTREParser::MONTECARLO - 64))
        | (1ULL << (SPECTREParser::NOISE - 64))
        | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
        | (1ULL << (SPECTREParser::A2D - 64))
        | (1ULL << (SPECTREParser::B3SOIPD - 64))
        | (1ULL << (SPECTREParser::BJT - 64))
        | (1ULL << (SPECTREParser::BJT301 - 64))
        | (1ULL << (SPECTREParser::BJT500 - 64))
        | (1ULL << (SPECTREParser::BJT503 - 64))
        | (1ULL << (SPECTREParser::BJT504 - 64))
        | (1ULL << (SPECTREParser::BJT504T - 64))
        | (1ULL << (SPECTREParser::BSIM1 - 64))
        | (1ULL << (SPECTREParser::BSIM2 - 64))
        | (1ULL << (SPECTREParser::BSIM3 - 64))
        | (1ULL << (SPECTREParser::BSIM3V3 - 64))
        | (1ULL << (SPECTREParser::BSIM4 - 64))
        | (1ULL << (SPECTREParser::BSIMSOI - 64))
        | (1ULL << (SPECTREParser::BTASOI - 64))
        | (1ULL << (SPECTREParser::CAPACITOR - 64))
        | (1ULL << (SPECTREParser::CCCS - 64))
        | (1ULL << (SPECTREParser::CCVS - 64))
        | (1ULL << (SPECTREParser::CKTROM - 64))
        | (1ULL << (SPECTREParser::CORE - 64))
        | (1ULL << (SPECTREParser::D2A - 64))
        | (1ULL << (SPECTREParser::DELAY - 64))
        | (1ULL << (SPECTREParser::DIO500 - 64))
        | (1ULL << (SPECTREParser::DIODE - 64))
        | (1ULL << (SPECTREParser::EKV - 64))
        | (1ULL << (SPECTREParser::FOURIER - 64))
        | (1ULL << (SPECTREParser::GAAS - 64))
        | (1ULL << (SPECTREParser::HBT - 64))
        | (1ULL << (SPECTREParser::HISIM - 64))
        | (1ULL << (SPECTREParser::HVMOS - 64))
        | (1ULL << (SPECTREParser::INDUCTOR - 64))
        | (1ULL << (SPECTREParser::INTCAP - 64))
        | (1ULL << (SPECTREParser::IPROBE - 64))
        | (1ULL << (SPECTREParser::ISOURCE - 64))
        | (1ULL << (SPECTREParser::JFET - 64))
        | (1ULL << (SPECTREParser::JUNCAP - 64))
        | (1ULL << (SPECTREParser::MISNAN - 64))
        | (1ULL << (SPECTREParser::MOS11011 - 64))
        | (1ULL << (SPECTREParser::MOS11010 - 64))
        | (1ULL << (SPECTREParser::MOS3002 - 64))
        | (1ULL << (SPECTREParser::MOS3100 - 64))
        | (1ULL << (SPECTREParser::MOS1000 - 64))
        | (1ULL << (SPECTREParser::MOS1100 - 64))
        | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
        | (1ULL << (SPECTREParser::MSLINE - 64))
        | (1ULL << (SPECTREParser::MTLINE - 64))
        | (1ULL << (SPECTREParser::MOS705 - 64))
        | (1ULL << (SPECTREParser::MOS902 - 64))
        | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
        | (1ULL << (SPECTREParser::MOS40 - 128))
        | (1ULL << (SPECTREParser::MOS15 - 128))
        | (1ULL << (SPECTREParser::MOS0 - 128))
        | (1ULL << (SPECTREParser::MOS1 - 128))
        | (1ULL << (SPECTREParser::MOS2 - 128))
        | (1ULL << (SPECTREParser::MOS3 - 128))
        | (1ULL << (SPECTREParser::NODCAP - 128))
        | (1ULL << (SPECTREParser::NODE - 128))
        | (1ULL << (SPECTREParser::NPORT - 128))
        | (1ULL << (SPECTREParser::PARAMTEST - 128))
        | (1ULL << (SPECTREParser::PCCCS - 128))
        | (1ULL << (SPECTREParser::PCCVS - 128))
        | (1ULL << (SPECTREParser::PHY_RES - 128))
        | (1ULL << (SPECTREParser::PORT - 128))
        | (1ULL << (SPECTREParser::PSITFT - 128))
        | (1ULL << (SPECTREParser::PVCCS - 128))
        | (1ULL << (SPECTREParser::PVCVS - 128))
        | (1ULL << (SPECTREParser::QUANTITY - 128))
        | (1ULL << (SPECTREParser::RDIFF - 128))
        | (1ULL << (SPECTREParser::RELAY - 128))
        | (1ULL << (SPECTREParser::RESISTOR - 128))
        | (1ULL << (SPECTREParser::SCCCS - 128))
        | (1ULL << (SPECTREParser::SCCVS - 128))
        | (1ULL << (SPECTREParser::SVCCS - 128))
        | (1ULL << (SPECTREParser::SVCVS - 128))
        | (1ULL << (SPECTREParser::SWITCH - 128))
        | (1ULL << (SPECTREParser::TLINE - 128))
        | (1ULL << (SPECTREParser::TOM2 - 128))
        | (1ULL << (SPECTREParser::TOM3 - 128))
        | (1ULL << (SPECTREParser::TRANSFORMER - 128))
        | (1ULL << (SPECTREParser::VBIC - 128))
        | (1ULL << (SPECTREParser::VCCS - 128))
        | (1ULL << (SPECTREParser::VCVS - 128))
        | (1ULL << (SPECTREParser::VSOURCE - 128))
        | (1ULL << (SPECTREParser::WINDING - 128))
        | (1ULL << (SPECTREParser::ZCCCS - 128))
        | (1ULL << (SPECTREParser::ZCCVS - 128))
        | (1ULL << (SPECTREParser::ZVCCS - 128))
        | (1ULL << (SPECTREParser::ZVCVS - 128))
        | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID);
      setState(1657);
      _errHandler->sync(this);
      switch (_input->LA(1)) {
        case SPECTREParser::NL: {
          setState(1652); 
          _errHandler->sync(this);
          alt = 1;
          do {
            switch (alt) {
              case 1: {
                    setState(1651);
                    match(SPECTREParser::NL);
                    break;
                  }

            default:
              throw NoViableAltException(this);
            }
            setState(1654); 
            _errHandler->sync(this);
            alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 290, _ctx);
          } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
          break;
        }

        case SPECTREParser::EOF: {
          setState(1656);
          match(SPECTREParser::EOF);
          break;
        }

      default:
        throw NoViableAltException(this);
      }
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ComponentContext ------------------------------------------------------------------

SPECTREParser::ComponentContext::ComponentContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Component_idContext* SPECTREParser::ComponentContext::component_id() {
  return getRuleContext<SPECTREParser::Component_idContext>(0);
}

SPECTREParser::Component_connectionContext* SPECTREParser::ComponentContext::component_connection() {
  return getRuleContext<SPECTREParser::Component_connectionContext>(0);
}

tree::TerminalNode* SPECTREParser::ComponentContext::EOF() {
  return getToken(SPECTREParser::EOF, 0);
}

std::vector<SPECTREParser::Component_attributeContext *> SPECTREParser::ComponentContext::component_attribute() {
  return getRuleContexts<SPECTREParser::Component_attributeContext>();
}

SPECTREParser::Component_attributeContext* SPECTREParser::ComponentContext::component_attribute(size_t i) {
  return getRuleContext<SPECTREParser::Component_attributeContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::ComponentContext::NL() {
  return getTokens(SPECTREParser::NL);
}

tree::TerminalNode* SPECTREParser::ComponentContext::NL(size_t i) {
  return getToken(SPECTREParser::NL, i);
}


size_t SPECTREParser::ComponentContext::getRuleIndex() const {
  return SPECTREParser::RuleComponent;
}

void SPECTREParser::ComponentContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComponent(this);
}

void SPECTREParser::ComponentContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComponent(this);
}


antlrcpp::Any SPECTREParser::ComponentContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitComponent(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::ComponentContext* SPECTREParser::component() {
  ComponentContext *_localctx = _tracker.createInstance<ComponentContext>(_ctx, getState());
  enterRule(_localctx, 194, SPECTREParser::RuleComponent);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1661);
    component_id();
    setState(1662);
    component_connection();
    setState(1666);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::SECTION)
      | (1ULL << SPECTREParser::SAVE)
      | (1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128)))) != 0) || _la == SPECTREParser::ID) {
      setState(1663);
      component_attribute();
      setState(1668);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1675);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NL: {
        setState(1670); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1669);
                  match(SPECTREParser::NL);
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1672); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 294, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::EOF: {
        setState(1674);
        match(SPECTREParser::EOF);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Component_idContext ------------------------------------------------------------------

SPECTREParser::Component_idContext::Component_idContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Component_idContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}


size_t SPECTREParser::Component_idContext::getRuleIndex() const {
  return SPECTREParser::RuleComponent_id;
}

void SPECTREParser::Component_idContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComponent_id(this);
}

void SPECTREParser::Component_idContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComponent_id(this);
}


antlrcpp::Any SPECTREParser::Component_idContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitComponent_id(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Component_idContext* SPECTREParser::component_id() {
  Component_idContext *_localctx = _tracker.createInstance<Component_idContext>(_ctx, getState());
  enterRule(_localctx, 196, SPECTREParser::RuleComponent_id);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1677);
    match(SPECTREParser::ID);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Component_connectionContext ------------------------------------------------------------------

SPECTREParser::Component_connectionContext::Component_connectionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Component_connectionContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Component_connectionContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

std::vector<SPECTREParser::Node_list_itemContext *> SPECTREParser::Component_connectionContext::node_list_item() {
  return getRuleContexts<SPECTREParser::Node_list_itemContext>();
}

SPECTREParser::Node_list_itemContext* SPECTREParser::Component_connectionContext::node_list_item(size_t i) {
  return getRuleContext<SPECTREParser::Node_list_itemContext>(i);
}

SPECTREParser::Component_masterContext* SPECTREParser::Component_connectionContext::component_master() {
  return getRuleContext<SPECTREParser::Component_masterContext>(0);
}

std::vector<SPECTREParser::Component_termContext *> SPECTREParser::Component_connectionContext::component_term() {
  return getRuleContexts<SPECTREParser::Component_termContext>();
}

SPECTREParser::Component_termContext* SPECTREParser::Component_connectionContext::component_term(size_t i) {
  return getRuleContext<SPECTREParser::Component_termContext>(i);
}


size_t SPECTREParser::Component_connectionContext::getRuleIndex() const {
  return SPECTREParser::RuleComponent_connection;
}

void SPECTREParser::Component_connectionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComponent_connection(this);
}

void SPECTREParser::Component_connectionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComponent_connection(this);
}


antlrcpp::Any SPECTREParser::Component_connectionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitComponent_connection(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Component_connectionContext* SPECTREParser::component_connection() {
  Component_connectionContext *_localctx = _tracker.createInstance<Component_connectionContext>(_ctx, getState());
  enterRule(_localctx, 198, SPECTREParser::RuleComponent_connection);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1695);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::OPEN_ROUND: {
        enterOuterAlt(_localctx, 1);
        setState(1679);
        match(SPECTREParser::OPEN_ROUND);
        setState(1683);
        _errHandler->sync(this);
        _la = _input->LA(1);
        while (_la == SPECTREParser::NUMBER

        || _la == SPECTREParser::ID) {
          setState(1680);
          node_list_item();
          setState(1685);
          _errHandler->sync(this);
          _la = _input->LA(1);
        }
        setState(1686);
        match(SPECTREParser::CLOSE_ROUND);
        setState(1688);
        _errHandler->sync(this);

        switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 297, _ctx)) {
        case 1: {
          setState(1687);
          component_master();
          break;
        }

        }
        break;
      }

      case SPECTREParser::A2D:
      case SPECTREParser::B3SOIPD:
      case SPECTREParser::BJT:
      case SPECTREParser::BJT301:
      case SPECTREParser::BJT500:
      case SPECTREParser::BJT503:
      case SPECTREParser::BJT504:
      case SPECTREParser::BJT504T:
      case SPECTREParser::BSIM1:
      case SPECTREParser::BSIM2:
      case SPECTREParser::BSIM3:
      case SPECTREParser::BSIM3V3:
      case SPECTREParser::BSIM4:
      case SPECTREParser::BSIMSOI:
      case SPECTREParser::BTASOI:
      case SPECTREParser::CAPACITOR:
      case SPECTREParser::CCCS:
      case SPECTREParser::CCVS:
      case SPECTREParser::CKTROM:
      case SPECTREParser::CORE:
      case SPECTREParser::D2A:
      case SPECTREParser::DELAY:
      case SPECTREParser::DIO500:
      case SPECTREParser::DIODE:
      case SPECTREParser::EKV:
      case SPECTREParser::FOURIER:
      case SPECTREParser::GAAS:
      case SPECTREParser::HBT:
      case SPECTREParser::HISIM:
      case SPECTREParser::HVMOS:
      case SPECTREParser::INDUCTOR:
      case SPECTREParser::INTCAP:
      case SPECTREParser::IPROBE:
      case SPECTREParser::ISOURCE:
      case SPECTREParser::JFET:
      case SPECTREParser::JUNCAP:
      case SPECTREParser::MISNAN:
      case SPECTREParser::MOS11011:
      case SPECTREParser::MOS11010:
      case SPECTREParser::MOS3002:
      case SPECTREParser::MOS3100:
      case SPECTREParser::MOS1000:
      case SPECTREParser::MOS1100:
      case SPECTREParser::MUTUAL_INDUCTOR:
      case SPECTREParser::MSLINE:
      case SPECTREParser::MTLINE:
      case SPECTREParser::MOS705:
      case SPECTREParser::MOS902:
      case SPECTREParser::MOS903:
      case SPECTREParser::MOS30:
      case SPECTREParser::MOS40:
      case SPECTREParser::MOS15:
      case SPECTREParser::MOS0:
      case SPECTREParser::MOS1:
      case SPECTREParser::MOS2:
      case SPECTREParser::MOS3:
      case SPECTREParser::NODCAP:
      case SPECTREParser::NODE:
      case SPECTREParser::NPORT:
      case SPECTREParser::PARAMTEST:
      case SPECTREParser::PCCCS:
      case SPECTREParser::PCCVS:
      case SPECTREParser::PHY_RES:
      case SPECTREParser::PORT:
      case SPECTREParser::PSITFT:
      case SPECTREParser::PVCCS:
      case SPECTREParser::PVCVS:
      case SPECTREParser::QUANTITY:
      case SPECTREParser::RDIFF:
      case SPECTREParser::RELAY:
      case SPECTREParser::RESISTOR:
      case SPECTREParser::SCCCS:
      case SPECTREParser::SCCVS:
      case SPECTREParser::SVCCS:
      case SPECTREParser::SVCVS:
      case SPECTREParser::SWITCH:
      case SPECTREParser::TLINE:
      case SPECTREParser::TOM2:
      case SPECTREParser::TOM3:
      case SPECTREParser::TRANSFORMER:
      case SPECTREParser::VBIC:
      case SPECTREParser::VCCS:
      case SPECTREParser::VCVS:
      case SPECTREParser::VSOURCE:
      case SPECTREParser::WINDING:
      case SPECTREParser::ZCCCS:
      case SPECTREParser::ZCCVS:
      case SPECTREParser::ZVCCS:
      case SPECTREParser::ZVCVS:
      case SPECTREParser::BSOURCE:
      case SPECTREParser::NUMBER:
      case SPECTREParser::ID: {
        enterOuterAlt(_localctx, 2);
        setState(1691); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1690);
                  component_term();
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1693); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 298, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Component_termContext ------------------------------------------------------------------

SPECTREParser::Component_termContext::Component_termContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::NodeContext* SPECTREParser::Component_termContext::node() {
  return getRuleContext<SPECTREParser::NodeContext>(0);
}

SPECTREParser::Component_typeContext* SPECTREParser::Component_termContext::component_type() {
  return getRuleContext<SPECTREParser::Component_typeContext>(0);
}


size_t SPECTREParser::Component_termContext::getRuleIndex() const {
  return SPECTREParser::RuleComponent_term;
}

void SPECTREParser::Component_termContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComponent_term(this);
}

void SPECTREParser::Component_termContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComponent_term(this);
}


antlrcpp::Any SPECTREParser::Component_termContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitComponent_term(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Component_termContext* SPECTREParser::component_term() {
  Component_termContext *_localctx = _tracker.createInstance<Component_termContext>(_ctx, getState());
  enterRule(_localctx, 200, SPECTREParser::RuleComponent_term);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1699);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NUMBER:
      case SPECTREParser::ID: {
        enterOuterAlt(_localctx, 1);
        setState(1697);
        node();
        break;
      }

      case SPECTREParser::A2D:
      case SPECTREParser::B3SOIPD:
      case SPECTREParser::BJT:
      case SPECTREParser::BJT301:
      case SPECTREParser::BJT500:
      case SPECTREParser::BJT503:
      case SPECTREParser::BJT504:
      case SPECTREParser::BJT504T:
      case SPECTREParser::BSIM1:
      case SPECTREParser::BSIM2:
      case SPECTREParser::BSIM3:
      case SPECTREParser::BSIM3V3:
      case SPECTREParser::BSIM4:
      case SPECTREParser::BSIMSOI:
      case SPECTREParser::BTASOI:
      case SPECTREParser::CAPACITOR:
      case SPECTREParser::CCCS:
      case SPECTREParser::CCVS:
      case SPECTREParser::CKTROM:
      case SPECTREParser::CORE:
      case SPECTREParser::D2A:
      case SPECTREParser::DELAY:
      case SPECTREParser::DIO500:
      case SPECTREParser::DIODE:
      case SPECTREParser::EKV:
      case SPECTREParser::FOURIER:
      case SPECTREParser::GAAS:
      case SPECTREParser::HBT:
      case SPECTREParser::HISIM:
      case SPECTREParser::HVMOS:
      case SPECTREParser::INDUCTOR:
      case SPECTREParser::INTCAP:
      case SPECTREParser::IPROBE:
      case SPECTREParser::ISOURCE:
      case SPECTREParser::JFET:
      case SPECTREParser::JUNCAP:
      case SPECTREParser::MISNAN:
      case SPECTREParser::MOS11011:
      case SPECTREParser::MOS11010:
      case SPECTREParser::MOS3002:
      case SPECTREParser::MOS3100:
      case SPECTREParser::MOS1000:
      case SPECTREParser::MOS1100:
      case SPECTREParser::MUTUAL_INDUCTOR:
      case SPECTREParser::MSLINE:
      case SPECTREParser::MTLINE:
      case SPECTREParser::MOS705:
      case SPECTREParser::MOS902:
      case SPECTREParser::MOS903:
      case SPECTREParser::MOS30:
      case SPECTREParser::MOS40:
      case SPECTREParser::MOS15:
      case SPECTREParser::MOS0:
      case SPECTREParser::MOS1:
      case SPECTREParser::MOS2:
      case SPECTREParser::MOS3:
      case SPECTREParser::NODCAP:
      case SPECTREParser::NODE:
      case SPECTREParser::NPORT:
      case SPECTREParser::PARAMTEST:
      case SPECTREParser::PCCCS:
      case SPECTREParser::PCCVS:
      case SPECTREParser::PHY_RES:
      case SPECTREParser::PORT:
      case SPECTREParser::PSITFT:
      case SPECTREParser::PVCCS:
      case SPECTREParser::PVCVS:
      case SPECTREParser::QUANTITY:
      case SPECTREParser::RDIFF:
      case SPECTREParser::RELAY:
      case SPECTREParser::RESISTOR:
      case SPECTREParser::SCCCS:
      case SPECTREParser::SCCVS:
      case SPECTREParser::SVCCS:
      case SPECTREParser::SVCVS:
      case SPECTREParser::SWITCH:
      case SPECTREParser::TLINE:
      case SPECTREParser::TOM2:
      case SPECTREParser::TOM3:
      case SPECTREParser::TRANSFORMER:
      case SPECTREParser::VBIC:
      case SPECTREParser::VCCS:
      case SPECTREParser::VCVS:
      case SPECTREParser::VSOURCE:
      case SPECTREParser::WINDING:
      case SPECTREParser::ZCCCS:
      case SPECTREParser::ZCCVS:
      case SPECTREParser::ZVCCS:
      case SPECTREParser::ZVCVS:
      case SPECTREParser::BSOURCE: {
        enterOuterAlt(_localctx, 2);
        setState(1698);
        component_type();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Component_masterContext ------------------------------------------------------------------

SPECTREParser::Component_masterContext::Component_masterContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Component_masterContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

SPECTREParser::Component_typeContext* SPECTREParser::Component_masterContext::component_type() {
  return getRuleContext<SPECTREParser::Component_typeContext>(0);
}


size_t SPECTREParser::Component_masterContext::getRuleIndex() const {
  return SPECTREParser::RuleComponent_master;
}

void SPECTREParser::Component_masterContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComponent_master(this);
}

void SPECTREParser::Component_masterContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComponent_master(this);
}


antlrcpp::Any SPECTREParser::Component_masterContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitComponent_master(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Component_masterContext* SPECTREParser::component_master() {
  Component_masterContext *_localctx = _tracker.createInstance<Component_masterContext>(_ctx, getState());
  enterRule(_localctx, 202, SPECTREParser::RuleComponent_master);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1703);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::ID: {
        enterOuterAlt(_localctx, 1);
        setState(1701);
        match(SPECTREParser::ID);
        break;
      }

      case SPECTREParser::A2D:
      case SPECTREParser::B3SOIPD:
      case SPECTREParser::BJT:
      case SPECTREParser::BJT301:
      case SPECTREParser::BJT500:
      case SPECTREParser::BJT503:
      case SPECTREParser::BJT504:
      case SPECTREParser::BJT504T:
      case SPECTREParser::BSIM1:
      case SPECTREParser::BSIM2:
      case SPECTREParser::BSIM3:
      case SPECTREParser::BSIM3V3:
      case SPECTREParser::BSIM4:
      case SPECTREParser::BSIMSOI:
      case SPECTREParser::BTASOI:
      case SPECTREParser::CAPACITOR:
      case SPECTREParser::CCCS:
      case SPECTREParser::CCVS:
      case SPECTREParser::CKTROM:
      case SPECTREParser::CORE:
      case SPECTREParser::D2A:
      case SPECTREParser::DELAY:
      case SPECTREParser::DIO500:
      case SPECTREParser::DIODE:
      case SPECTREParser::EKV:
      case SPECTREParser::FOURIER:
      case SPECTREParser::GAAS:
      case SPECTREParser::HBT:
      case SPECTREParser::HISIM:
      case SPECTREParser::HVMOS:
      case SPECTREParser::INDUCTOR:
      case SPECTREParser::INTCAP:
      case SPECTREParser::IPROBE:
      case SPECTREParser::ISOURCE:
      case SPECTREParser::JFET:
      case SPECTREParser::JUNCAP:
      case SPECTREParser::MISNAN:
      case SPECTREParser::MOS11011:
      case SPECTREParser::MOS11010:
      case SPECTREParser::MOS3002:
      case SPECTREParser::MOS3100:
      case SPECTREParser::MOS1000:
      case SPECTREParser::MOS1100:
      case SPECTREParser::MUTUAL_INDUCTOR:
      case SPECTREParser::MSLINE:
      case SPECTREParser::MTLINE:
      case SPECTREParser::MOS705:
      case SPECTREParser::MOS902:
      case SPECTREParser::MOS903:
      case SPECTREParser::MOS30:
      case SPECTREParser::MOS40:
      case SPECTREParser::MOS15:
      case SPECTREParser::MOS0:
      case SPECTREParser::MOS1:
      case SPECTREParser::MOS2:
      case SPECTREParser::MOS3:
      case SPECTREParser::NODCAP:
      case SPECTREParser::NODE:
      case SPECTREParser::NPORT:
      case SPECTREParser::PARAMTEST:
      case SPECTREParser::PCCCS:
      case SPECTREParser::PCCVS:
      case SPECTREParser::PHY_RES:
      case SPECTREParser::PORT:
      case SPECTREParser::PSITFT:
      case SPECTREParser::PVCCS:
      case SPECTREParser::PVCVS:
      case SPECTREParser::QUANTITY:
      case SPECTREParser::RDIFF:
      case SPECTREParser::RELAY:
      case SPECTREParser::RESISTOR:
      case SPECTREParser::SCCCS:
      case SPECTREParser::SCCVS:
      case SPECTREParser::SVCCS:
      case SPECTREParser::SVCVS:
      case SPECTREParser::SWITCH:
      case SPECTREParser::TLINE:
      case SPECTREParser::TOM2:
      case SPECTREParser::TOM3:
      case SPECTREParser::TRANSFORMER:
      case SPECTREParser::VBIC:
      case SPECTREParser::VCCS:
      case SPECTREParser::VCVS:
      case SPECTREParser::VSOURCE:
      case SPECTREParser::WINDING:
      case SPECTREParser::ZCCCS:
      case SPECTREParser::ZCCVS:
      case SPECTREParser::ZVCCS:
      case SPECTREParser::ZVCVS:
      case SPECTREParser::BSOURCE: {
        enterOuterAlt(_localctx, 2);
        setState(1702);
        component_type();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Component_attributeContext ------------------------------------------------------------------

SPECTREParser::Component_attributeContext::Component_attributeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Parameter_assignContext* SPECTREParser::Component_attributeContext::parameter_assign() {
  return getRuleContext<SPECTREParser::Parameter_assignContext>(0);
}

SPECTREParser::Component_value_listContext* SPECTREParser::Component_attributeContext::component_value_list() {
  return getRuleContext<SPECTREParser::Component_value_listContext>(0);
}


size_t SPECTREParser::Component_attributeContext::getRuleIndex() const {
  return SPECTREParser::RuleComponent_attribute;
}

void SPECTREParser::Component_attributeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComponent_attribute(this);
}

void SPECTREParser::Component_attributeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComponent_attribute(this);
}


antlrcpp::Any SPECTREParser::Component_attributeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitComponent_attribute(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Component_attributeContext* SPECTREParser::component_attribute() {
  Component_attributeContext *_localctx = _tracker.createInstance<Component_attributeContext>(_ctx, getState());
  enterRule(_localctx, 204, SPECTREParser::RuleComponent_attribute);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1707);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 302, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1705);
      parameter_assign();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1706);
      component_value_list();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Component_value_listContext ------------------------------------------------------------------

SPECTREParser::Component_value_listContext::Component_value_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::PWL() {
  return getToken(SPECTREParser::PWL, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::SIN() {
  return getToken(SPECTREParser::SIN, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::SFFM() {
  return getToken(SPECTREParser::SFFM, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::PULSE() {
  return getToken(SPECTREParser::PULSE, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::WAVE() {
  return getToken(SPECTREParser::WAVE, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::COEFFS() {
  return getToken(SPECTREParser::COEFFS, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::EQUAL() {
  return getToken(SPECTREParser::EQUAL, 0);
}

std::vector<SPECTREParser::Array_itemContext *> SPECTREParser::Component_value_listContext::array_item() {
  return getRuleContexts<SPECTREParser::Array_itemContext>();
}

SPECTREParser::Array_itemContext* SPECTREParser::Component_value_listContext::array_item(size_t i) {
  return getRuleContext<SPECTREParser::Array_itemContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::Component_value_listContext::COMMA() {
  return getTokens(SPECTREParser::COMMA);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::COMMA(size_t i) {
  return getToken(SPECTREParser::COMMA, i);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::OPEN_SQUARE() {
  return getToken(SPECTREParser::OPEN_SQUARE, 0);
}

tree::TerminalNode* SPECTREParser::Component_value_listContext::CLOSE_SQUARE() {
  return getToken(SPECTREParser::CLOSE_SQUARE, 0);
}


size_t SPECTREParser::Component_value_listContext::getRuleIndex() const {
  return SPECTREParser::RuleComponent_value_list;
}

void SPECTREParser::Component_value_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComponent_value_list(this);
}

void SPECTREParser::Component_value_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComponent_value_list(this);
}


antlrcpp::Any SPECTREParser::Component_value_listContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitComponent_value_list(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Component_value_listContext* SPECTREParser::component_value_list() {
  Component_value_listContext *_localctx = _tracker.createInstance<Component_value_listContext>(_ctx, getState());
  enterRule(_localctx, 206, SPECTREParser::RuleComponent_value_list);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1739);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 309, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1709);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << SPECTREParser::WAVE)
        | (1ULL << SPECTREParser::PWL)
        | (1ULL << SPECTREParser::SIN)
        | (1ULL << SPECTREParser::SFFM)
        | (1ULL << SPECTREParser::PULSE)
        | (1ULL << SPECTREParser::COEFFS))) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(1711);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == SPECTREParser::EQUAL) {
        setState(1710);
        match(SPECTREParser::EQUAL);
      }
      setState(1713);
      match(SPECTREParser::OPEN_ROUND);
      setState(1720);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << SPECTREParser::ALTER)
        | (1ULL << SPECTREParser::ALTERGROUP)
        | (1ULL << SPECTREParser::OPTIONS)
        | (1ULL << SPECTREParser::SET)
        | (1ULL << SPECTREParser::SHELL)
        | (1ULL << SPECTREParser::INFO)
        | (1ULL << SPECTREParser::NODESET)
        | (1ULL << SPECTREParser::IC)
        | (1ULL << SPECTREParser::ASSERT)
        | (1ULL << SPECTREParser::CHECK)
        | (1ULL << SPECTREParser::LANGUAGE)
        | (1ULL << SPECTREParser::PORTS)
        | (1ULL << SPECTREParser::WAVE)
        | (1ULL << SPECTREParser::PWL)
        | (1ULL << SPECTREParser::SIN)
        | (1ULL << SPECTREParser::SFFM)
        | (1ULL << SPECTREParser::PULSE)
        | (1ULL << SPECTREParser::COEFFS)
        | (1ULL << SPECTREParser::INSENSITIVE)
        | (1ULL << SPECTREParser::IF)
        | (1ULL << SPECTREParser::ELSE)
        | (1ULL << SPECTREParser::PARAMETERS)
        | (1ULL << SPECTREParser::ANALOGMODEL)
        | (1ULL << SPECTREParser::CHECKPOINT)
        | (1ULL << SPECTREParser::SPECTRE)
        | (1ULL << SPECTREParser::SPICE)
        | (1ULL << SPECTREParser::STATISTICS)
        | (1ULL << SPECTREParser::PROCESS)
        | (1ULL << SPECTREParser::CORRELATE)
        | (1ULL << SPECTREParser::TRUNCATE)
        | (1ULL << SPECTREParser::MISMATCH)
        | (1ULL << SPECTREParser::VARY)
        | (1ULL << SPECTREParser::RELIABILITY)
        | (1ULL << SPECTREParser::AC)
        | (1ULL << SPECTREParser::ACMATCH)
        | (1ULL << SPECTREParser::DC)
        | (1ULL << SPECTREParser::DCMATCH)
        | (1ULL << SPECTREParser::ENVLP)
        | (1ULL << SPECTREParser::SP)
        | (1ULL << SPECTREParser::STB)
        | (1ULL << SPECTREParser::SWEEP)
        | (1ULL << SPECTREParser::TDR)
        | (1ULL << SPECTREParser::TRAN)
        | (1ULL << SPECTREParser::XF)
        | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
        | (1ULL << (SPECTREParser::PNOISE - 64))
        | (1ULL << (SPECTREParser::PSP - 64))
        | (1ULL << (SPECTREParser::PSS - 64))
        | (1ULL << (SPECTREParser::PXF - 64))
        | (1ULL << (SPECTREParser::PZ - 64))
        | (1ULL << (SPECTREParser::QPAC - 64))
        | (1ULL << (SPECTREParser::QPNOISE - 64))
        | (1ULL << (SPECTREParser::QPSP - 64))
        | (1ULL << (SPECTREParser::QPSS - 64))
        | (1ULL << (SPECTREParser::QPXF - 64))
        | (1ULL << (SPECTREParser::SENS - 64))
        | (1ULL << (SPECTREParser::MONTECARLO - 64))
        | (1ULL << (SPECTREParser::NOISE - 64))
        | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
        | (1ULL << (SPECTREParser::A2D - 64))
        | (1ULL << (SPECTREParser::B3SOIPD - 64))
        | (1ULL << (SPECTREParser::BJT - 64))
        | (1ULL << (SPECTREParser::BJT301 - 64))
        | (1ULL << (SPECTREParser::BJT500 - 64))
        | (1ULL << (SPECTREParser::BJT503 - 64))
        | (1ULL << (SPECTREParser::BJT504 - 64))
        | (1ULL << (SPECTREParser::BJT504T - 64))
        | (1ULL << (SPECTREParser::BSIM1 - 64))
        | (1ULL << (SPECTREParser::BSIM2 - 64))
        | (1ULL << (SPECTREParser::BSIM3 - 64))
        | (1ULL << (SPECTREParser::BSIM3V3 - 64))
        | (1ULL << (SPECTREParser::BSIM4 - 64))
        | (1ULL << (SPECTREParser::BSIMSOI - 64))
        | (1ULL << (SPECTREParser::BTASOI - 64))
        | (1ULL << (SPECTREParser::CAPACITOR - 64))
        | (1ULL << (SPECTREParser::CCCS - 64))
        | (1ULL << (SPECTREParser::CCVS - 64))
        | (1ULL << (SPECTREParser::CKTROM - 64))
        | (1ULL << (SPECTREParser::CORE - 64))
        | (1ULL << (SPECTREParser::D2A - 64))
        | (1ULL << (SPECTREParser::DELAY - 64))
        | (1ULL << (SPECTREParser::DIO500 - 64))
        | (1ULL << (SPECTREParser::DIODE - 64))
        | (1ULL << (SPECTREParser::EKV - 64))
        | (1ULL << (SPECTREParser::FOURIER - 64))
        | (1ULL << (SPECTREParser::GAAS - 64))
        | (1ULL << (SPECTREParser::HBT - 64))
        | (1ULL << (SPECTREParser::HISIM - 64))
        | (1ULL << (SPECTREParser::HVMOS - 64))
        | (1ULL << (SPECTREParser::INDUCTOR - 64))
        | (1ULL << (SPECTREParser::INTCAP - 64))
        | (1ULL << (SPECTREParser::IPROBE - 64))
        | (1ULL << (SPECTREParser::ISOURCE - 64))
        | (1ULL << (SPECTREParser::JFET - 64))
        | (1ULL << (SPECTREParser::JUNCAP - 64))
        | (1ULL << (SPECTREParser::MISNAN - 64))
        | (1ULL << (SPECTREParser::MOS11011 - 64))
        | (1ULL << (SPECTREParser::MOS11010 - 64))
        | (1ULL << (SPECTREParser::MOS3002 - 64))
        | (1ULL << (SPECTREParser::MOS3100 - 64))
        | (1ULL << (SPECTREParser::MOS1000 - 64))
        | (1ULL << (SPECTREParser::MOS1100 - 64))
        | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
        | (1ULL << (SPECTREParser::MSLINE - 64))
        | (1ULL << (SPECTREParser::MTLINE - 64))
        | (1ULL << (SPECTREParser::MOS705 - 64))
        | (1ULL << (SPECTREParser::MOS902 - 64))
        | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
        | (1ULL << (SPECTREParser::MOS40 - 128))
        | (1ULL << (SPECTREParser::MOS15 - 128))
        | (1ULL << (SPECTREParser::MOS0 - 128))
        | (1ULL << (SPECTREParser::MOS1 - 128))
        | (1ULL << (SPECTREParser::MOS2 - 128))
        | (1ULL << (SPECTREParser::MOS3 - 128))
        | (1ULL << (SPECTREParser::NODCAP - 128))
        | (1ULL << (SPECTREParser::NODE - 128))
        | (1ULL << (SPECTREParser::NPORT - 128))
        | (1ULL << (SPECTREParser::PARAMTEST - 128))
        | (1ULL << (SPECTREParser::PCCCS - 128))
        | (1ULL << (SPECTREParser::PCCVS - 128))
        | (1ULL << (SPECTREParser::PHY_RES - 128))
        | (1ULL << (SPECTREParser::PORT - 128))
        | (1ULL << (SPECTREParser::PSITFT - 128))
        | (1ULL << (SPECTREParser::PVCCS - 128))
        | (1ULL << (SPECTREParser::PVCVS - 128))
        | (1ULL << (SPECTREParser::QUANTITY - 128))
        | (1ULL << (SPECTREParser::RDIFF - 128))
        | (1ULL << (SPECTREParser::RELAY - 128))
        | (1ULL << (SPECTREParser::RESISTOR - 128))
        | (1ULL << (SPECTREParser::SCCCS - 128))
        | (1ULL << (SPECTREParser::SCCVS - 128))
        | (1ULL << (SPECTREParser::SVCCS - 128))
        | (1ULL << (SPECTREParser::SVCVS - 128))
        | (1ULL << (SPECTREParser::SWITCH - 128))
        | (1ULL << (SPECTREParser::TLINE - 128))
        | (1ULL << (SPECTREParser::TOM2 - 128))
        | (1ULL << (SPECTREParser::TOM3 - 128))
        | (1ULL << (SPECTREParser::TRANSFORMER - 128))
        | (1ULL << (SPECTREParser::VBIC - 128))
        | (1ULL << (SPECTREParser::VCCS - 128))
        | (1ULL << (SPECTREParser::VCVS - 128))
        | (1ULL << (SPECTREParser::VSOURCE - 128))
        | (1ULL << (SPECTREParser::WINDING - 128))
        | (1ULL << (SPECTREParser::ZCCCS - 128))
        | (1ULL << (SPECTREParser::ZCCVS - 128))
        | (1ULL << (SPECTREParser::ZVCCS - 128))
        | (1ULL << (SPECTREParser::ZVCVS - 128))
        | (1ULL << (SPECTREParser::BSOURCE - 128))
        | (1ULL << (SPECTREParser::PLUS - 128))
        | (1ULL << (SPECTREParser::MINUS - 128)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
        | (1ULL << (SPECTREParser::NUMBER - 192))
        | (1ULL << (SPECTREParser::ID - 192))
        | (1ULL << (SPECTREParser::STRING - 192))
        | (1ULL << (SPECTREParser::PERCENTAGE - 192)))) != 0)) {
        setState(1714);
        array_item();
        setState(1716);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == SPECTREParser::COMMA) {
          setState(1715);
          match(SPECTREParser::COMMA);
        }
        setState(1722);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(1723);
      match(SPECTREParser::CLOSE_ROUND);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1724);
      _la = _input->LA(1);
      if (!((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << SPECTREParser::WAVE)
        | (1ULL << SPECTREParser::PWL)
        | (1ULL << SPECTREParser::SIN)
        | (1ULL << SPECTREParser::SFFM)
        | (1ULL << SPECTREParser::PULSE)
        | (1ULL << SPECTREParser::COEFFS))) != 0))) {
      _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(1726);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == SPECTREParser::EQUAL) {
        setState(1725);
        match(SPECTREParser::EQUAL);
      }
      setState(1728);
      match(SPECTREParser::OPEN_SQUARE);
      setState(1735);
      _errHandler->sync(this);
      _la = _input->LA(1);
      while ((((_la & ~ 0x3fULL) == 0) &&
        ((1ULL << _la) & ((1ULL << SPECTREParser::ALTER)
        | (1ULL << SPECTREParser::ALTERGROUP)
        | (1ULL << SPECTREParser::OPTIONS)
        | (1ULL << SPECTREParser::SET)
        | (1ULL << SPECTREParser::SHELL)
        | (1ULL << SPECTREParser::INFO)
        | (1ULL << SPECTREParser::NODESET)
        | (1ULL << SPECTREParser::IC)
        | (1ULL << SPECTREParser::ASSERT)
        | (1ULL << SPECTREParser::CHECK)
        | (1ULL << SPECTREParser::LANGUAGE)
        | (1ULL << SPECTREParser::PORTS)
        | (1ULL << SPECTREParser::WAVE)
        | (1ULL << SPECTREParser::PWL)
        | (1ULL << SPECTREParser::SIN)
        | (1ULL << SPECTREParser::SFFM)
        | (1ULL << SPECTREParser::PULSE)
        | (1ULL << SPECTREParser::COEFFS)
        | (1ULL << SPECTREParser::INSENSITIVE)
        | (1ULL << SPECTREParser::IF)
        | (1ULL << SPECTREParser::ELSE)
        | (1ULL << SPECTREParser::PARAMETERS)
        | (1ULL << SPECTREParser::ANALOGMODEL)
        | (1ULL << SPECTREParser::CHECKPOINT)
        | (1ULL << SPECTREParser::SPECTRE)
        | (1ULL << SPECTREParser::SPICE)
        | (1ULL << SPECTREParser::STATISTICS)
        | (1ULL << SPECTREParser::PROCESS)
        | (1ULL << SPECTREParser::CORRELATE)
        | (1ULL << SPECTREParser::TRUNCATE)
        | (1ULL << SPECTREParser::MISMATCH)
        | (1ULL << SPECTREParser::VARY)
        | (1ULL << SPECTREParser::RELIABILITY)
        | (1ULL << SPECTREParser::AC)
        | (1ULL << SPECTREParser::ACMATCH)
        | (1ULL << SPECTREParser::DC)
        | (1ULL << SPECTREParser::DCMATCH)
        | (1ULL << SPECTREParser::ENVLP)
        | (1ULL << SPECTREParser::SP)
        | (1ULL << SPECTREParser::STB)
        | (1ULL << SPECTREParser::SWEEP)
        | (1ULL << SPECTREParser::TDR)
        | (1ULL << SPECTREParser::TRAN)
        | (1ULL << SPECTREParser::XF)
        | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
        | (1ULL << (SPECTREParser::PNOISE - 64))
        | (1ULL << (SPECTREParser::PSP - 64))
        | (1ULL << (SPECTREParser::PSS - 64))
        | (1ULL << (SPECTREParser::PXF - 64))
        | (1ULL << (SPECTREParser::PZ - 64))
        | (1ULL << (SPECTREParser::QPAC - 64))
        | (1ULL << (SPECTREParser::QPNOISE - 64))
        | (1ULL << (SPECTREParser::QPSP - 64))
        | (1ULL << (SPECTREParser::QPSS - 64))
        | (1ULL << (SPECTREParser::QPXF - 64))
        | (1ULL << (SPECTREParser::SENS - 64))
        | (1ULL << (SPECTREParser::MONTECARLO - 64))
        | (1ULL << (SPECTREParser::NOISE - 64))
        | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
        | (1ULL << (SPECTREParser::A2D - 64))
        | (1ULL << (SPECTREParser::B3SOIPD - 64))
        | (1ULL << (SPECTREParser::BJT - 64))
        | (1ULL << (SPECTREParser::BJT301 - 64))
        | (1ULL << (SPECTREParser::BJT500 - 64))
        | (1ULL << (SPECTREParser::BJT503 - 64))
        | (1ULL << (SPECTREParser::BJT504 - 64))
        | (1ULL << (SPECTREParser::BJT504T - 64))
        | (1ULL << (SPECTREParser::BSIM1 - 64))
        | (1ULL << (SPECTREParser::BSIM2 - 64))
        | (1ULL << (SPECTREParser::BSIM3 - 64))
        | (1ULL << (SPECTREParser::BSIM3V3 - 64))
        | (1ULL << (SPECTREParser::BSIM4 - 64))
        | (1ULL << (SPECTREParser::BSIMSOI - 64))
        | (1ULL << (SPECTREParser::BTASOI - 64))
        | (1ULL << (SPECTREParser::CAPACITOR - 64))
        | (1ULL << (SPECTREParser::CCCS - 64))
        | (1ULL << (SPECTREParser::CCVS - 64))
        | (1ULL << (SPECTREParser::CKTROM - 64))
        | (1ULL << (SPECTREParser::CORE - 64))
        | (1ULL << (SPECTREParser::D2A - 64))
        | (1ULL << (SPECTREParser::DELAY - 64))
        | (1ULL << (SPECTREParser::DIO500 - 64))
        | (1ULL << (SPECTREParser::DIODE - 64))
        | (1ULL << (SPECTREParser::EKV - 64))
        | (1ULL << (SPECTREParser::FOURIER - 64))
        | (1ULL << (SPECTREParser::GAAS - 64))
        | (1ULL << (SPECTREParser::HBT - 64))
        | (1ULL << (SPECTREParser::HISIM - 64))
        | (1ULL << (SPECTREParser::HVMOS - 64))
        | (1ULL << (SPECTREParser::INDUCTOR - 64))
        | (1ULL << (SPECTREParser::INTCAP - 64))
        | (1ULL << (SPECTREParser::IPROBE - 64))
        | (1ULL << (SPECTREParser::ISOURCE - 64))
        | (1ULL << (SPECTREParser::JFET - 64))
        | (1ULL << (SPECTREParser::JUNCAP - 64))
        | (1ULL << (SPECTREParser::MISNAN - 64))
        | (1ULL << (SPECTREParser::MOS11011 - 64))
        | (1ULL << (SPECTREParser::MOS11010 - 64))
        | (1ULL << (SPECTREParser::MOS3002 - 64))
        | (1ULL << (SPECTREParser::MOS3100 - 64))
        | (1ULL << (SPECTREParser::MOS1000 - 64))
        | (1ULL << (SPECTREParser::MOS1100 - 64))
        | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
        | (1ULL << (SPECTREParser::MSLINE - 64))
        | (1ULL << (SPECTREParser::MTLINE - 64))
        | (1ULL << (SPECTREParser::MOS705 - 64))
        | (1ULL << (SPECTREParser::MOS902 - 64))
        | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
        | (1ULL << (SPECTREParser::MOS40 - 128))
        | (1ULL << (SPECTREParser::MOS15 - 128))
        | (1ULL << (SPECTREParser::MOS0 - 128))
        | (1ULL << (SPECTREParser::MOS1 - 128))
        | (1ULL << (SPECTREParser::MOS2 - 128))
        | (1ULL << (SPECTREParser::MOS3 - 128))
        | (1ULL << (SPECTREParser::NODCAP - 128))
        | (1ULL << (SPECTREParser::NODE - 128))
        | (1ULL << (SPECTREParser::NPORT - 128))
        | (1ULL << (SPECTREParser::PARAMTEST - 128))
        | (1ULL << (SPECTREParser::PCCCS - 128))
        | (1ULL << (SPECTREParser::PCCVS - 128))
        | (1ULL << (SPECTREParser::PHY_RES - 128))
        | (1ULL << (SPECTREParser::PORT - 128))
        | (1ULL << (SPECTREParser::PSITFT - 128))
        | (1ULL << (SPECTREParser::PVCCS - 128))
        | (1ULL << (SPECTREParser::PVCVS - 128))
        | (1ULL << (SPECTREParser::QUANTITY - 128))
        | (1ULL << (SPECTREParser::RDIFF - 128))
        | (1ULL << (SPECTREParser::RELAY - 128))
        | (1ULL << (SPECTREParser::RESISTOR - 128))
        | (1ULL << (SPECTREParser::SCCCS - 128))
        | (1ULL << (SPECTREParser::SCCVS - 128))
        | (1ULL << (SPECTREParser::SVCCS - 128))
        | (1ULL << (SPECTREParser::SVCVS - 128))
        | (1ULL << (SPECTREParser::SWITCH - 128))
        | (1ULL << (SPECTREParser::TLINE - 128))
        | (1ULL << (SPECTREParser::TOM2 - 128))
        | (1ULL << (SPECTREParser::TOM3 - 128))
        | (1ULL << (SPECTREParser::TRANSFORMER - 128))
        | (1ULL << (SPECTREParser::VBIC - 128))
        | (1ULL << (SPECTREParser::VCCS - 128))
        | (1ULL << (SPECTREParser::VCVS - 128))
        | (1ULL << (SPECTREParser::VSOURCE - 128))
        | (1ULL << (SPECTREParser::WINDING - 128))
        | (1ULL << (SPECTREParser::ZCCCS - 128))
        | (1ULL << (SPECTREParser::ZCCVS - 128))
        | (1ULL << (SPECTREParser::ZVCCS - 128))
        | (1ULL << (SPECTREParser::ZVCVS - 128))
        | (1ULL << (SPECTREParser::BSOURCE - 128))
        | (1ULL << (SPECTREParser::PLUS - 128))
        | (1ULL << (SPECTREParser::MINUS - 128)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
        | (1ULL << (SPECTREParser::NUMBER - 192))
        | (1ULL << (SPECTREParser::ID - 192))
        | (1ULL << (SPECTREParser::STRING - 192))
        | (1ULL << (SPECTREParser::PERCENTAGE - 192)))) != 0)) {
        setState(1729);
        array_item();
        setState(1731);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == SPECTREParser::COMMA) {
          setState(1730);
          match(SPECTREParser::COMMA);
        }
        setState(1737);
        _errHandler->sync(this);
        _la = _input->LA(1);
      }
      setState(1738);
      match(SPECTREParser::CLOSE_SQUARE);
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Node_listContext ------------------------------------------------------------------

SPECTREParser::Node_listContext::Node_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<SPECTREParser::Node_list_itemContext *> SPECTREParser::Node_listContext::node_list_item() {
  return getRuleContexts<SPECTREParser::Node_list_itemContext>();
}

SPECTREParser::Node_list_itemContext* SPECTREParser::Node_listContext::node_list_item(size_t i) {
  return getRuleContext<SPECTREParser::Node_list_itemContext>(i);
}

tree::TerminalNode* SPECTREParser::Node_listContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Node_listContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}


size_t SPECTREParser::Node_listContext::getRuleIndex() const {
  return SPECTREParser::RuleNode_list;
}

void SPECTREParser::Node_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNode_list(this);
}

void SPECTREParser::Node_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNode_list(this);
}


antlrcpp::Any SPECTREParser::Node_listContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNode_list(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Node_listContext* SPECTREParser::node_list() {
  Node_listContext *_localctx = _tracker.createInstance<Node_listContext>(_ctx, getState());
  enterRule(_localctx, 208, SPECTREParser::RuleNode_list);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    setState(1754);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NUMBER:
      case SPECTREParser::ID: {
        enterOuterAlt(_localctx, 1);
        setState(1742); 
        _errHandler->sync(this);
        alt = 1;
        do {
          switch (alt) {
            case 1: {
                  setState(1741);
                  node_list_item();
                  break;
                }

          default:
            throw NoViableAltException(this);
          }
          setState(1744); 
          _errHandler->sync(this);
          alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 310, _ctx);
        } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
        break;
      }

      case SPECTREParser::OPEN_ROUND: {
        enterOuterAlt(_localctx, 2);
        setState(1746);
        match(SPECTREParser::OPEN_ROUND);
        setState(1748); 
        _errHandler->sync(this);
        _la = _input->LA(1);
        do {
          setState(1747);
          node_list_item();
          setState(1750); 
          _errHandler->sync(this);
          _la = _input->LA(1);
        } while (_la == SPECTREParser::NUMBER

        || _la == SPECTREParser::ID);
        setState(1752);
        match(SPECTREParser::CLOSE_ROUND);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Node_list_itemContext ------------------------------------------------------------------

SPECTREParser::Node_list_itemContext::Node_list_itemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::NodeContext* SPECTREParser::Node_list_itemContext::node() {
  return getRuleContext<SPECTREParser::NodeContext>(0);
}

SPECTREParser::Node_mappingContext* SPECTREParser::Node_list_itemContext::node_mapping() {
  return getRuleContext<SPECTREParser::Node_mappingContext>(0);
}

SPECTREParser::Node_branchContext* SPECTREParser::Node_list_itemContext::node_branch() {
  return getRuleContext<SPECTREParser::Node_branchContext>(0);
}


size_t SPECTREParser::Node_list_itemContext::getRuleIndex() const {
  return SPECTREParser::RuleNode_list_item;
}

void SPECTREParser::Node_list_itemContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNode_list_item(this);
}

void SPECTREParser::Node_list_itemContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNode_list_item(this);
}


antlrcpp::Any SPECTREParser::Node_list_itemContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNode_list_item(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Node_list_itemContext* SPECTREParser::node_list_item() {
  Node_list_itemContext *_localctx = _tracker.createInstance<Node_list_itemContext>(_ctx, getState());
  enterRule(_localctx, 210, SPECTREParser::RuleNode_list_item);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1759);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 313, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1756);
      node();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1757);
      node_mapping();
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(1758);
      node_branch();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Node_mappingContext ------------------------------------------------------------------

SPECTREParser::Node_mappingContext::Node_mappingContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<SPECTREParser::NodeContext *> SPECTREParser::Node_mappingContext::node() {
  return getRuleContexts<SPECTREParser::NodeContext>();
}

SPECTREParser::NodeContext* SPECTREParser::Node_mappingContext::node(size_t i) {
  return getRuleContext<SPECTREParser::NodeContext>(i);
}

tree::TerminalNode* SPECTREParser::Node_mappingContext::EQUAL() {
  return getToken(SPECTREParser::EQUAL, 0);
}


size_t SPECTREParser::Node_mappingContext::getRuleIndex() const {
  return SPECTREParser::RuleNode_mapping;
}

void SPECTREParser::Node_mappingContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNode_mapping(this);
}

void SPECTREParser::Node_mappingContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNode_mapping(this);
}


antlrcpp::Any SPECTREParser::Node_mappingContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNode_mapping(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Node_mappingContext* SPECTREParser::node_mapping() {
  Node_mappingContext *_localctx = _tracker.createInstance<Node_mappingContext>(_ctx, getState());
  enterRule(_localctx, 212, SPECTREParser::RuleNode_mapping);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1761);
    node();
    setState(1762);
    match(SPECTREParser::EQUAL);
    setState(1763);
    node();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Node_pairContext ------------------------------------------------------------------

SPECTREParser::Node_pairContext::Node_pairContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<SPECTREParser::NodeContext *> SPECTREParser::Node_pairContext::node() {
  return getRuleContexts<SPECTREParser::NodeContext>();
}

SPECTREParser::NodeContext* SPECTREParser::Node_pairContext::node(size_t i) {
  return getRuleContext<SPECTREParser::NodeContext>(i);
}

tree::TerminalNode* SPECTREParser::Node_pairContext::COMMA() {
  return getToken(SPECTREParser::COMMA, 0);
}


size_t SPECTREParser::Node_pairContext::getRuleIndex() const {
  return SPECTREParser::RuleNode_pair;
}

void SPECTREParser::Node_pairContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNode_pair(this);
}

void SPECTREParser::Node_pairContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNode_pair(this);
}


antlrcpp::Any SPECTREParser::Node_pairContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNode_pair(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Node_pairContext* SPECTREParser::node_pair() {
  Node_pairContext *_localctx = _tracker.createInstance<Node_pairContext>(_ctx, getState());
  enterRule(_localctx, 214, SPECTREParser::RuleNode_pair);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1765);
    node();
    setState(1766);
    match(SPECTREParser::COMMA);
    setState(1767);
    node();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Node_branchContext ------------------------------------------------------------------

SPECTREParser::Node_branchContext::Node_branchContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<SPECTREParser::NodeContext *> SPECTREParser::Node_branchContext::node() {
  return getRuleContexts<SPECTREParser::NodeContext>();
}

SPECTREParser::NodeContext* SPECTREParser::Node_branchContext::node(size_t i) {
  return getRuleContext<SPECTREParser::NodeContext>(i);
}

tree::TerminalNode* SPECTREParser::Node_branchContext::COLON() {
  return getToken(SPECTREParser::COLON, 0);
}


size_t SPECTREParser::Node_branchContext::getRuleIndex() const {
  return SPECTREParser::RuleNode_branch;
}

void SPECTREParser::Node_branchContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNode_branch(this);
}

void SPECTREParser::Node_branchContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNode_branch(this);
}


antlrcpp::Any SPECTREParser::Node_branchContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNode_branch(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Node_branchContext* SPECTREParser::node_branch() {
  Node_branchContext *_localctx = _tracker.createInstance<Node_branchContext>(_ctx, getState());
  enterRule(_localctx, 216, SPECTREParser::RuleNode_branch);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1769);
    node();
    setState(1770);
    match(SPECTREParser::COLON);
    setState(1771);
    node();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- NodeContext ------------------------------------------------------------------

SPECTREParser::NodeContext::NodeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::NodeContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::NodeContext::NUMBER() {
  return getToken(SPECTREParser::NUMBER, 0);
}

tree::TerminalNode* SPECTREParser::NodeContext::DOT() {
  return getToken(SPECTREParser::DOT, 0);
}

SPECTREParser::NodeContext* SPECTREParser::NodeContext::node() {
  return getRuleContext<SPECTREParser::NodeContext>(0);
}


size_t SPECTREParser::NodeContext::getRuleIndex() const {
  return SPECTREParser::RuleNode;
}

void SPECTREParser::NodeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterNode(this);
}

void SPECTREParser::NodeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitNode(this);
}


antlrcpp::Any SPECTREParser::NodeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitNode(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::NodeContext* SPECTREParser::node() {
  NodeContext *_localctx = _tracker.createInstance<NodeContext>(_ctx, getState());
  enterRule(_localctx, 218, SPECTREParser::RuleNode);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1773);
    _la = _input->LA(1);
    if (!(_la == SPECTREParser::NUMBER

    || _la == SPECTREParser::ID)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
    setState(1776);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::DOT) {
      setState(1774);
      match(SPECTREParser::DOT);
      setState(1775);
      node();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- ExpressionContext ------------------------------------------------------------------

SPECTREParser::ExpressionContext::ExpressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}


size_t SPECTREParser::ExpressionContext::getRuleIndex() const {
  return SPECTREParser::RuleExpression;
}

void SPECTREParser::ExpressionContext::copyFrom(ExpressionContext *ctx) {
  ParserRuleContext::copyFrom(ctx);
}

//----------------- ExprParenContext ------------------------------------------------------------------

tree::TerminalNode* SPECTREParser::ExprParenContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

SPECTREParser::ExpressionContext* SPECTREParser::ExprParenContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

tree::TerminalNode* SPECTREParser::ExprParenContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::ExprParenContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::ExprParenContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::ExprParenContext::APEX() {
  return getTokens(SPECTREParser::APEX);
}

tree::TerminalNode* SPECTREParser::ExprParenContext::APEX(size_t i) {
  return getToken(SPECTREParser::APEX, i);
}

SPECTREParser::ExprParenContext::ExprParenContext(ExpressionContext *ctx) { copyFrom(ctx); }

void SPECTREParser::ExprParenContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExprParen(this);
}
void SPECTREParser::ExprParenContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExprParen(this);
}

antlrcpp::Any SPECTREParser::ExprParenContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitExprParen(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ExprAtomContext ------------------------------------------------------------------

SPECTREParser::Expression_atomContext* SPECTREParser::ExprAtomContext::expression_atom() {
  return getRuleContext<SPECTREParser::Expression_atomContext>(0);
}

SPECTREParser::ExprAtomContext::ExprAtomContext(ExpressionContext *ctx) { copyFrom(ctx); }

void SPECTREParser::ExprAtomContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExprAtom(this);
}
void SPECTREParser::ExprAtomContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExprAtom(this);
}

antlrcpp::Any SPECTREParser::ExprAtomContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitExprAtom(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ExprCallContext ------------------------------------------------------------------

SPECTREParser::Expression_function_callContext* SPECTREParser::ExprCallContext::expression_function_call() {
  return getRuleContext<SPECTREParser::Expression_function_callContext>(0);
}

SPECTREParser::ExprCallContext::ExprCallContext(ExpressionContext *ctx) { copyFrom(ctx); }

void SPECTREParser::ExprCallContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExprCall(this);
}
void SPECTREParser::ExprCallContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExprCall(this);
}

antlrcpp::Any SPECTREParser::ExprCallContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitExprCall(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ExprBinaryContext ------------------------------------------------------------------

std::vector<SPECTREParser::ExpressionContext *> SPECTREParser::ExprBinaryContext::expression() {
  return getRuleContexts<SPECTREParser::ExpressionContext>();
}

SPECTREParser::ExpressionContext* SPECTREParser::ExprBinaryContext::expression(size_t i) {
  return getRuleContext<SPECTREParser::ExpressionContext>(i);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::POWER_OPERATOR() {
  return getToken(SPECTREParser::POWER_OPERATOR, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::STAR() {
  return getToken(SPECTREParser::STAR, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::SLASH() {
  return getToken(SPECTREParser::SLASH, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::PERCENT() {
  return getToken(SPECTREParser::PERCENT, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::PLUS() {
  return getToken(SPECTREParser::PLUS, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::MINUS() {
  return getToken(SPECTREParser::MINUS, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::BITWISE_SHIFT_LEFT() {
  return getToken(SPECTREParser::BITWISE_SHIFT_LEFT, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::BITWISE_SHIFT_RIGHT() {
  return getToken(SPECTREParser::BITWISE_SHIFT_RIGHT, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LESS_THAN() {
  return getToken(SPECTREParser::LESS_THAN, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LESS_THAN_EQUAL() {
  return getToken(SPECTREParser::LESS_THAN_EQUAL, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::GREATER_THAN() {
  return getToken(SPECTREParser::GREATER_THAN, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::GREATER_THAN_EQUAL() {
  return getToken(SPECTREParser::GREATER_THAN_EQUAL, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LOGIC_EQUAL() {
  return getToken(SPECTREParser::LOGIC_EQUAL, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LOGIC_NOT_EQUAL() {
  return getToken(SPECTREParser::LOGIC_NOT_EQUAL, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LOGIC_BITWISE_AND() {
  return getToken(SPECTREParser::LOGIC_BITWISE_AND, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::CARET() {
  return getToken(SPECTREParser::CARET, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LOGIC_XOR() {
  return getToken(SPECTREParser::LOGIC_XOR, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LOGIC_BITWISE_OR() {
  return getToken(SPECTREParser::LOGIC_BITWISE_OR, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LOGIC_AND() {
  return getToken(SPECTREParser::LOGIC_AND, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::AND() {
  return getToken(SPECTREParser::AND, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::LOGIC_OR() {
  return getToken(SPECTREParser::LOGIC_OR, 0);
}

tree::TerminalNode* SPECTREParser::ExprBinaryContext::OR() {
  return getToken(SPECTREParser::OR, 0);
}

SPECTREParser::ExprBinaryContext::ExprBinaryContext(ExpressionContext *ctx) { copyFrom(ctx); }

void SPECTREParser::ExprBinaryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExprBinary(this);
}
void SPECTREParser::ExprBinaryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExprBinary(this);
}

antlrcpp::Any SPECTREParser::ExprBinaryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitExprBinary(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ExprUnaryContext ------------------------------------------------------------------

SPECTREParser::ExpressionContext* SPECTREParser::ExprUnaryContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

tree::TerminalNode* SPECTREParser::ExprUnaryContext::PLUS() {
  return getToken(SPECTREParser::PLUS, 0);
}

tree::TerminalNode* SPECTREParser::ExprUnaryContext::MINUS() {
  return getToken(SPECTREParser::MINUS, 0);
}

tree::TerminalNode* SPECTREParser::ExprUnaryContext::EXCLAMATION_MARK() {
  return getToken(SPECTREParser::EXCLAMATION_MARK, 0);
}

SPECTREParser::ExprUnaryContext::ExprUnaryContext(ExpressionContext *ctx) { copyFrom(ctx); }

void SPECTREParser::ExprUnaryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExprUnary(this);
}
void SPECTREParser::ExprUnaryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExprUnary(this);
}

antlrcpp::Any SPECTREParser::ExprUnaryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitExprUnary(this);
  else
    return visitor->visitChildren(this);
}
//----------------- ExprTernaryContext ------------------------------------------------------------------

std::vector<SPECTREParser::ExpressionContext *> SPECTREParser::ExprTernaryContext::expression() {
  return getRuleContexts<SPECTREParser::ExpressionContext>();
}

SPECTREParser::ExpressionContext* SPECTREParser::ExprTernaryContext::expression(size_t i) {
  return getRuleContext<SPECTREParser::ExpressionContext>(i);
}

tree::TerminalNode* SPECTREParser::ExprTernaryContext::QUESTION_MARK() {
  return getToken(SPECTREParser::QUESTION_MARK, 0);
}

tree::TerminalNode* SPECTREParser::ExprTernaryContext::COLON() {
  return getToken(SPECTREParser::COLON, 0);
}

SPECTREParser::ExprTernaryContext::ExprTernaryContext(ExpressionContext *ctx) { copyFrom(ctx); }

void SPECTREParser::ExprTernaryContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExprTernary(this);
}
void SPECTREParser::ExprTernaryContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExprTernary(this);
}

antlrcpp::Any SPECTREParser::ExprTernaryContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitExprTernary(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::ExpressionContext* SPECTREParser::expression() {
   return expression(0);
}

SPECTREParser::ExpressionContext* SPECTREParser::expression(int precedence) {
  ParserRuleContext *parentContext = _ctx;
  size_t parentState = getState();
  SPECTREParser::ExpressionContext *_localctx = _tracker.createInstance<ExpressionContext>(_ctx, parentState);
  SPECTREParser::ExpressionContext *previousContext = _localctx;
  size_t startState = 220;
  enterRecursionRule(_localctx, 220, SPECTREParser::RuleExpression, precedence);

    size_t _la = 0;

  auto onExit = finally([=] {
    unrollRecursionContexts(parentContext);
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1795);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 315, _ctx)) {
    case 1: {
      _localctx = _tracker.createInstance<ExprParenContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;

      setState(1779);
      match(SPECTREParser::OPEN_ROUND);
      setState(1780);
      expression(0);
      setState(1781);
      match(SPECTREParser::CLOSE_ROUND);
      break;
    }

    case 2: {
      _localctx = _tracker.createInstance<ExprParenContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(1783);
      match(SPECTREParser::OPEN_CURLY);
      setState(1784);
      expression(0);
      setState(1785);
      match(SPECTREParser::CLOSE_CURLY);
      break;
    }

    case 3: {
      _localctx = _tracker.createInstance<ExprParenContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(1787);
      match(SPECTREParser::APEX);
      setState(1788);
      expression(0);
      setState(1789);
      match(SPECTREParser::APEX);
      break;
    }

    case 4: {
      _localctx = _tracker.createInstance<ExprCallContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(1791);
      expression_function_call();
      break;
    }

    case 5: {
      _localctx = _tracker.createInstance<ExprUnaryContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(1792);
      dynamic_cast<ExprUnaryContext *>(_localctx)->op = _input->LT(1);
      _la = _input->LA(1);
      if (!(((((_la - 170) & ~ 0x3fULL) == 0) &&
        ((1ULL << (_la - 170)) & ((1ULL << (SPECTREParser::EXCLAMATION_MARK - 170))
        | (1ULL << (SPECTREParser::PLUS - 170))
        | (1ULL << (SPECTREParser::MINUS - 170)))) != 0))) {
        dynamic_cast<ExprUnaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
      }
      else {
        _errHandler->reportMatch(this);
        consume();
      }
      setState(1793);
      expression(13);
      break;
    }

    case 6: {
      _localctx = _tracker.createInstance<ExprAtomContext>(_localctx);
      _ctx = _localctx;
      previousContext = _localctx;
      setState(1794);
      expression_atom();
      break;
    }

    }
    _ctx->stop = _input->LT(-1);
    setState(1838);
    _errHandler->sync(this);
    alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 317, _ctx);
    while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER) {
      if (alt == 1) {
        if (!_parseListeners.empty())
          triggerExitRuleEvent();
        previousContext = _localctx;
        setState(1836);
        _errHandler->sync(this);
        switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 316, _ctx)) {
        case 1: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1797);

          if (!(precpred(_ctx, 14))) throw FailedPredicateException(this, "precpred(_ctx, 14)");
          setState(1798);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = match(SPECTREParser::POWER_OPERATOR);
          setState(1799);
          expression(14);
          break;
        }

        case 2: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1800);

          if (!(precpred(_ctx, 12))) throw FailedPredicateException(this, "precpred(_ctx, 12)");
          setState(1801);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = _input->LT(1);
          _la = _input->LA(1);
          if (!(((((_la - 191) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 191)) & ((1ULL << (SPECTREParser::STAR - 191))
            | (1ULL << (SPECTREParser::SLASH - 191))
            | (1ULL << (SPECTREParser::PERCENT - 191)))) != 0))) {
            dynamic_cast<ExprBinaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(1802);
          expression(13);
          break;
        }

        case 3: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1803);

          if (!(precpred(_ctx, 11))) throw FailedPredicateException(this, "precpred(_ctx, 11)");
          setState(1804);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = _input->LT(1);
          _la = _input->LA(1);
          if (!(_la == SPECTREParser::PLUS

          || _la == SPECTREParser::MINUS)) {
            dynamic_cast<ExprBinaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(1805);
          expression(12);
          break;
        }

        case 4: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1806);

          if (!(precpred(_ctx, 10))) throw FailedPredicateException(this, "precpred(_ctx, 10)");
          setState(1807);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = _input->LT(1);
          _la = _input->LA(1);
          if (!(_la == SPECTREParser::BITWISE_SHIFT_LEFT

          || _la == SPECTREParser::BITWISE_SHIFT_RIGHT)) {
            dynamic_cast<ExprBinaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(1808);
          expression(11);
          break;
        }

        case 5: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1809);

          if (!(precpred(_ctx, 9))) throw FailedPredicateException(this, "precpred(_ctx, 9)");
          setState(1810);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = _input->LT(1);
          _la = _input->LA(1);
          if (!(((((_la - 171) & ~ 0x3fULL) == 0) &&
            ((1ULL << (_la - 171)) & ((1ULL << (SPECTREParser::LESS_THAN - 171))
            | (1ULL << (SPECTREParser::GREATER_THAN - 171))
            | (1ULL << (SPECTREParser::LESS_THAN_EQUAL - 171))
            | (1ULL << (SPECTREParser::GREATER_THAN_EQUAL - 171)))) != 0))) {
            dynamic_cast<ExprBinaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(1811);
          expression(10);
          break;
        }

        case 6: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1812);

          if (!(precpred(_ctx, 8))) throw FailedPredicateException(this, "precpred(_ctx, 8)");
          setState(1813);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = _input->LT(1);
          _la = _input->LA(1);
          if (!(_la == SPECTREParser::LOGIC_EQUAL

          || _la == SPECTREParser::LOGIC_NOT_EQUAL)) {
            dynamic_cast<ExprBinaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(1814);
          expression(9);
          break;
        }

        case 7: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1815);

          if (!(precpred(_ctx, 7))) throw FailedPredicateException(this, "precpred(_ctx, 7)");
          setState(1816);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = match(SPECTREParser::LOGIC_BITWISE_AND);
          setState(1817);
          expression(8);
          break;
        }

        case 8: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1818);

          if (!(precpred(_ctx, 6))) throw FailedPredicateException(this, "precpred(_ctx, 6)");
          setState(1819);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = _input->LT(1);
          _la = _input->LA(1);
          if (!(_la == SPECTREParser::LOGIC_XOR

          || _la == SPECTREParser::CARET)) {
            dynamic_cast<ExprBinaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(1820);
          expression(7);
          break;
        }

        case 9: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1821);

          if (!(precpred(_ctx, 5))) throw FailedPredicateException(this, "precpred(_ctx, 5)");
          setState(1822);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = match(SPECTREParser::LOGIC_BITWISE_OR);
          setState(1823);
          expression(6);
          break;
        }

        case 10: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1824);

          if (!(precpred(_ctx, 4))) throw FailedPredicateException(this, "precpred(_ctx, 4)");
          setState(1825);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = _input->LT(1);
          _la = _input->LA(1);
          if (!(_la == SPECTREParser::LOGIC_AND

          || _la == SPECTREParser::AND)) {
            dynamic_cast<ExprBinaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(1826);
          expression(5);
          break;
        }

        case 11: {
          auto newContext = _tracker.createInstance<ExprBinaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1827);

          if (!(precpred(_ctx, 3))) throw FailedPredicateException(this, "precpred(_ctx, 3)");
          setState(1828);
          dynamic_cast<ExprBinaryContext *>(_localctx)->op = _input->LT(1);
          _la = _input->LA(1);
          if (!(_la == SPECTREParser::LOGIC_OR

          || _la == SPECTREParser::OR)) {
            dynamic_cast<ExprBinaryContext *>(_localctx)->op = _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
          setState(1829);
          expression(4);
          break;
        }

        case 12: {
          auto newContext = _tracker.createInstance<ExprTernaryContext>(_tracker.createInstance<ExpressionContext>(parentContext, parentState));
          _localctx = newContext;
          pushNewRecursionContext(newContext, startState, RuleExpression);
          setState(1830);

          if (!(precpred(_ctx, 2))) throw FailedPredicateException(this, "precpred(_ctx, 2)");
          setState(1831);
          match(SPECTREParser::QUESTION_MARK);
          setState(1832);
          expression(0);
          setState(1833);
          match(SPECTREParser::COLON);
          setState(1834);
          expression(2);
          break;
        }

        } 
      }
      setState(1840);
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 317, _ctx);
    }
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }
  return _localctx;
}

//----------------- Expression_function_callContext ------------------------------------------------------------------

SPECTREParser::Expression_function_callContext::Expression_function_callContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Expression_function_callContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Expression_function_callContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Expression_function_callContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

std::vector<SPECTREParser::ExpressionContext *> SPECTREParser::Expression_function_callContext::expression() {
  return getRuleContexts<SPECTREParser::ExpressionContext>();
}

SPECTREParser::ExpressionContext* SPECTREParser::Expression_function_callContext::expression(size_t i) {
  return getRuleContext<SPECTREParser::ExpressionContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::Expression_function_callContext::COMMA() {
  return getTokens(SPECTREParser::COMMA);
}

tree::TerminalNode* SPECTREParser::Expression_function_callContext::COMMA(size_t i) {
  return getToken(SPECTREParser::COMMA, i);
}


size_t SPECTREParser::Expression_function_callContext::getRuleIndex() const {
  return SPECTREParser::RuleExpression_function_call;
}

void SPECTREParser::Expression_function_callContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExpression_function_call(this);
}

void SPECTREParser::Expression_function_callContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExpression_function_call(this);
}


antlrcpp::Any SPECTREParser::Expression_function_callContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitExpression_function_call(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Expression_function_callContext* SPECTREParser::expression_function_call() {
  Expression_function_callContext *_localctx = _tracker.createInstance<Expression_function_callContext>(_ctx, getState());
  enterRule(_localctx, 222, SPECTREParser::RuleExpression_function_call);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1841);
    match(SPECTREParser::ID);
    setState(1842);
    match(SPECTREParser::OPEN_ROUND);
    setState(1849);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128))
      | (1ULL << (SPECTREParser::EXCLAMATION_MARK - 128))
      | (1ULL << (SPECTREParser::PLUS - 128))
      | (1ULL << (SPECTREParser::MINUS - 128)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::OPEN_CURLY - 192))
      | (1ULL << (SPECTREParser::APEX - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192))
      | (1ULL << (SPECTREParser::STRING - 192))
      | (1ULL << (SPECTREParser::PERCENTAGE - 192)))) != 0)) {
      setState(1843);
      expression(0);
      setState(1845);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == SPECTREParser::COMMA) {
        setState(1844);
        match(SPECTREParser::COMMA);
      }
      setState(1851);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1852);
    match(SPECTREParser::CLOSE_ROUND);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Expression_atomContext ------------------------------------------------------------------

SPECTREParser::Expression_atomContext::Expression_atomContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Expression_atomContext::NUMBER() {
  return getToken(SPECTREParser::NUMBER, 0);
}

tree::TerminalNode* SPECTREParser::Expression_atomContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Expression_atomContext::STRING() {
  return getToken(SPECTREParser::STRING, 0);
}

tree::TerminalNode* SPECTREParser::Expression_atomContext::PERCENTAGE() {
  return getToken(SPECTREParser::PERCENTAGE, 0);
}

SPECTREParser::KeywordContext* SPECTREParser::Expression_atomContext::keyword() {
  return getRuleContext<SPECTREParser::KeywordContext>(0);
}

SPECTREParser::Analysis_typeContext* SPECTREParser::Expression_atomContext::analysis_type() {
  return getRuleContext<SPECTREParser::Analysis_typeContext>(0);
}

SPECTREParser::Component_typeContext* SPECTREParser::Expression_atomContext::component_type() {
  return getRuleContext<SPECTREParser::Component_typeContext>(0);
}


size_t SPECTREParser::Expression_atomContext::getRuleIndex() const {
  return SPECTREParser::RuleExpression_atom;
}

void SPECTREParser::Expression_atomContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterExpression_atom(this);
}

void SPECTREParser::Expression_atomContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitExpression_atom(this);
}


antlrcpp::Any SPECTREParser::Expression_atomContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitExpression_atom(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Expression_atomContext* SPECTREParser::expression_atom() {
  Expression_atomContext *_localctx = _tracker.createInstance<Expression_atomContext>(_ctx, getState());
  enterRule(_localctx, 224, SPECTREParser::RuleExpression_atom);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1861);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::NUMBER: {
        enterOuterAlt(_localctx, 1);
        setState(1854);
        match(SPECTREParser::NUMBER);
        break;
      }

      case SPECTREParser::ID: {
        enterOuterAlt(_localctx, 2);
        setState(1855);
        match(SPECTREParser::ID);
        break;
      }

      case SPECTREParser::STRING: {
        enterOuterAlt(_localctx, 3);
        setState(1856);
        match(SPECTREParser::STRING);
        break;
      }

      case SPECTREParser::PERCENTAGE: {
        enterOuterAlt(_localctx, 4);
        setState(1857);
        match(SPECTREParser::PERCENTAGE);
        break;
      }

      case SPECTREParser::ALTER:
      case SPECTREParser::ALTERGROUP:
      case SPECTREParser::OPTIONS:
      case SPECTREParser::SET:
      case SPECTREParser::SHELL:
      case SPECTREParser::INFO:
      case SPECTREParser::NODESET:
      case SPECTREParser::IC:
      case SPECTREParser::ASSERT:
      case SPECTREParser::CHECK:
      case SPECTREParser::LANGUAGE:
      case SPECTREParser::PORTS:
      case SPECTREParser::WAVE:
      case SPECTREParser::PWL:
      case SPECTREParser::SIN:
      case SPECTREParser::SFFM:
      case SPECTREParser::PULSE:
      case SPECTREParser::COEFFS:
      case SPECTREParser::INSENSITIVE:
      case SPECTREParser::IF:
      case SPECTREParser::ELSE:
      case SPECTREParser::PARAMETERS:
      case SPECTREParser::ANALOGMODEL:
      case SPECTREParser::CHECKPOINT:
      case SPECTREParser::SPECTRE:
      case SPECTREParser::SPICE:
      case SPECTREParser::STATISTICS:
      case SPECTREParser::PROCESS:
      case SPECTREParser::CORRELATE:
      case SPECTREParser::TRUNCATE:
      case SPECTREParser::MISMATCH:
      case SPECTREParser::VARY:
      case SPECTREParser::RELIABILITY: {
        enterOuterAlt(_localctx, 5);
        setState(1858);
        keyword();
        break;
      }

      case SPECTREParser::AC:
      case SPECTREParser::ACMATCH:
      case SPECTREParser::DC:
      case SPECTREParser::DCMATCH:
      case SPECTREParser::ENVLP:
      case SPECTREParser::SP:
      case SPECTREParser::STB:
      case SPECTREParser::SWEEP:
      case SPECTREParser::TDR:
      case SPECTREParser::TRAN:
      case SPECTREParser::XF:
      case SPECTREParser::PAC:
      case SPECTREParser::PDISTO:
      case SPECTREParser::PNOISE:
      case SPECTREParser::PSP:
      case SPECTREParser::PSS:
      case SPECTREParser::PXF:
      case SPECTREParser::PZ:
      case SPECTREParser::QPAC:
      case SPECTREParser::QPNOISE:
      case SPECTREParser::QPSP:
      case SPECTREParser::QPSS:
      case SPECTREParser::QPXF:
      case SPECTREParser::SENS:
      case SPECTREParser::MONTECARLO:
      case SPECTREParser::NOISE:
      case SPECTREParser::CHECKLIMIT: {
        enterOuterAlt(_localctx, 6);
        setState(1859);
        analysis_type();
        break;
      }

      case SPECTREParser::A2D:
      case SPECTREParser::B3SOIPD:
      case SPECTREParser::BJT:
      case SPECTREParser::BJT301:
      case SPECTREParser::BJT500:
      case SPECTREParser::BJT503:
      case SPECTREParser::BJT504:
      case SPECTREParser::BJT504T:
      case SPECTREParser::BSIM1:
      case SPECTREParser::BSIM2:
      case SPECTREParser::BSIM3:
      case SPECTREParser::BSIM3V3:
      case SPECTREParser::BSIM4:
      case SPECTREParser::BSIMSOI:
      case SPECTREParser::BTASOI:
      case SPECTREParser::CAPACITOR:
      case SPECTREParser::CCCS:
      case SPECTREParser::CCVS:
      case SPECTREParser::CKTROM:
      case SPECTREParser::CORE:
      case SPECTREParser::D2A:
      case SPECTREParser::DELAY:
      case SPECTREParser::DIO500:
      case SPECTREParser::DIODE:
      case SPECTREParser::EKV:
      case SPECTREParser::FOURIER:
      case SPECTREParser::GAAS:
      case SPECTREParser::HBT:
      case SPECTREParser::HISIM:
      case SPECTREParser::HVMOS:
      case SPECTREParser::INDUCTOR:
      case SPECTREParser::INTCAP:
      case SPECTREParser::IPROBE:
      case SPECTREParser::ISOURCE:
      case SPECTREParser::JFET:
      case SPECTREParser::JUNCAP:
      case SPECTREParser::MISNAN:
      case SPECTREParser::MOS11011:
      case SPECTREParser::MOS11010:
      case SPECTREParser::MOS3002:
      case SPECTREParser::MOS3100:
      case SPECTREParser::MOS1000:
      case SPECTREParser::MOS1100:
      case SPECTREParser::MUTUAL_INDUCTOR:
      case SPECTREParser::MSLINE:
      case SPECTREParser::MTLINE:
      case SPECTREParser::MOS705:
      case SPECTREParser::MOS902:
      case SPECTREParser::MOS903:
      case SPECTREParser::MOS30:
      case SPECTREParser::MOS40:
      case SPECTREParser::MOS15:
      case SPECTREParser::MOS0:
      case SPECTREParser::MOS1:
      case SPECTREParser::MOS2:
      case SPECTREParser::MOS3:
      case SPECTREParser::NODCAP:
      case SPECTREParser::NODE:
      case SPECTREParser::NPORT:
      case SPECTREParser::PARAMTEST:
      case SPECTREParser::PCCCS:
      case SPECTREParser::PCCVS:
      case SPECTREParser::PHY_RES:
      case SPECTREParser::PORT:
      case SPECTREParser::PSITFT:
      case SPECTREParser::PVCCS:
      case SPECTREParser::PVCVS:
      case SPECTREParser::QUANTITY:
      case SPECTREParser::RDIFF:
      case SPECTREParser::RELAY:
      case SPECTREParser::RESISTOR:
      case SPECTREParser::SCCCS:
      case SPECTREParser::SCCVS:
      case SPECTREParser::SVCCS:
      case SPECTREParser::SVCVS:
      case SPECTREParser::SWITCH:
      case SPECTREParser::TLINE:
      case SPECTREParser::TOM2:
      case SPECTREParser::TOM3:
      case SPECTREParser::TRANSFORMER:
      case SPECTREParser::VBIC:
      case SPECTREParser::VCCS:
      case SPECTREParser::VCVS:
      case SPECTREParser::VSOURCE:
      case SPECTREParser::WINDING:
      case SPECTREParser::ZCCCS:
      case SPECTREParser::ZCCVS:
      case SPECTREParser::ZVCCS:
      case SPECTREParser::ZVCVS:
      case SPECTREParser::BSOURCE: {
        enterOuterAlt(_localctx, 7);
        setState(1860);
        component_type();
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Parameter_listContext ------------------------------------------------------------------

SPECTREParser::Parameter_listContext::Parameter_listContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<SPECTREParser::Parameter_list_itemContext *> SPECTREParser::Parameter_listContext::parameter_list_item() {
  return getRuleContexts<SPECTREParser::Parameter_list_itemContext>();
}

SPECTREParser::Parameter_list_itemContext* SPECTREParser::Parameter_listContext::parameter_list_item(size_t i) {
  return getRuleContext<SPECTREParser::Parameter_list_itemContext>(i);
}


size_t SPECTREParser::Parameter_listContext::getRuleIndex() const {
  return SPECTREParser::RuleParameter_list;
}

void SPECTREParser::Parameter_listContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParameter_list(this);
}

void SPECTREParser::Parameter_listContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParameter_list(this);
}


antlrcpp::Any SPECTREParser::Parameter_listContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitParameter_list(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Parameter_listContext* SPECTREParser::parameter_list() {
  Parameter_listContext *_localctx = _tracker.createInstance<Parameter_listContext>(_ctx, getState());
  enterRule(_localctx, 226, SPECTREParser::RuleParameter_list);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    size_t alt;
    enterOuterAlt(_localctx, 1);
    setState(1864); 
    _errHandler->sync(this);
    alt = 1;
    do {
      switch (alt) {
        case 1: {
              setState(1863);
              parameter_list_item();
              break;
            }

      default:
        throw NoViableAltException(this);
      }
      setState(1866); 
      _errHandler->sync(this);
      alt = getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 321, _ctx);
    } while (alt != 2 && alt != atn::ATN::INVALID_ALT_NUMBER);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Parameter_list_itemContext ------------------------------------------------------------------

SPECTREParser::Parameter_list_itemContext::Parameter_list_itemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Parameter_idContext* SPECTREParser::Parameter_list_itemContext::parameter_id() {
  return getRuleContext<SPECTREParser::Parameter_idContext>(0);
}

tree::TerminalNode* SPECTREParser::Parameter_list_itemContext::EQUAL() {
  return getToken(SPECTREParser::EQUAL, 0);
}

SPECTREParser::Array_expressionContext* SPECTREParser::Parameter_list_itemContext::array_expression() {
  return getRuleContext<SPECTREParser::Array_expressionContext>(0);
}

SPECTREParser::ExpressionContext* SPECTREParser::Parameter_list_itemContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

SPECTREParser::FilepathContext* SPECTREParser::Parameter_list_itemContext::filepath() {
  return getRuleContext<SPECTREParser::FilepathContext>(0);
}


size_t SPECTREParser::Parameter_list_itemContext::getRuleIndex() const {
  return SPECTREParser::RuleParameter_list_item;
}

void SPECTREParser::Parameter_list_itemContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParameter_list_item(this);
}

void SPECTREParser::Parameter_list_itemContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParameter_list_item(this);
}


antlrcpp::Any SPECTREParser::Parameter_list_itemContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitParameter_list_item(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Parameter_list_itemContext* SPECTREParser::parameter_list_item() {
  Parameter_list_itemContext *_localctx = _tracker.createInstance<Parameter_list_itemContext>(_ctx, getState());
  enterRule(_localctx, 228, SPECTREParser::RuleParameter_list_item);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1881);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 322, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1868);
      parameter_id();
      setState(1869);
      match(SPECTREParser::EQUAL);
      setState(1870);
      array_expression();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1872);
      parameter_id();
      setState(1873);
      match(SPECTREParser::EQUAL);
      setState(1874);
      expression(0);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(1876);
      parameter_id();
      setState(1877);
      match(SPECTREParser::EQUAL);
      setState(1878);
      filepath();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(1880);
      parameter_id();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Array_expressionContext ------------------------------------------------------------------

SPECTREParser::Array_expressionContext::Array_expressionContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Array_expressionContext::OPEN_SQUARE() {
  return getToken(SPECTREParser::OPEN_SQUARE, 0);
}

tree::TerminalNode* SPECTREParser::Array_expressionContext::CLOSE_SQUARE() {
  return getToken(SPECTREParser::CLOSE_SQUARE, 0);
}

std::vector<SPECTREParser::Array_itemContext *> SPECTREParser::Array_expressionContext::array_item() {
  return getRuleContexts<SPECTREParser::Array_itemContext>();
}

SPECTREParser::Array_itemContext* SPECTREParser::Array_expressionContext::array_item(size_t i) {
  return getRuleContext<SPECTREParser::Array_itemContext>(i);
}

std::vector<tree::TerminalNode *> SPECTREParser::Array_expressionContext::COMMA() {
  return getTokens(SPECTREParser::COMMA);
}

tree::TerminalNode* SPECTREParser::Array_expressionContext::COMMA(size_t i) {
  return getToken(SPECTREParser::COMMA, i);
}


size_t SPECTREParser::Array_expressionContext::getRuleIndex() const {
  return SPECTREParser::RuleArray_expression;
}

void SPECTREParser::Array_expressionContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterArray_expression(this);
}

void SPECTREParser::Array_expressionContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitArray_expression(this);
}


antlrcpp::Any SPECTREParser::Array_expressionContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitArray_expression(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Array_expressionContext* SPECTREParser::array_expression() {
  Array_expressionContext *_localctx = _tracker.createInstance<Array_expressionContext>(_ctx, getState());
  enterRule(_localctx, 230, SPECTREParser::RuleArray_expression);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1883);
    match(SPECTREParser::OPEN_SQUARE);
    setState(1890);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while ((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY)
      | (1ULL << SPECTREParser::AC)
      | (1ULL << SPECTREParser::ACMATCH)
      | (1ULL << SPECTREParser::DC)
      | (1ULL << SPECTREParser::DCMATCH)
      | (1ULL << SPECTREParser::ENVLP)
      | (1ULL << SPECTREParser::SP)
      | (1ULL << SPECTREParser::STB)
      | (1ULL << SPECTREParser::SWEEP)
      | (1ULL << SPECTREParser::TDR)
      | (1ULL << SPECTREParser::TRAN)
      | (1ULL << SPECTREParser::XF)
      | (1ULL << SPECTREParser::PAC))) != 0) || ((((_la - 64) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 64)) & ((1ULL << (SPECTREParser::PDISTO - 64))
      | (1ULL << (SPECTREParser::PNOISE - 64))
      | (1ULL << (SPECTREParser::PSP - 64))
      | (1ULL << (SPECTREParser::PSS - 64))
      | (1ULL << (SPECTREParser::PXF - 64))
      | (1ULL << (SPECTREParser::PZ - 64))
      | (1ULL << (SPECTREParser::QPAC - 64))
      | (1ULL << (SPECTREParser::QPNOISE - 64))
      | (1ULL << (SPECTREParser::QPSP - 64))
      | (1ULL << (SPECTREParser::QPSS - 64))
      | (1ULL << (SPECTREParser::QPXF - 64))
      | (1ULL << (SPECTREParser::SENS - 64))
      | (1ULL << (SPECTREParser::MONTECARLO - 64))
      | (1ULL << (SPECTREParser::NOISE - 64))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 64))
      | (1ULL << (SPECTREParser::A2D - 64))
      | (1ULL << (SPECTREParser::B3SOIPD - 64))
      | (1ULL << (SPECTREParser::BJT - 64))
      | (1ULL << (SPECTREParser::BJT301 - 64))
      | (1ULL << (SPECTREParser::BJT500 - 64))
      | (1ULL << (SPECTREParser::BJT503 - 64))
      | (1ULL << (SPECTREParser::BJT504 - 64))
      | (1ULL << (SPECTREParser::BJT504T - 64))
      | (1ULL << (SPECTREParser::BSIM1 - 64))
      | (1ULL << (SPECTREParser::BSIM2 - 64))
      | (1ULL << (SPECTREParser::BSIM3 - 64))
      | (1ULL << (SPECTREParser::BSIM3V3 - 64))
      | (1ULL << (SPECTREParser::BSIM4 - 64))
      | (1ULL << (SPECTREParser::BSIMSOI - 64))
      | (1ULL << (SPECTREParser::BTASOI - 64))
      | (1ULL << (SPECTREParser::CAPACITOR - 64))
      | (1ULL << (SPECTREParser::CCCS - 64))
      | (1ULL << (SPECTREParser::CCVS - 64))
      | (1ULL << (SPECTREParser::CKTROM - 64))
      | (1ULL << (SPECTREParser::CORE - 64))
      | (1ULL << (SPECTREParser::D2A - 64))
      | (1ULL << (SPECTREParser::DELAY - 64))
      | (1ULL << (SPECTREParser::DIO500 - 64))
      | (1ULL << (SPECTREParser::DIODE - 64))
      | (1ULL << (SPECTREParser::EKV - 64))
      | (1ULL << (SPECTREParser::FOURIER - 64))
      | (1ULL << (SPECTREParser::GAAS - 64))
      | (1ULL << (SPECTREParser::HBT - 64))
      | (1ULL << (SPECTREParser::HISIM - 64))
      | (1ULL << (SPECTREParser::HVMOS - 64))
      | (1ULL << (SPECTREParser::INDUCTOR - 64))
      | (1ULL << (SPECTREParser::INTCAP - 64))
      | (1ULL << (SPECTREParser::IPROBE - 64))
      | (1ULL << (SPECTREParser::ISOURCE - 64))
      | (1ULL << (SPECTREParser::JFET - 64))
      | (1ULL << (SPECTREParser::JUNCAP - 64))
      | (1ULL << (SPECTREParser::MISNAN - 64))
      | (1ULL << (SPECTREParser::MOS11011 - 64))
      | (1ULL << (SPECTREParser::MOS11010 - 64))
      | (1ULL << (SPECTREParser::MOS3002 - 64))
      | (1ULL << (SPECTREParser::MOS3100 - 64))
      | (1ULL << (SPECTREParser::MOS1000 - 64))
      | (1ULL << (SPECTREParser::MOS1100 - 64))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 64))
      | (1ULL << (SPECTREParser::MSLINE - 64))
      | (1ULL << (SPECTREParser::MTLINE - 64))
      | (1ULL << (SPECTREParser::MOS705 - 64))
      | (1ULL << (SPECTREParser::MOS902 - 64))
      | (1ULL << (SPECTREParser::MOS903 - 64)))) != 0) || ((((_la - 128) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 128)) & ((1ULL << (SPECTREParser::MOS30 - 128))
      | (1ULL << (SPECTREParser::MOS40 - 128))
      | (1ULL << (SPECTREParser::MOS15 - 128))
      | (1ULL << (SPECTREParser::MOS0 - 128))
      | (1ULL << (SPECTREParser::MOS1 - 128))
      | (1ULL << (SPECTREParser::MOS2 - 128))
      | (1ULL << (SPECTREParser::MOS3 - 128))
      | (1ULL << (SPECTREParser::NODCAP - 128))
      | (1ULL << (SPECTREParser::NODE - 128))
      | (1ULL << (SPECTREParser::NPORT - 128))
      | (1ULL << (SPECTREParser::PARAMTEST - 128))
      | (1ULL << (SPECTREParser::PCCCS - 128))
      | (1ULL << (SPECTREParser::PCCVS - 128))
      | (1ULL << (SPECTREParser::PHY_RES - 128))
      | (1ULL << (SPECTREParser::PORT - 128))
      | (1ULL << (SPECTREParser::PSITFT - 128))
      | (1ULL << (SPECTREParser::PVCCS - 128))
      | (1ULL << (SPECTREParser::PVCVS - 128))
      | (1ULL << (SPECTREParser::QUANTITY - 128))
      | (1ULL << (SPECTREParser::RDIFF - 128))
      | (1ULL << (SPECTREParser::RELAY - 128))
      | (1ULL << (SPECTREParser::RESISTOR - 128))
      | (1ULL << (SPECTREParser::SCCCS - 128))
      | (1ULL << (SPECTREParser::SCCVS - 128))
      | (1ULL << (SPECTREParser::SVCCS - 128))
      | (1ULL << (SPECTREParser::SVCVS - 128))
      | (1ULL << (SPECTREParser::SWITCH - 128))
      | (1ULL << (SPECTREParser::TLINE - 128))
      | (1ULL << (SPECTREParser::TOM2 - 128))
      | (1ULL << (SPECTREParser::TOM3 - 128))
      | (1ULL << (SPECTREParser::TRANSFORMER - 128))
      | (1ULL << (SPECTREParser::VBIC - 128))
      | (1ULL << (SPECTREParser::VCCS - 128))
      | (1ULL << (SPECTREParser::VCVS - 128))
      | (1ULL << (SPECTREParser::VSOURCE - 128))
      | (1ULL << (SPECTREParser::WINDING - 128))
      | (1ULL << (SPECTREParser::ZCCCS - 128))
      | (1ULL << (SPECTREParser::ZCCVS - 128))
      | (1ULL << (SPECTREParser::ZVCCS - 128))
      | (1ULL << (SPECTREParser::ZVCVS - 128))
      | (1ULL << (SPECTREParser::BSOURCE - 128))
      | (1ULL << (SPECTREParser::PLUS - 128))
      | (1ULL << (SPECTREParser::MINUS - 128)))) != 0) || ((((_la - 192) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 192)) & ((1ULL << (SPECTREParser::OPEN_ROUND - 192))
      | (1ULL << (SPECTREParser::NUMBER - 192))
      | (1ULL << (SPECTREParser::ID - 192))
      | (1ULL << (SPECTREParser::STRING - 192))
      | (1ULL << (SPECTREParser::PERCENTAGE - 192)))) != 0)) {
      setState(1884);
      array_item();
      setState(1886);
      _errHandler->sync(this);

      _la = _input->LA(1);
      if (_la == SPECTREParser::COMMA) {
        setState(1885);
        match(SPECTREParser::COMMA);
      }
      setState(1892);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
    setState(1893);
    match(SPECTREParser::CLOSE_SQUARE);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Array_itemContext ------------------------------------------------------------------

SPECTREParser::Array_itemContext::Array_itemContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Array_itemContext::NUMBER() {
  return getToken(SPECTREParser::NUMBER, 0);
}

tree::TerminalNode* SPECTREParser::Array_itemContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Array_itemContext::PERCENTAGE() {
  return getToken(SPECTREParser::PERCENTAGE, 0);
}

SPECTREParser::KeywordContext* SPECTREParser::Array_itemContext::keyword() {
  return getRuleContext<SPECTREParser::KeywordContext>(0);
}

SPECTREParser::Analysis_typeContext* SPECTREParser::Array_itemContext::analysis_type() {
  return getRuleContext<SPECTREParser::Analysis_typeContext>(0);
}

SPECTREParser::Component_typeContext* SPECTREParser::Array_itemContext::component_type() {
  return getRuleContext<SPECTREParser::Component_typeContext>(0);
}

tree::TerminalNode* SPECTREParser::Array_itemContext::PLUS() {
  return getToken(SPECTREParser::PLUS, 0);
}

tree::TerminalNode* SPECTREParser::Array_itemContext::MINUS() {
  return getToken(SPECTREParser::MINUS, 0);
}

tree::TerminalNode* SPECTREParser::Array_itemContext::STRING() {
  return getToken(SPECTREParser::STRING, 0);
}

tree::TerminalNode* SPECTREParser::Array_itemContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

SPECTREParser::ExpressionContext* SPECTREParser::Array_itemContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

tree::TerminalNode* SPECTREParser::Array_itemContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}


size_t SPECTREParser::Array_itemContext::getRuleIndex() const {
  return SPECTREParser::RuleArray_item;
}

void SPECTREParser::Array_itemContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterArray_item(this);
}

void SPECTREParser::Array_itemContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitArray_item(this);
}


antlrcpp::Any SPECTREParser::Array_itemContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitArray_item(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Array_itemContext* SPECTREParser::array_item() {
  Array_itemContext *_localctx = _tracker.createInstance<Array_itemContext>(_ctx, getState());
  enterRule(_localctx, 232, SPECTREParser::RuleArray_item);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1911);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::ALTER:
      case SPECTREParser::ALTERGROUP:
      case SPECTREParser::OPTIONS:
      case SPECTREParser::SET:
      case SPECTREParser::SHELL:
      case SPECTREParser::INFO:
      case SPECTREParser::NODESET:
      case SPECTREParser::IC:
      case SPECTREParser::ASSERT:
      case SPECTREParser::CHECK:
      case SPECTREParser::LANGUAGE:
      case SPECTREParser::PORTS:
      case SPECTREParser::WAVE:
      case SPECTREParser::PWL:
      case SPECTREParser::SIN:
      case SPECTREParser::SFFM:
      case SPECTREParser::PULSE:
      case SPECTREParser::COEFFS:
      case SPECTREParser::INSENSITIVE:
      case SPECTREParser::IF:
      case SPECTREParser::ELSE:
      case SPECTREParser::PARAMETERS:
      case SPECTREParser::ANALOGMODEL:
      case SPECTREParser::CHECKPOINT:
      case SPECTREParser::SPECTRE:
      case SPECTREParser::SPICE:
      case SPECTREParser::STATISTICS:
      case SPECTREParser::PROCESS:
      case SPECTREParser::CORRELATE:
      case SPECTREParser::TRUNCATE:
      case SPECTREParser::MISMATCH:
      case SPECTREParser::VARY:
      case SPECTREParser::RELIABILITY:
      case SPECTREParser::AC:
      case SPECTREParser::ACMATCH:
      case SPECTREParser::DC:
      case SPECTREParser::DCMATCH:
      case SPECTREParser::ENVLP:
      case SPECTREParser::SP:
      case SPECTREParser::STB:
      case SPECTREParser::SWEEP:
      case SPECTREParser::TDR:
      case SPECTREParser::TRAN:
      case SPECTREParser::XF:
      case SPECTREParser::PAC:
      case SPECTREParser::PDISTO:
      case SPECTREParser::PNOISE:
      case SPECTREParser::PSP:
      case SPECTREParser::PSS:
      case SPECTREParser::PXF:
      case SPECTREParser::PZ:
      case SPECTREParser::QPAC:
      case SPECTREParser::QPNOISE:
      case SPECTREParser::QPSP:
      case SPECTREParser::QPSS:
      case SPECTREParser::QPXF:
      case SPECTREParser::SENS:
      case SPECTREParser::MONTECARLO:
      case SPECTREParser::NOISE:
      case SPECTREParser::CHECKLIMIT:
      case SPECTREParser::A2D:
      case SPECTREParser::B3SOIPD:
      case SPECTREParser::BJT:
      case SPECTREParser::BJT301:
      case SPECTREParser::BJT500:
      case SPECTREParser::BJT503:
      case SPECTREParser::BJT504:
      case SPECTREParser::BJT504T:
      case SPECTREParser::BSIM1:
      case SPECTREParser::BSIM2:
      case SPECTREParser::BSIM3:
      case SPECTREParser::BSIM3V3:
      case SPECTREParser::BSIM4:
      case SPECTREParser::BSIMSOI:
      case SPECTREParser::BTASOI:
      case SPECTREParser::CAPACITOR:
      case SPECTREParser::CCCS:
      case SPECTREParser::CCVS:
      case SPECTREParser::CKTROM:
      case SPECTREParser::CORE:
      case SPECTREParser::D2A:
      case SPECTREParser::DELAY:
      case SPECTREParser::DIO500:
      case SPECTREParser::DIODE:
      case SPECTREParser::EKV:
      case SPECTREParser::FOURIER:
      case SPECTREParser::GAAS:
      case SPECTREParser::HBT:
      case SPECTREParser::HISIM:
      case SPECTREParser::HVMOS:
      case SPECTREParser::INDUCTOR:
      case SPECTREParser::INTCAP:
      case SPECTREParser::IPROBE:
      case SPECTREParser::ISOURCE:
      case SPECTREParser::JFET:
      case SPECTREParser::JUNCAP:
      case SPECTREParser::MISNAN:
      case SPECTREParser::MOS11011:
      case SPECTREParser::MOS11010:
      case SPECTREParser::MOS3002:
      case SPECTREParser::MOS3100:
      case SPECTREParser::MOS1000:
      case SPECTREParser::MOS1100:
      case SPECTREParser::MUTUAL_INDUCTOR:
      case SPECTREParser::MSLINE:
      case SPECTREParser::MTLINE:
      case SPECTREParser::MOS705:
      case SPECTREParser::MOS902:
      case SPECTREParser::MOS903:
      case SPECTREParser::MOS30:
      case SPECTREParser::MOS40:
      case SPECTREParser::MOS15:
      case SPECTREParser::MOS0:
      case SPECTREParser::MOS1:
      case SPECTREParser::MOS2:
      case SPECTREParser::MOS3:
      case SPECTREParser::NODCAP:
      case SPECTREParser::NODE:
      case SPECTREParser::NPORT:
      case SPECTREParser::PARAMTEST:
      case SPECTREParser::PCCCS:
      case SPECTREParser::PCCVS:
      case SPECTREParser::PHY_RES:
      case SPECTREParser::PORT:
      case SPECTREParser::PSITFT:
      case SPECTREParser::PVCCS:
      case SPECTREParser::PVCVS:
      case SPECTREParser::QUANTITY:
      case SPECTREParser::RDIFF:
      case SPECTREParser::RELAY:
      case SPECTREParser::RESISTOR:
      case SPECTREParser::SCCCS:
      case SPECTREParser::SCCVS:
      case SPECTREParser::SVCCS:
      case SPECTREParser::SVCVS:
      case SPECTREParser::SWITCH:
      case SPECTREParser::TLINE:
      case SPECTREParser::TOM2:
      case SPECTREParser::TOM3:
      case SPECTREParser::TRANSFORMER:
      case SPECTREParser::VBIC:
      case SPECTREParser::VCCS:
      case SPECTREParser::VCVS:
      case SPECTREParser::VSOURCE:
      case SPECTREParser::WINDING:
      case SPECTREParser::ZCCCS:
      case SPECTREParser::ZCCVS:
      case SPECTREParser::ZVCCS:
      case SPECTREParser::ZVCVS:
      case SPECTREParser::BSOURCE:
      case SPECTREParser::PLUS:
      case SPECTREParser::MINUS:
      case SPECTREParser::NUMBER:
      case SPECTREParser::ID:
      case SPECTREParser::PERCENTAGE: {
        enterOuterAlt(_localctx, 1);
        setState(1896);
        _errHandler->sync(this);

        _la = _input->LA(1);
        if (_la == SPECTREParser::PLUS

        || _la == SPECTREParser::MINUS) {
          setState(1895);
          _la = _input->LA(1);
          if (!(_la == SPECTREParser::PLUS

          || _la == SPECTREParser::MINUS)) {
          _errHandler->recoverInline(this);
          }
          else {
            _errHandler->reportMatch(this);
            consume();
          }
        }
        setState(1904);
        _errHandler->sync(this);
        switch (_input->LA(1)) {
          case SPECTREParser::NUMBER: {
            setState(1898);
            match(SPECTREParser::NUMBER);
            break;
          }

          case SPECTREParser::ID: {
            setState(1899);
            match(SPECTREParser::ID);
            break;
          }

          case SPECTREParser::PERCENTAGE: {
            setState(1900);
            match(SPECTREParser::PERCENTAGE);
            break;
          }

          case SPECTREParser::ALTER:
          case SPECTREParser::ALTERGROUP:
          case SPECTREParser::OPTIONS:
          case SPECTREParser::SET:
          case SPECTREParser::SHELL:
          case SPECTREParser::INFO:
          case SPECTREParser::NODESET:
          case SPECTREParser::IC:
          case SPECTREParser::ASSERT:
          case SPECTREParser::CHECK:
          case SPECTREParser::LANGUAGE:
          case SPECTREParser::PORTS:
          case SPECTREParser::WAVE:
          case SPECTREParser::PWL:
          case SPECTREParser::SIN:
          case SPECTREParser::SFFM:
          case SPECTREParser::PULSE:
          case SPECTREParser::COEFFS:
          case SPECTREParser::INSENSITIVE:
          case SPECTREParser::IF:
          case SPECTREParser::ELSE:
          case SPECTREParser::PARAMETERS:
          case SPECTREParser::ANALOGMODEL:
          case SPECTREParser::CHECKPOINT:
          case SPECTREParser::SPECTRE:
          case SPECTREParser::SPICE:
          case SPECTREParser::STATISTICS:
          case SPECTREParser::PROCESS:
          case SPECTREParser::CORRELATE:
          case SPECTREParser::TRUNCATE:
          case SPECTREParser::MISMATCH:
          case SPECTREParser::VARY:
          case SPECTREParser::RELIABILITY: {
            setState(1901);
            keyword();
            break;
          }

          case SPECTREParser::AC:
          case SPECTREParser::ACMATCH:
          case SPECTREParser::DC:
          case SPECTREParser::DCMATCH:
          case SPECTREParser::ENVLP:
          case SPECTREParser::SP:
          case SPECTREParser::STB:
          case SPECTREParser::SWEEP:
          case SPECTREParser::TDR:
          case SPECTREParser::TRAN:
          case SPECTREParser::XF:
          case SPECTREParser::PAC:
          case SPECTREParser::PDISTO:
          case SPECTREParser::PNOISE:
          case SPECTREParser::PSP:
          case SPECTREParser::PSS:
          case SPECTREParser::PXF:
          case SPECTREParser::PZ:
          case SPECTREParser::QPAC:
          case SPECTREParser::QPNOISE:
          case SPECTREParser::QPSP:
          case SPECTREParser::QPSS:
          case SPECTREParser::QPXF:
          case SPECTREParser::SENS:
          case SPECTREParser::MONTECARLO:
          case SPECTREParser::NOISE:
          case SPECTREParser::CHECKLIMIT: {
            setState(1902);
            analysis_type();
            break;
          }

          case SPECTREParser::A2D:
          case SPECTREParser::B3SOIPD:
          case SPECTREParser::BJT:
          case SPECTREParser::BJT301:
          case SPECTREParser::BJT500:
          case SPECTREParser::BJT503:
          case SPECTREParser::BJT504:
          case SPECTREParser::BJT504T:
          case SPECTREParser::BSIM1:
          case SPECTREParser::BSIM2:
          case SPECTREParser::BSIM3:
          case SPECTREParser::BSIM3V3:
          case SPECTREParser::BSIM4:
          case SPECTREParser::BSIMSOI:
          case SPECTREParser::BTASOI:
          case SPECTREParser::CAPACITOR:
          case SPECTREParser::CCCS:
          case SPECTREParser::CCVS:
          case SPECTREParser::CKTROM:
          case SPECTREParser::CORE:
          case SPECTREParser::D2A:
          case SPECTREParser::DELAY:
          case SPECTREParser::DIO500:
          case SPECTREParser::DIODE:
          case SPECTREParser::EKV:
          case SPECTREParser::FOURIER:
          case SPECTREParser::GAAS:
          case SPECTREParser::HBT:
          case SPECTREParser::HISIM:
          case SPECTREParser::HVMOS:
          case SPECTREParser::INDUCTOR:
          case SPECTREParser::INTCAP:
          case SPECTREParser::IPROBE:
          case SPECTREParser::ISOURCE:
          case SPECTREParser::JFET:
          case SPECTREParser::JUNCAP:
          case SPECTREParser::MISNAN:
          case SPECTREParser::MOS11011:
          case SPECTREParser::MOS11010:
          case SPECTREParser::MOS3002:
          case SPECTREParser::MOS3100:
          case SPECTREParser::MOS1000:
          case SPECTREParser::MOS1100:
          case SPECTREParser::MUTUAL_INDUCTOR:
          case SPECTREParser::MSLINE:
          case SPECTREParser::MTLINE:
          case SPECTREParser::MOS705:
          case SPECTREParser::MOS902:
          case SPECTREParser::MOS903:
          case SPECTREParser::MOS30:
          case SPECTREParser::MOS40:
          case SPECTREParser::MOS15:
          case SPECTREParser::MOS0:
          case SPECTREParser::MOS1:
          case SPECTREParser::MOS2:
          case SPECTREParser::MOS3:
          case SPECTREParser::NODCAP:
          case SPECTREParser::NODE:
          case SPECTREParser::NPORT:
          case SPECTREParser::PARAMTEST:
          case SPECTREParser::PCCCS:
          case SPECTREParser::PCCVS:
          case SPECTREParser::PHY_RES:
          case SPECTREParser::PORT:
          case SPECTREParser::PSITFT:
          case SPECTREParser::PVCCS:
          case SPECTREParser::PVCVS:
          case SPECTREParser::QUANTITY:
          case SPECTREParser::RDIFF:
          case SPECTREParser::RELAY:
          case SPECTREParser::RESISTOR:
          case SPECTREParser::SCCCS:
          case SPECTREParser::SCCVS:
          case SPECTREParser::SVCCS:
          case SPECTREParser::SVCVS:
          case SPECTREParser::SWITCH:
          case SPECTREParser::TLINE:
          case SPECTREParser::TOM2:
          case SPECTREParser::TOM3:
          case SPECTREParser::TRANSFORMER:
          case SPECTREParser::VBIC:
          case SPECTREParser::VCCS:
          case SPECTREParser::VCVS:
          case SPECTREParser::VSOURCE:
          case SPECTREParser::WINDING:
          case SPECTREParser::ZCCCS:
          case SPECTREParser::ZCCVS:
          case SPECTREParser::ZVCCS:
          case SPECTREParser::ZVCVS:
          case SPECTREParser::BSOURCE: {
            setState(1903);
            component_type();
            break;
          }

        default:
          throw NoViableAltException(this);
        }
        break;
      }

      case SPECTREParser::STRING: {
        enterOuterAlt(_localctx, 2);
        setState(1906);
        match(SPECTREParser::STRING);
        break;
      }

      case SPECTREParser::OPEN_ROUND: {
        enterOuterAlt(_localctx, 3);
        setState(1907);
        match(SPECTREParser::OPEN_ROUND);
        setState(1908);
        expression(0);
        setState(1909);
        match(SPECTREParser::CLOSE_ROUND);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Parameter_assignContext ------------------------------------------------------------------

SPECTREParser::Parameter_assignContext::Parameter_assignContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Parameter_idContext* SPECTREParser::Parameter_assignContext::parameter_id() {
  return getRuleContext<SPECTREParser::Parameter_idContext>(0);
}

tree::TerminalNode* SPECTREParser::Parameter_assignContext::EQUAL() {
  return getToken(SPECTREParser::EQUAL, 0);
}

SPECTREParser::Array_expressionContext* SPECTREParser::Parameter_assignContext::array_expression() {
  return getRuleContext<SPECTREParser::Array_expressionContext>(0);
}

SPECTREParser::ExpressionContext* SPECTREParser::Parameter_assignContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

SPECTREParser::FilepathContext* SPECTREParser::Parameter_assignContext::filepath() {
  return getRuleContext<SPECTREParser::FilepathContext>(0);
}


size_t SPECTREParser::Parameter_assignContext::getRuleIndex() const {
  return SPECTREParser::RuleParameter_assign;
}

void SPECTREParser::Parameter_assignContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParameter_assign(this);
}

void SPECTREParser::Parameter_assignContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParameter_assign(this);
}


antlrcpp::Any SPECTREParser::Parameter_assignContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitParameter_assign(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Parameter_assignContext* SPECTREParser::parameter_assign() {
  Parameter_assignContext *_localctx = _tracker.createInstance<Parameter_assignContext>(_ctx, getState());
  enterRule(_localctx, 234, SPECTREParser::RuleParameter_assign);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1925);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 328, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1913);
      parameter_id();
      setState(1914);
      match(SPECTREParser::EQUAL);
      setState(1915);
      array_expression();
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1917);
      parameter_id();
      setState(1918);
      match(SPECTREParser::EQUAL);
      setState(1919);
      expression(0);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(1921);
      parameter_id();
      setState(1922);
      match(SPECTREParser::EQUAL);
      setState(1923);
      filepath();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Parameter_idContext ------------------------------------------------------------------

SPECTREParser::Parameter_idContext::Parameter_idContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

std::vector<tree::TerminalNode *> SPECTREParser::Parameter_idContext::ID() {
  return getTokens(SPECTREParser::ID);
}

tree::TerminalNode* SPECTREParser::Parameter_idContext::ID(size_t i) {
  return getToken(SPECTREParser::ID, i);
}

SPECTREParser::KeywordContext* SPECTREParser::Parameter_idContext::keyword() {
  return getRuleContext<SPECTREParser::KeywordContext>(0);
}

SPECTREParser::Analysis_typeContext* SPECTREParser::Parameter_idContext::analysis_type() {
  return getRuleContext<SPECTREParser::Analysis_typeContext>(0);
}

SPECTREParser::Component_typeContext* SPECTREParser::Parameter_idContext::component_type() {
  return getRuleContext<SPECTREParser::Component_typeContext>(0);
}

tree::TerminalNode* SPECTREParser::Parameter_idContext::SECTION() {
  return getToken(SPECTREParser::SECTION, 0);
}

tree::TerminalNode* SPECTREParser::Parameter_idContext::SAVE() {
  return getToken(SPECTREParser::SAVE, 0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Parameter_idContext::COLON() {
  return getTokens(SPECTREParser::COLON);
}

tree::TerminalNode* SPECTREParser::Parameter_idContext::COLON(size_t i) {
  return getToken(SPECTREParser::COLON, i);
}


size_t SPECTREParser::Parameter_idContext::getRuleIndex() const {
  return SPECTREParser::RuleParameter_id;
}

void SPECTREParser::Parameter_idContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParameter_id(this);
}

void SPECTREParser::Parameter_idContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParameter_id(this);
}


antlrcpp::Any SPECTREParser::Parameter_idContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitParameter_id(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Parameter_idContext* SPECTREParser::parameter_id() {
  Parameter_idContext *_localctx = _tracker.createInstance<Parameter_idContext>(_ctx, getState());
  enterRule(_localctx, 236, SPECTREParser::RuleParameter_id);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1933);
    _errHandler->sync(this);
    switch (_input->LA(1)) {
      case SPECTREParser::ID: {
        setState(1927);
        match(SPECTREParser::ID);
        break;
      }

      case SPECTREParser::ALTER:
      case SPECTREParser::ALTERGROUP:
      case SPECTREParser::OPTIONS:
      case SPECTREParser::SET:
      case SPECTREParser::SHELL:
      case SPECTREParser::INFO:
      case SPECTREParser::NODESET:
      case SPECTREParser::IC:
      case SPECTREParser::ASSERT:
      case SPECTREParser::CHECK:
      case SPECTREParser::LANGUAGE:
      case SPECTREParser::PORTS:
      case SPECTREParser::WAVE:
      case SPECTREParser::PWL:
      case SPECTREParser::SIN:
      case SPECTREParser::SFFM:
      case SPECTREParser::PULSE:
      case SPECTREParser::COEFFS:
      case SPECTREParser::INSENSITIVE:
      case SPECTREParser::IF:
      case SPECTREParser::ELSE:
      case SPECTREParser::PARAMETERS:
      case SPECTREParser::ANALOGMODEL:
      case SPECTREParser::CHECKPOINT:
      case SPECTREParser::SPECTRE:
      case SPECTREParser::SPICE:
      case SPECTREParser::STATISTICS:
      case SPECTREParser::PROCESS:
      case SPECTREParser::CORRELATE:
      case SPECTREParser::TRUNCATE:
      case SPECTREParser::MISMATCH:
      case SPECTREParser::VARY:
      case SPECTREParser::RELIABILITY: {
        setState(1928);
        keyword();
        break;
      }

      case SPECTREParser::AC:
      case SPECTREParser::ACMATCH:
      case SPECTREParser::DC:
      case SPECTREParser::DCMATCH:
      case SPECTREParser::ENVLP:
      case SPECTREParser::SP:
      case SPECTREParser::STB:
      case SPECTREParser::SWEEP:
      case SPECTREParser::TDR:
      case SPECTREParser::TRAN:
      case SPECTREParser::XF:
      case SPECTREParser::PAC:
      case SPECTREParser::PDISTO:
      case SPECTREParser::PNOISE:
      case SPECTREParser::PSP:
      case SPECTREParser::PSS:
      case SPECTREParser::PXF:
      case SPECTREParser::PZ:
      case SPECTREParser::QPAC:
      case SPECTREParser::QPNOISE:
      case SPECTREParser::QPSP:
      case SPECTREParser::QPSS:
      case SPECTREParser::QPXF:
      case SPECTREParser::SENS:
      case SPECTREParser::MONTECARLO:
      case SPECTREParser::NOISE:
      case SPECTREParser::CHECKLIMIT: {
        setState(1929);
        analysis_type();
        break;
      }

      case SPECTREParser::A2D:
      case SPECTREParser::B3SOIPD:
      case SPECTREParser::BJT:
      case SPECTREParser::BJT301:
      case SPECTREParser::BJT500:
      case SPECTREParser::BJT503:
      case SPECTREParser::BJT504:
      case SPECTREParser::BJT504T:
      case SPECTREParser::BSIM1:
      case SPECTREParser::BSIM2:
      case SPECTREParser::BSIM3:
      case SPECTREParser::BSIM3V3:
      case SPECTREParser::BSIM4:
      case SPECTREParser::BSIMSOI:
      case SPECTREParser::BTASOI:
      case SPECTREParser::CAPACITOR:
      case SPECTREParser::CCCS:
      case SPECTREParser::CCVS:
      case SPECTREParser::CKTROM:
      case SPECTREParser::CORE:
      case SPECTREParser::D2A:
      case SPECTREParser::DELAY:
      case SPECTREParser::DIO500:
      case SPECTREParser::DIODE:
      case SPECTREParser::EKV:
      case SPECTREParser::FOURIER:
      case SPECTREParser::GAAS:
      case SPECTREParser::HBT:
      case SPECTREParser::HISIM:
      case SPECTREParser::HVMOS:
      case SPECTREParser::INDUCTOR:
      case SPECTREParser::INTCAP:
      case SPECTREParser::IPROBE:
      case SPECTREParser::ISOURCE:
      case SPECTREParser::JFET:
      case SPECTREParser::JUNCAP:
      case SPECTREParser::MISNAN:
      case SPECTREParser::MOS11011:
      case SPECTREParser::MOS11010:
      case SPECTREParser::MOS3002:
      case SPECTREParser::MOS3100:
      case SPECTREParser::MOS1000:
      case SPECTREParser::MOS1100:
      case SPECTREParser::MUTUAL_INDUCTOR:
      case SPECTREParser::MSLINE:
      case SPECTREParser::MTLINE:
      case SPECTREParser::MOS705:
      case SPECTREParser::MOS902:
      case SPECTREParser::MOS903:
      case SPECTREParser::MOS30:
      case SPECTREParser::MOS40:
      case SPECTREParser::MOS15:
      case SPECTREParser::MOS0:
      case SPECTREParser::MOS1:
      case SPECTREParser::MOS2:
      case SPECTREParser::MOS3:
      case SPECTREParser::NODCAP:
      case SPECTREParser::NODE:
      case SPECTREParser::NPORT:
      case SPECTREParser::PARAMTEST:
      case SPECTREParser::PCCCS:
      case SPECTREParser::PCCVS:
      case SPECTREParser::PHY_RES:
      case SPECTREParser::PORT:
      case SPECTREParser::PSITFT:
      case SPECTREParser::PVCCS:
      case SPECTREParser::PVCVS:
      case SPECTREParser::QUANTITY:
      case SPECTREParser::RDIFF:
      case SPECTREParser::RELAY:
      case SPECTREParser::RESISTOR:
      case SPECTREParser::SCCCS:
      case SPECTREParser::SCCVS:
      case SPECTREParser::SVCCS:
      case SPECTREParser::SVCVS:
      case SPECTREParser::SWITCH:
      case SPECTREParser::TLINE:
      case SPECTREParser::TOM2:
      case SPECTREParser::TOM3:
      case SPECTREParser::TRANSFORMER:
      case SPECTREParser::VBIC:
      case SPECTREParser::VCCS:
      case SPECTREParser::VCVS:
      case SPECTREParser::VSOURCE:
      case SPECTREParser::WINDING:
      case SPECTREParser::ZCCCS:
      case SPECTREParser::ZCCVS:
      case SPECTREParser::ZVCCS:
      case SPECTREParser::ZVCVS:
      case SPECTREParser::BSOURCE: {
        setState(1930);
        component_type();
        break;
      }

      case SPECTREParser::SECTION: {
        setState(1931);
        match(SPECTREParser::SECTION);
        break;
      }

      case SPECTREParser::SAVE: {
        setState(1932);
        match(SPECTREParser::SAVE);
        break;
      }

    default:
      throw NoViableAltException(this);
    }
    setState(1939);
    _errHandler->sync(this);
    _la = _input->LA(1);
    while (_la == SPECTREParser::COLON) {
      setState(1935);
      match(SPECTREParser::COLON);
      setState(1936);
      match(SPECTREParser::ID);
      setState(1941);
      _errHandler->sync(this);
      _la = _input->LA(1);
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Parameter_accessContext ------------------------------------------------------------------

SPECTREParser::Parameter_accessContext::Parameter_accessContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Parameter_accessContext::COLON() {
  return getToken(SPECTREParser::COLON, 0);
}

tree::TerminalNode* SPECTREParser::Parameter_accessContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Parameter_accessContext::NUMBER() {
  return getToken(SPECTREParser::NUMBER, 0);
}


size_t SPECTREParser::Parameter_accessContext::getRuleIndex() const {
  return SPECTREParser::RuleParameter_access;
}

void SPECTREParser::Parameter_accessContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterParameter_access(this);
}

void SPECTREParser::Parameter_accessContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitParameter_access(this);
}


antlrcpp::Any SPECTREParser::Parameter_accessContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitParameter_access(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Parameter_accessContext* SPECTREParser::parameter_access() {
  Parameter_accessContext *_localctx = _tracker.createInstance<Parameter_accessContext>(_ctx, getState());
  enterRule(_localctx, 238, SPECTREParser::RuleParameter_access);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1942);
    match(SPECTREParser::COLON);
    setState(1943);
    _la = _input->LA(1);
    if (!(_la == SPECTREParser::NUMBER

    || _la == SPECTREParser::ID)) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Value_accessContext ------------------------------------------------------------------

SPECTREParser::Value_accessContext::Value_accessContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Value_accessContext::OPEN_ROUND() {
  return getToken(SPECTREParser::OPEN_ROUND, 0);
}

tree::TerminalNode* SPECTREParser::Value_accessContext::CLOSE_ROUND() {
  return getToken(SPECTREParser::CLOSE_ROUND, 0);
}

SPECTREParser::ExpressionContext* SPECTREParser::Value_accessContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

SPECTREParser::Node_pairContext* SPECTREParser::Value_accessContext::node_pair() {
  return getRuleContext<SPECTREParser::Node_pairContext>(0);
}

SPECTREParser::NodeContext* SPECTREParser::Value_accessContext::node() {
  return getRuleContext<SPECTREParser::NodeContext>(0);
}

tree::TerminalNode* SPECTREParser::Value_accessContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}


size_t SPECTREParser::Value_accessContext::getRuleIndex() const {
  return SPECTREParser::RuleValue_access;
}

void SPECTREParser::Value_accessContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterValue_access(this);
}

void SPECTREParser::Value_accessContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitValue_access(this);
}


antlrcpp::Any SPECTREParser::Value_accessContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitValue_access(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Value_accessContext* SPECTREParser::value_access() {
  Value_accessContext *_localctx = _tracker.createInstance<Value_accessContext>(_ctx, getState());
  enterRule(_localctx, 240, SPECTREParser::RuleValue_access);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1946);
    _errHandler->sync(this);

    _la = _input->LA(1);
    if (_la == SPECTREParser::ID) {
      setState(1945);
      match(SPECTREParser::ID);
    }
    setState(1948);
    match(SPECTREParser::OPEN_ROUND);
    setState(1952);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 332, _ctx)) {
    case 1: {
      setState(1949);
      expression(0);
      break;
    }

    case 2: {
      setState(1950);
      node_pair();
      break;
    }

    case 3: {
      setState(1951);
      node();
      break;
    }

    }
    setState(1954);
    match(SPECTREParser::CLOSE_ROUND);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Value_access_assignContext ------------------------------------------------------------------

SPECTREParser::Value_access_assignContext::Value_access_assignContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Value_accessContext* SPECTREParser::Value_access_assignContext::value_access() {
  return getRuleContext<SPECTREParser::Value_accessContext>(0);
}

tree::TerminalNode* SPECTREParser::Value_access_assignContext::EQUAL() {
  return getToken(SPECTREParser::EQUAL, 0);
}

SPECTREParser::ExpressionContext* SPECTREParser::Value_access_assignContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}


size_t SPECTREParser::Value_access_assignContext::getRuleIndex() const {
  return SPECTREParser::RuleValue_access_assign;
}

void SPECTREParser::Value_access_assignContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterValue_access_assign(this);
}

void SPECTREParser::Value_access_assignContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitValue_access_assign(this);
}


antlrcpp::Any SPECTREParser::Value_access_assignContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitValue_access_assign(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Value_access_assignContext* SPECTREParser::value_access_assign() {
  Value_access_assignContext *_localctx = _tracker.createInstance<Value_access_assignContext>(_ctx, getState());
  enterRule(_localctx, 242, SPECTREParser::RuleValue_access_assign);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1956);
    value_access();
    setState(1957);
    match(SPECTREParser::EQUAL);
    setState(1958);
    expression(0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Time_pairContext ------------------------------------------------------------------

SPECTREParser::Time_pairContext::Time_pairContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Time_pointContext* SPECTREParser::Time_pairContext::time_point() {
  return getRuleContext<SPECTREParser::Time_pointContext>(0);
}

SPECTREParser::ExpressionContext* SPECTREParser::Time_pairContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}

tree::TerminalNode* SPECTREParser::Time_pairContext::OPEN_CURLY() {
  return getToken(SPECTREParser::OPEN_CURLY, 0);
}

tree::TerminalNode* SPECTREParser::Time_pairContext::CLOSE_CURLY() {
  return getToken(SPECTREParser::CLOSE_CURLY, 0);
}


size_t SPECTREParser::Time_pairContext::getRuleIndex() const {
  return SPECTREParser::RuleTime_pair;
}

void SPECTREParser::Time_pairContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTime_pair(this);
}

void SPECTREParser::Time_pairContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTime_pair(this);
}


antlrcpp::Any SPECTREParser::Time_pairContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitTime_pair(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Time_pairContext* SPECTREParser::time_pair() {
  Time_pairContext *_localctx = _tracker.createInstance<Time_pairContext>(_ctx, getState());
  enterRule(_localctx, 244, SPECTREParser::RuleTime_pair);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1968);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 333, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1960);
      time_point();
      setState(1961);
      expression(0);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1963);
      time_point();
      setState(1964);
      match(SPECTREParser::OPEN_CURLY);
      setState(1965);
      expression(0);
      setState(1966);
      match(SPECTREParser::CLOSE_CURLY);
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Time_pointContext ------------------------------------------------------------------

SPECTREParser::Time_pointContext::Time_pointContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::ExpressionContext* SPECTREParser::Time_pointContext::expression() {
  return getRuleContext<SPECTREParser::ExpressionContext>(0);
}


size_t SPECTREParser::Time_pointContext::getRuleIndex() const {
  return SPECTREParser::RuleTime_point;
}

void SPECTREParser::Time_pointContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterTime_point(this);
}

void SPECTREParser::Time_pointContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitTime_point(this);
}


antlrcpp::Any SPECTREParser::Time_pointContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitTime_point(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Time_pointContext* SPECTREParser::time_point() {
  Time_pointContext *_localctx = _tracker.createInstance<Time_pointContext>(_ctx, getState());
  enterRule(_localctx, 246, SPECTREParser::RuleTime_point);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1970);
    expression(0);
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- FilepathContext ------------------------------------------------------------------

SPECTREParser::FilepathContext::FilepathContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

SPECTREParser::Filepath_elementContext* SPECTREParser::FilepathContext::filepath_element() {
  return getRuleContext<SPECTREParser::Filepath_elementContext>(0);
}


size_t SPECTREParser::FilepathContext::getRuleIndex() const {
  return SPECTREParser::RuleFilepath;
}

void SPECTREParser::FilepathContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFilepath(this);
}

void SPECTREParser::FilepathContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFilepath(this);
}


antlrcpp::Any SPECTREParser::FilepathContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitFilepath(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::FilepathContext* SPECTREParser::filepath() {
  FilepathContext *_localctx = _tracker.createInstance<FilepathContext>(_ctx, getState());
  enterRule(_localctx, 248, SPECTREParser::RuleFilepath);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1972);
    filepath_element();
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Filepath_elementContext ------------------------------------------------------------------

SPECTREParser::Filepath_elementContext::Filepath_elementContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Filepath_elementContext::ID() {
  return getToken(SPECTREParser::ID, 0);
}

tree::TerminalNode* SPECTREParser::Filepath_elementContext::STRING() {
  return getToken(SPECTREParser::STRING, 0);
}

SPECTREParser::Filepath_elementContext* SPECTREParser::Filepath_elementContext::filepath_element() {
  return getRuleContext<SPECTREParser::Filepath_elementContext>(0);
}

std::vector<tree::TerminalNode *> SPECTREParser::Filepath_elementContext::APEX() {
  return getTokens(SPECTREParser::APEX);
}

tree::TerminalNode* SPECTREParser::Filepath_elementContext::APEX(size_t i) {
  return getToken(SPECTREParser::APEX, i);
}

tree::TerminalNode* SPECTREParser::Filepath_elementContext::SLASH() {
  return getToken(SPECTREParser::SLASH, 0);
}

tree::TerminalNode* SPECTREParser::Filepath_elementContext::DOT() {
  return getToken(SPECTREParser::DOT, 0);
}

tree::TerminalNode* SPECTREParser::Filepath_elementContext::MINUS() {
  return getToken(SPECTREParser::MINUS, 0);
}

tree::TerminalNode* SPECTREParser::Filepath_elementContext::DOLLAR() {
  return getToken(SPECTREParser::DOLLAR, 0);
}


size_t SPECTREParser::Filepath_elementContext::getRuleIndex() const {
  return SPECTREParser::RuleFilepath_element;
}

void SPECTREParser::Filepath_elementContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterFilepath_element(this);
}

void SPECTREParser::Filepath_elementContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitFilepath_element(this);
}


antlrcpp::Any SPECTREParser::Filepath_elementContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitFilepath_element(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Filepath_elementContext* SPECTREParser::filepath_element() {
  Filepath_elementContext *_localctx = _tracker.createInstance<Filepath_elementContext>(_ctx, getState());
  enterRule(_localctx, 250, SPECTREParser::RuleFilepath_element);

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    setState(1990);
    _errHandler->sync(this);
    switch (getInterpreter<atn::ParserATNSimulator>()->adaptivePredict(_input, 334, _ctx)) {
    case 1: {
      enterOuterAlt(_localctx, 1);
      setState(1974);
      match(SPECTREParser::ID);
      break;
    }

    case 2: {
      enterOuterAlt(_localctx, 2);
      setState(1975);
      match(SPECTREParser::STRING);
      break;
    }

    case 3: {
      enterOuterAlt(_localctx, 3);
      setState(1976);
      match(SPECTREParser::ID);
      setState(1977);
      filepath_element();
      break;
    }

    case 4: {
      enterOuterAlt(_localctx, 4);
      setState(1978);
      match(SPECTREParser::APEX);
      setState(1979);
      filepath_element();
      setState(1980);
      match(SPECTREParser::APEX);
      break;
    }

    case 5: {
      enterOuterAlt(_localctx, 5);
      setState(1982);
      match(SPECTREParser::SLASH);
      setState(1983);
      filepath_element();
      break;
    }

    case 6: {
      enterOuterAlt(_localctx, 6);
      setState(1984);
      match(SPECTREParser::DOT);
      setState(1985);
      filepath_element();
      break;
    }

    case 7: {
      enterOuterAlt(_localctx, 7);
      setState(1986);
      match(SPECTREParser::MINUS);
      setState(1987);
      filepath_element();
      break;
    }

    case 8: {
      enterOuterAlt(_localctx, 8);
      setState(1988);
      match(SPECTREParser::DOLLAR);
      setState(1989);
      filepath_element();
      break;
    }

    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- KeywordContext ------------------------------------------------------------------

SPECTREParser::KeywordContext::KeywordContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::KeywordContext::ALTER() {
  return getToken(SPECTREParser::ALTER, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::ALTERGROUP() {
  return getToken(SPECTREParser::ALTERGROUP, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::OPTIONS() {
  return getToken(SPECTREParser::OPTIONS, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::SET() {
  return getToken(SPECTREParser::SET, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::SHELL() {
  return getToken(SPECTREParser::SHELL, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::INFO() {
  return getToken(SPECTREParser::INFO, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::NODESET() {
  return getToken(SPECTREParser::NODESET, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::IC() {
  return getToken(SPECTREParser::IC, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::ASSERT() {
  return getToken(SPECTREParser::ASSERT, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::CHECK() {
  return getToken(SPECTREParser::CHECK, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::LANGUAGE() {
  return getToken(SPECTREParser::LANGUAGE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::PORTS() {
  return getToken(SPECTREParser::PORTS, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::WAVE() {
  return getToken(SPECTREParser::WAVE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::PWL() {
  return getToken(SPECTREParser::PWL, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::SIN() {
  return getToken(SPECTREParser::SIN, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::SFFM() {
  return getToken(SPECTREParser::SFFM, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::PULSE() {
  return getToken(SPECTREParser::PULSE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::COEFFS() {
  return getToken(SPECTREParser::COEFFS, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::INSENSITIVE() {
  return getToken(SPECTREParser::INSENSITIVE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::IF() {
  return getToken(SPECTREParser::IF, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::ELSE() {
  return getToken(SPECTREParser::ELSE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::PARAMETERS() {
  return getToken(SPECTREParser::PARAMETERS, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::ANALOGMODEL() {
  return getToken(SPECTREParser::ANALOGMODEL, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::CHECKPOINT() {
  return getToken(SPECTREParser::CHECKPOINT, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::SPECTRE() {
  return getToken(SPECTREParser::SPECTRE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::SPICE() {
  return getToken(SPECTREParser::SPICE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::STATISTICS() {
  return getToken(SPECTREParser::STATISTICS, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::PROCESS() {
  return getToken(SPECTREParser::PROCESS, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::CORRELATE() {
  return getToken(SPECTREParser::CORRELATE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::TRUNCATE() {
  return getToken(SPECTREParser::TRUNCATE, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::MISMATCH() {
  return getToken(SPECTREParser::MISMATCH, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::VARY() {
  return getToken(SPECTREParser::VARY, 0);
}

tree::TerminalNode* SPECTREParser::KeywordContext::RELIABILITY() {
  return getToken(SPECTREParser::RELIABILITY, 0);
}


size_t SPECTREParser::KeywordContext::getRuleIndex() const {
  return SPECTREParser::RuleKeyword;
}

void SPECTREParser::KeywordContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterKeyword(this);
}

void SPECTREParser::KeywordContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitKeyword(this);
}


antlrcpp::Any SPECTREParser::KeywordContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitKeyword(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::KeywordContext* SPECTREParser::keyword() {
  KeywordContext *_localctx = _tracker.createInstance<KeywordContext>(_ctx, getState());
  enterRule(_localctx, 252, SPECTREParser::RuleKeyword);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1992);
    _la = _input->LA(1);
    if (!((((_la & ~ 0x3fULL) == 0) &&
      ((1ULL << _la) & ((1ULL << SPECTREParser::ALTER)
      | (1ULL << SPECTREParser::ALTERGROUP)
      | (1ULL << SPECTREParser::OPTIONS)
      | (1ULL << SPECTREParser::SET)
      | (1ULL << SPECTREParser::SHELL)
      | (1ULL << SPECTREParser::INFO)
      | (1ULL << SPECTREParser::NODESET)
      | (1ULL << SPECTREParser::IC)
      | (1ULL << SPECTREParser::ASSERT)
      | (1ULL << SPECTREParser::CHECK)
      | (1ULL << SPECTREParser::LANGUAGE)
      | (1ULL << SPECTREParser::PORTS)
      | (1ULL << SPECTREParser::WAVE)
      | (1ULL << SPECTREParser::PWL)
      | (1ULL << SPECTREParser::SIN)
      | (1ULL << SPECTREParser::SFFM)
      | (1ULL << SPECTREParser::PULSE)
      | (1ULL << SPECTREParser::COEFFS)
      | (1ULL << SPECTREParser::INSENSITIVE)
      | (1ULL << SPECTREParser::IF)
      | (1ULL << SPECTREParser::ELSE)
      | (1ULL << SPECTREParser::PARAMETERS)
      | (1ULL << SPECTREParser::ANALOGMODEL)
      | (1ULL << SPECTREParser::CHECKPOINT)
      | (1ULL << SPECTREParser::SPECTRE)
      | (1ULL << SPECTREParser::SPICE)
      | (1ULL << SPECTREParser::STATISTICS)
      | (1ULL << SPECTREParser::PROCESS)
      | (1ULL << SPECTREParser::CORRELATE)
      | (1ULL << SPECTREParser::TRUNCATE)
      | (1ULL << SPECTREParser::MISMATCH)
      | (1ULL << SPECTREParser::VARY)
      | (1ULL << SPECTREParser::RELIABILITY))) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Analysis_typeContext ------------------------------------------------------------------

SPECTREParser::Analysis_typeContext::Analysis_typeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::AC() {
  return getToken(SPECTREParser::AC, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::ACMATCH() {
  return getToken(SPECTREParser::ACMATCH, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::DC() {
  return getToken(SPECTREParser::DC, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::DCMATCH() {
  return getToken(SPECTREParser::DCMATCH, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::ENVLP() {
  return getToken(SPECTREParser::ENVLP, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::SP() {
  return getToken(SPECTREParser::SP, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::STB() {
  return getToken(SPECTREParser::STB, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::SWEEP() {
  return getToken(SPECTREParser::SWEEP, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::TDR() {
  return getToken(SPECTREParser::TDR, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::TRAN() {
  return getToken(SPECTREParser::TRAN, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::XF() {
  return getToken(SPECTREParser::XF, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::PAC() {
  return getToken(SPECTREParser::PAC, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::PDISTO() {
  return getToken(SPECTREParser::PDISTO, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::PNOISE() {
  return getToken(SPECTREParser::PNOISE, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::PSP() {
  return getToken(SPECTREParser::PSP, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::PSS() {
  return getToken(SPECTREParser::PSS, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::PXF() {
  return getToken(SPECTREParser::PXF, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::PZ() {
  return getToken(SPECTREParser::PZ, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::QPAC() {
  return getToken(SPECTREParser::QPAC, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::QPNOISE() {
  return getToken(SPECTREParser::QPNOISE, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::QPSP() {
  return getToken(SPECTREParser::QPSP, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::QPSS() {
  return getToken(SPECTREParser::QPSS, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::QPXF() {
  return getToken(SPECTREParser::QPXF, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::SENS() {
  return getToken(SPECTREParser::SENS, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::MONTECARLO() {
  return getToken(SPECTREParser::MONTECARLO, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::NOISE() {
  return getToken(SPECTREParser::NOISE, 0);
}

tree::TerminalNode* SPECTREParser::Analysis_typeContext::CHECKLIMIT() {
  return getToken(SPECTREParser::CHECKLIMIT, 0);
}


size_t SPECTREParser::Analysis_typeContext::getRuleIndex() const {
  return SPECTREParser::RuleAnalysis_type;
}

void SPECTREParser::Analysis_typeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterAnalysis_type(this);
}

void SPECTREParser::Analysis_typeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitAnalysis_type(this);
}


antlrcpp::Any SPECTREParser::Analysis_typeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitAnalysis_type(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Analysis_typeContext* SPECTREParser::analysis_type() {
  Analysis_typeContext *_localctx = _tracker.createInstance<Analysis_typeContext>(_ctx, getState());
  enterRule(_localctx, 254, SPECTREParser::RuleAnalysis_type);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1994);
    _la = _input->LA(1);
    if (!(((((_la - 52) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 52)) & ((1ULL << (SPECTREParser::AC - 52))
      | (1ULL << (SPECTREParser::ACMATCH - 52))
      | (1ULL << (SPECTREParser::DC - 52))
      | (1ULL << (SPECTREParser::DCMATCH - 52))
      | (1ULL << (SPECTREParser::ENVLP - 52))
      | (1ULL << (SPECTREParser::SP - 52))
      | (1ULL << (SPECTREParser::STB - 52))
      | (1ULL << (SPECTREParser::SWEEP - 52))
      | (1ULL << (SPECTREParser::TDR - 52))
      | (1ULL << (SPECTREParser::TRAN - 52))
      | (1ULL << (SPECTREParser::XF - 52))
      | (1ULL << (SPECTREParser::PAC - 52))
      | (1ULL << (SPECTREParser::PDISTO - 52))
      | (1ULL << (SPECTREParser::PNOISE - 52))
      | (1ULL << (SPECTREParser::PSP - 52))
      | (1ULL << (SPECTREParser::PSS - 52))
      | (1ULL << (SPECTREParser::PXF - 52))
      | (1ULL << (SPECTREParser::PZ - 52))
      | (1ULL << (SPECTREParser::QPAC - 52))
      | (1ULL << (SPECTREParser::QPNOISE - 52))
      | (1ULL << (SPECTREParser::QPSP - 52))
      | (1ULL << (SPECTREParser::QPSS - 52))
      | (1ULL << (SPECTREParser::QPXF - 52))
      | (1ULL << (SPECTREParser::SENS - 52))
      | (1ULL << (SPECTREParser::MONTECARLO - 52))
      | (1ULL << (SPECTREParser::NOISE - 52))
      | (1ULL << (SPECTREParser::CHECKLIMIT - 52)))) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

//----------------- Component_typeContext ------------------------------------------------------------------

SPECTREParser::Component_typeContext::Component_typeContext(ParserRuleContext *parent, size_t invokingState)
  : ParserRuleContext(parent, invokingState) {
}

tree::TerminalNode* SPECTREParser::Component_typeContext::A2D() {
  return getToken(SPECTREParser::A2D, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::B3SOIPD() {
  return getToken(SPECTREParser::B3SOIPD, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BJT() {
  return getToken(SPECTREParser::BJT, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BJT301() {
  return getToken(SPECTREParser::BJT301, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BJT500() {
  return getToken(SPECTREParser::BJT500, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BJT503() {
  return getToken(SPECTREParser::BJT503, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BJT504() {
  return getToken(SPECTREParser::BJT504, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BJT504T() {
  return getToken(SPECTREParser::BJT504T, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BSIM1() {
  return getToken(SPECTREParser::BSIM1, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BSIM2() {
  return getToken(SPECTREParser::BSIM2, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BSIM3() {
  return getToken(SPECTREParser::BSIM3, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BSIM3V3() {
  return getToken(SPECTREParser::BSIM3V3, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BSIM4() {
  return getToken(SPECTREParser::BSIM4, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BSIMSOI() {
  return getToken(SPECTREParser::BSIMSOI, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BTASOI() {
  return getToken(SPECTREParser::BTASOI, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::CAPACITOR() {
  return getToken(SPECTREParser::CAPACITOR, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::CCCS() {
  return getToken(SPECTREParser::CCCS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::CCVS() {
  return getToken(SPECTREParser::CCVS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::CKTROM() {
  return getToken(SPECTREParser::CKTROM, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::CORE() {
  return getToken(SPECTREParser::CORE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::D2A() {
  return getToken(SPECTREParser::D2A, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::DELAY() {
  return getToken(SPECTREParser::DELAY, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::DIO500() {
  return getToken(SPECTREParser::DIO500, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::DIODE() {
  return getToken(SPECTREParser::DIODE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::EKV() {
  return getToken(SPECTREParser::EKV, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::FOURIER() {
  return getToken(SPECTREParser::FOURIER, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::GAAS() {
  return getToken(SPECTREParser::GAAS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::HBT() {
  return getToken(SPECTREParser::HBT, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::HISIM() {
  return getToken(SPECTREParser::HISIM, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::HVMOS() {
  return getToken(SPECTREParser::HVMOS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::INDUCTOR() {
  return getToken(SPECTREParser::INDUCTOR, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::INTCAP() {
  return getToken(SPECTREParser::INTCAP, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::IPROBE() {
  return getToken(SPECTREParser::IPROBE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::ISOURCE() {
  return getToken(SPECTREParser::ISOURCE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::JFET() {
  return getToken(SPECTREParser::JFET, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::JUNCAP() {
  return getToken(SPECTREParser::JUNCAP, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MISNAN() {
  return getToken(SPECTREParser::MISNAN, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS0() {
  return getToken(SPECTREParser::MOS0, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS1() {
  return getToken(SPECTREParser::MOS1, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS1000() {
  return getToken(SPECTREParser::MOS1000, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS1100() {
  return getToken(SPECTREParser::MOS1100, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS11010() {
  return getToken(SPECTREParser::MOS11010, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS11011() {
  return getToken(SPECTREParser::MOS11011, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS15() {
  return getToken(SPECTREParser::MOS15, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS2() {
  return getToken(SPECTREParser::MOS2, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS3() {
  return getToken(SPECTREParser::MOS3, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS30() {
  return getToken(SPECTREParser::MOS30, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS3002() {
  return getToken(SPECTREParser::MOS3002, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS3100() {
  return getToken(SPECTREParser::MOS3100, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS40() {
  return getToken(SPECTREParser::MOS40, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS705() {
  return getToken(SPECTREParser::MOS705, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS902() {
  return getToken(SPECTREParser::MOS902, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MOS903() {
  return getToken(SPECTREParser::MOS903, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MSLINE() {
  return getToken(SPECTREParser::MSLINE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MTLINE() {
  return getToken(SPECTREParser::MTLINE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::MUTUAL_INDUCTOR() {
  return getToken(SPECTREParser::MUTUAL_INDUCTOR, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::NODCAP() {
  return getToken(SPECTREParser::NODCAP, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::NODE() {
  return getToken(SPECTREParser::NODE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::NPORT() {
  return getToken(SPECTREParser::NPORT, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::PARAMTEST() {
  return getToken(SPECTREParser::PARAMTEST, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::PCCCS() {
  return getToken(SPECTREParser::PCCCS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::PCCVS() {
  return getToken(SPECTREParser::PCCVS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::PHY_RES() {
  return getToken(SPECTREParser::PHY_RES, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::PORT() {
  return getToken(SPECTREParser::PORT, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::PSITFT() {
  return getToken(SPECTREParser::PSITFT, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::PVCCS() {
  return getToken(SPECTREParser::PVCCS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::PVCVS() {
  return getToken(SPECTREParser::PVCVS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::QUANTITY() {
  return getToken(SPECTREParser::QUANTITY, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::RDIFF() {
  return getToken(SPECTREParser::RDIFF, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::RELAY() {
  return getToken(SPECTREParser::RELAY, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::RESISTOR() {
  return getToken(SPECTREParser::RESISTOR, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::SCCCS() {
  return getToken(SPECTREParser::SCCCS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::SCCVS() {
  return getToken(SPECTREParser::SCCVS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::SVCCS() {
  return getToken(SPECTREParser::SVCCS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::SVCVS() {
  return getToken(SPECTREParser::SVCVS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::SWITCH() {
  return getToken(SPECTREParser::SWITCH, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::TLINE() {
  return getToken(SPECTREParser::TLINE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::TOM2() {
  return getToken(SPECTREParser::TOM2, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::TOM3() {
  return getToken(SPECTREParser::TOM3, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::TRANSFORMER() {
  return getToken(SPECTREParser::TRANSFORMER, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::VBIC() {
  return getToken(SPECTREParser::VBIC, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::VCCS() {
  return getToken(SPECTREParser::VCCS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::VCVS() {
  return getToken(SPECTREParser::VCVS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::VSOURCE() {
  return getToken(SPECTREParser::VSOURCE, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::WINDING() {
  return getToken(SPECTREParser::WINDING, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::ZCCCS() {
  return getToken(SPECTREParser::ZCCCS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::ZCCVS() {
  return getToken(SPECTREParser::ZCCVS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::ZVCCS() {
  return getToken(SPECTREParser::ZVCCS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::ZVCVS() {
  return getToken(SPECTREParser::ZVCVS, 0);
}

tree::TerminalNode* SPECTREParser::Component_typeContext::BSOURCE() {
  return getToken(SPECTREParser::BSOURCE, 0);
}


size_t SPECTREParser::Component_typeContext::getRuleIndex() const {
  return SPECTREParser::RuleComponent_type;
}

void SPECTREParser::Component_typeContext::enterRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->enterComponent_type(this);
}

void SPECTREParser::Component_typeContext::exitRule(tree::ParseTreeListener *listener) {
  auto parserListener = dynamic_cast<SPECTREParserListener *>(listener);
  if (parserListener != nullptr)
    parserListener->exitComponent_type(this);
}


antlrcpp::Any SPECTREParser::Component_typeContext::accept(tree::ParseTreeVisitor *visitor) {
  if (auto parserVisitor = dynamic_cast<SPECTREParserVisitor*>(visitor))
    return parserVisitor->visitComponent_type(this);
  else
    return visitor->visitChildren(this);
}

SPECTREParser::Component_typeContext* SPECTREParser::component_type() {
  Component_typeContext *_localctx = _tracker.createInstance<Component_typeContext>(_ctx, getState());
  enterRule(_localctx, 256, SPECTREParser::RuleComponent_type);
  size_t _la = 0;

  auto onExit = finally([=] {
    exitRule();
  });
  try {
    enterOuterAlt(_localctx, 1);
    setState(1996);
    _la = _input->LA(1);
    if (!(((((_la - 79) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 79)) & ((1ULL << (SPECTREParser::A2D - 79))
      | (1ULL << (SPECTREParser::B3SOIPD - 79))
      | (1ULL << (SPECTREParser::BJT - 79))
      | (1ULL << (SPECTREParser::BJT301 - 79))
      | (1ULL << (SPECTREParser::BJT500 - 79))
      | (1ULL << (SPECTREParser::BJT503 - 79))
      | (1ULL << (SPECTREParser::BJT504 - 79))
      | (1ULL << (SPECTREParser::BJT504T - 79))
      | (1ULL << (SPECTREParser::BSIM1 - 79))
      | (1ULL << (SPECTREParser::BSIM2 - 79))
      | (1ULL << (SPECTREParser::BSIM3 - 79))
      | (1ULL << (SPECTREParser::BSIM3V3 - 79))
      | (1ULL << (SPECTREParser::BSIM4 - 79))
      | (1ULL << (SPECTREParser::BSIMSOI - 79))
      | (1ULL << (SPECTREParser::BTASOI - 79))
      | (1ULL << (SPECTREParser::CAPACITOR - 79))
      | (1ULL << (SPECTREParser::CCCS - 79))
      | (1ULL << (SPECTREParser::CCVS - 79))
      | (1ULL << (SPECTREParser::CKTROM - 79))
      | (1ULL << (SPECTREParser::CORE - 79))
      | (1ULL << (SPECTREParser::D2A - 79))
      | (1ULL << (SPECTREParser::DELAY - 79))
      | (1ULL << (SPECTREParser::DIO500 - 79))
      | (1ULL << (SPECTREParser::DIODE - 79))
      | (1ULL << (SPECTREParser::EKV - 79))
      | (1ULL << (SPECTREParser::FOURIER - 79))
      | (1ULL << (SPECTREParser::GAAS - 79))
      | (1ULL << (SPECTREParser::HBT - 79))
      | (1ULL << (SPECTREParser::HISIM - 79))
      | (1ULL << (SPECTREParser::HVMOS - 79))
      | (1ULL << (SPECTREParser::INDUCTOR - 79))
      | (1ULL << (SPECTREParser::INTCAP - 79))
      | (1ULL << (SPECTREParser::IPROBE - 79))
      | (1ULL << (SPECTREParser::ISOURCE - 79))
      | (1ULL << (SPECTREParser::JFET - 79))
      | (1ULL << (SPECTREParser::JUNCAP - 79))
      | (1ULL << (SPECTREParser::MISNAN - 79))
      | (1ULL << (SPECTREParser::MOS11011 - 79))
      | (1ULL << (SPECTREParser::MOS11010 - 79))
      | (1ULL << (SPECTREParser::MOS3002 - 79))
      | (1ULL << (SPECTREParser::MOS3100 - 79))
      | (1ULL << (SPECTREParser::MOS1000 - 79))
      | (1ULL << (SPECTREParser::MOS1100 - 79))
      | (1ULL << (SPECTREParser::MUTUAL_INDUCTOR - 79))
      | (1ULL << (SPECTREParser::MSLINE - 79))
      | (1ULL << (SPECTREParser::MTLINE - 79))
      | (1ULL << (SPECTREParser::MOS705 - 79))
      | (1ULL << (SPECTREParser::MOS902 - 79))
      | (1ULL << (SPECTREParser::MOS903 - 79))
      | (1ULL << (SPECTREParser::MOS30 - 79))
      | (1ULL << (SPECTREParser::MOS40 - 79))
      | (1ULL << (SPECTREParser::MOS15 - 79))
      | (1ULL << (SPECTREParser::MOS0 - 79))
      | (1ULL << (SPECTREParser::MOS1 - 79))
      | (1ULL << (SPECTREParser::MOS2 - 79))
      | (1ULL << (SPECTREParser::MOS3 - 79))
      | (1ULL << (SPECTREParser::NODCAP - 79))
      | (1ULL << (SPECTREParser::NODE - 79))
      | (1ULL << (SPECTREParser::NPORT - 79))
      | (1ULL << (SPECTREParser::PARAMTEST - 79))
      | (1ULL << (SPECTREParser::PCCCS - 79))
      | (1ULL << (SPECTREParser::PCCVS - 79))
      | (1ULL << (SPECTREParser::PHY_RES - 79))
      | (1ULL << (SPECTREParser::PORT - 79)))) != 0) || ((((_la - 143) & ~ 0x3fULL) == 0) &&
      ((1ULL << (_la - 143)) & ((1ULL << (SPECTREParser::PSITFT - 143))
      | (1ULL << (SPECTREParser::PVCCS - 143))
      | (1ULL << (SPECTREParser::PVCVS - 143))
      | (1ULL << (SPECTREParser::QUANTITY - 143))
      | (1ULL << (SPECTREParser::RDIFF - 143))
      | (1ULL << (SPECTREParser::RELAY - 143))
      | (1ULL << (SPECTREParser::RESISTOR - 143))
      | (1ULL << (SPECTREParser::SCCCS - 143))
      | (1ULL << (SPECTREParser::SCCVS - 143))
      | (1ULL << (SPECTREParser::SVCCS - 143))
      | (1ULL << (SPECTREParser::SVCVS - 143))
      | (1ULL << (SPECTREParser::SWITCH - 143))
      | (1ULL << (SPECTREParser::TLINE - 143))
      | (1ULL << (SPECTREParser::TOM2 - 143))
      | (1ULL << (SPECTREParser::TOM3 - 143))
      | (1ULL << (SPECTREParser::TRANSFORMER - 143))
      | (1ULL << (SPECTREParser::VBIC - 143))
      | (1ULL << (SPECTREParser::VCCS - 143))
      | (1ULL << (SPECTREParser::VCVS - 143))
      | (1ULL << (SPECTREParser::VSOURCE - 143))
      | (1ULL << (SPECTREParser::WINDING - 143))
      | (1ULL << (SPECTREParser::ZCCCS - 143))
      | (1ULL << (SPECTREParser::ZCCVS - 143))
      | (1ULL << (SPECTREParser::ZVCCS - 143))
      | (1ULL << (SPECTREParser::ZVCVS - 143))
      | (1ULL << (SPECTREParser::BSOURCE - 143)))) != 0))) {
    _errHandler->recoverInline(this);
    }
    else {
      _errHandler->reportMatch(this);
      consume();
    }
   
  }
  catch (RecognitionException &e) {
    _errHandler->reportError(this, e);
    _localctx->exception = std::current_exception();
    _errHandler->recover(this, _localctx->exception);
  }

  return _localctx;
}

bool SPECTREParser::sempred(RuleContext *context, size_t ruleIndex, size_t predicateIndex) {
  switch (ruleIndex) {
    case 110: return expressionSempred(dynamic_cast<ExpressionContext *>(context), predicateIndex);

  default:
    break;
  }
  return true;
}

bool SPECTREParser::expressionSempred(ExpressionContext *_localctx, size_t predicateIndex) {
  switch (predicateIndex) {
    case 0: return precpred(_ctx, 14);
    case 1: return precpred(_ctx, 12);
    case 2: return precpred(_ctx, 11);
    case 3: return precpred(_ctx, 10);
    case 4: return precpred(_ctx, 9);
    case 5: return precpred(_ctx, 8);
    case 6: return precpred(_ctx, 7);
    case 7: return precpred(_ctx, 6);
    case 8: return precpred(_ctx, 5);
    case 9: return precpred(_ctx, 4);
    case 10: return precpred(_ctx, 3);
    case 11: return precpred(_ctx, 2);

  default:
    break;
  }
  return true;
}

// Static vars and initialization.
std::vector<dfa::DFA> SPECTREParser::_decisionToDFA;
atn::PredictionContextCache SPECTREParser::_sharedContextCache;

// We own the ATN which in turn owns the ATN states.
atn::ATN SPECTREParser::_atn;
std::vector<uint16_t> SPECTREParser::_serializedATN;

std::vector<std::string> SPECTREParser::_ruleNames = {
  "netlist", "netlist_title", "netlist_entity", "include", "standard_include", 
  "cpp_include", "ahdl_include", "lang", "lang_statement", "library", "library_header", 
  "library_content", "library_footer", "section", "section_header", "section_content", 
  "section_footer", "analogmodel", "subckt", "subckt_header", "subckt_content", 
  "subckt_footer", "if_statement", "if_alternative", "if_body", "analysis", 
  "ac", "acmatch", "dc", "dcmatch", "envlp", "sp", "stb", "sweep", "sweep_header", 
  "sweep_content", "sweep_footer", "tdr", "tran", "xf", "pac", "pdisto", 
  "pnoise", "psp", "pss", "pxf", "pz", "qpac", "qpnoise", "qpsp", "qpss", 
  "qpxf", "sens", "sens_output_variables_list", "sens_design_parameters_list", 
  "sens_analyses_list", "montecarlo", "montecarlo_header", "montecarlo_content", 
  "montecarlo_export", "montecarlo_footer", "noise", "checklimit", "global", 
  "model", "model_name", "model_master", "control", "alter", "altergroup", 
  "altergroup_header", "altergroup_content", "altergroup_footer", "assert_statement", 
  "check_statement", "save", "option", "set", "shell", "info", "nodeset", 
  "ic", "statistics", "statistics_header", "statistics_content", "statistics_footer", 
  "process", "mismatch", "correlate", "truncate", "vary", "reliability", 
  "reliability_header", "reliability_content", "reliability_footer", "reliability_control", 
  "global_declarations", "component", "component_id", "component_connection", 
  "component_term", "component_master", "component_attribute", "component_value_list", 
  "node_list", "node_list_item", "node_mapping", "node_pair", "node_branch", 
  "node", "expression", "expression_function_call", "expression_atom", "parameter_list", 
  "parameter_list_item", "array_expression", "array_item", "parameter_assign", 
  "parameter_id", "parameter_access", "value_access", "value_access_assign", 
  "time_pair", "time_point", "filepath", "filepath_element", "keyword", 
  "analysis_type", "component_type"
};

std::vector<std::string> SPECTREParser::_literalNames = {
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", 
  "", "", "", "", "", "", "", "'='", "'!'", "'<'", "'>'", "", "", "", "", 
  "", "", "", "", "", "", "", "", "'and'", "'or'", "':'", "';'", "'+'", 
  "'-'", "'*'", "'('", "')'", "'['", "']'", "'{'", "'}'", "'?'", "','", 
  "'$'", "'&'", "'.'", "'_'", "'@'", "'#'", "'\\'", "'/'", "'''", "'\"'", 
  "'|'", "'%'", "'^'", "'~'"
};

std::vector<std::string> SPECTREParser::_symbolicNames = {
  "", "BLOCK_COMMENT", "LINE_COMMENT", "STAR_COMMENT", "GLOBAL", "INCLUDE", 
  "CPP_INCLUDE", "AHDL_INCLUDE", "LIBRARY", "LIBRARY_END", "SECTION", "SECTION_END", 
  "SUBCKT", "INLINE_SUBCKT", "SUBCKT_END", "SIMULATOR", "MODEL", "EXPORT", 
  "SAVE", "ALTER", "ALTERGROUP", "OPTIONS", "SET", "SHELL", "INFO", "NODESET", 
  "IC", "ASSERT", "CHECK", "LANGUAGE", "PORTS", "WAVE", "PWL", "SIN", "SFFM", 
  "PULSE", "COEFFS", "INSENSITIVE", "IF", "ELSE", "PARAMETERS", "ANALOGMODEL", 
  "CHECKPOINT", "SPECTRE", "SPICE", "STATISTICS", "PROCESS", "CORRELATE", 
  "TRUNCATE", "MISMATCH", "VARY", "RELIABILITY", "AC", "ACMATCH", "DC", 
  "DCMATCH", "ENVLP", "SP", "STB", "SWEEP", "TDR", "TRAN", "XF", "PAC", 
  "PDISTO", "PNOISE", "PSP", "PSS", "PXF", "PZ", "QPAC", "QPNOISE", "QPSP", 
  "QPSS", "QPXF", "SENS", "MONTECARLO", "NOISE", "CHECKLIMIT", "A2D", "B3SOIPD", 
  "BJT", "BJT301", "BJT500", "BJT503", "BJT504", "BJT504T", "BSIM1", "BSIM2", 
  "BSIM3", "BSIM3V3", "BSIM4", "BSIMSOI", "BTASOI", "CAPACITOR", "CCCS", 
  "CCVS", "CKTROM", "CORE", "D2A", "DELAY", "DIO500", "DIODE", "EKV", "FOURIER", 
  "GAAS", "HBT", "HISIM", "HVMOS", "INDUCTOR", "INTCAP", "IPROBE", "ISOURCE", 
  "JFET", "JUNCAP", "MISNAN", "MOS11011", "MOS11010", "MOS3002", "MOS3100", 
  "MOS1000", "MOS1100", "MUTUAL_INDUCTOR", "MSLINE", "MTLINE", "MOS705", 
  "MOS902", "MOS903", "MOS30", "MOS40", "MOS15", "MOS0", "MOS1", "MOS2", 
  "MOS3", "NODCAP", "NODE", "NPORT", "PARAMTEST", "PCCCS", "PCCVS", "PHY_RES", 
  "PORT", "PSITFT", "PVCCS", "PVCVS", "QUANTITY", "RDIFF", "RELAY", "RESISTOR", 
  "SCCCS", "SCCVS", "SVCCS", "SVCVS", "SWITCH", "TLINE", "TOM2", "TOM3", 
  "TRANSFORMER", "VBIC", "VCCS", "VCVS", "VSOURCE", "WINDING", "ZCCCS", 
  "ZCCVS", "ZVCCS", "ZVCVS", "BSOURCE", "EQUAL", "EXCLAMATION_MARK", "LESS_THAN", 
  "GREATER_THAN", "LESS_THAN_EQUAL", "GREATER_THAN_EQUAL", "LOGIC_EQUAL", 
  "LOGIC_NOT_EQUAL", "LOGIC_AND", "LOGIC_OR", "LOGIC_BITWISE_AND", "LOGIC_BITWISE_OR", 
  "LOGIC_XOR", "BITWISE_SHIFT_LEFT", "BITWISE_SHIFT_RIGHT", "POWER_OPERATOR", 
  "AND", "OR", "COLON", "SEMICOLON", "PLUS", "MINUS", "STAR", "OPEN_ROUND", 
  "CLOSE_ROUND", "OPEN_SQUARE", "CLOSE_SQUARE", "OPEN_CURLY", "CLOSE_CURLY", 
  "QUESTION_MARK", "COMMA", "DOLLAR", "AMPERSAND", "DOT", "UNDERSCORE", 
  "AT_SIGN", "POUND_SIGN", "BACKSLASH", "SLASH", "APEX", "QUOTES", "PIPE", 
  "PERCENT", "CARET", "TILDE", "ARROW", "NUMBER", "ID", "STRING", "PERCENTAGE", 
  "COMPLEX", "WS", "NL", "CNL"
};

dfa::Vocabulary SPECTREParser::_vocabulary(_literalNames, _symbolicNames);

std::vector<std::string> SPECTREParser::_tokenNames;

SPECTREParser::Initializer::Initializer() {
	for (size_t i = 0; i < _symbolicNames.size(); ++i) {
		std::string name = _vocabulary.getLiteralName(i);
		if (name.empty()) {
			name = _vocabulary.getSymbolicName(i);
		}

		if (name.empty()) {
			_tokenNames.push_back("<INVALID>");
		} else {
      _tokenNames.push_back(name);
    }
	}

  _serializedATN = {
    0x3, 0x608b, 0xa72a, 0x8133, 0xb9ed, 0x417c, 0x3be7, 0x7786, 0x5964, 
    0x3, 0xe0, 0x7d1, 0x4, 0x2, 0x9, 0x2, 0x4, 0x3, 0x9, 0x3, 0x4, 0x4, 
    0x9, 0x4, 0x4, 0x5, 0x9, 0x5, 0x4, 0x6, 0x9, 0x6, 0x4, 0x7, 0x9, 0x7, 
    0x4, 0x8, 0x9, 0x8, 0x4, 0x9, 0x9, 0x9, 0x4, 0xa, 0x9, 0xa, 0x4, 0xb, 
    0x9, 0xb, 0x4, 0xc, 0x9, 0xc, 0x4, 0xd, 0x9, 0xd, 0x4, 0xe, 0x9, 0xe, 
    0x4, 0xf, 0x9, 0xf, 0x4, 0x10, 0x9, 0x10, 0x4, 0x11, 0x9, 0x11, 0x4, 
    0x12, 0x9, 0x12, 0x4, 0x13, 0x9, 0x13, 0x4, 0x14, 0x9, 0x14, 0x4, 0x15, 
    0x9, 0x15, 0x4, 0x16, 0x9, 0x16, 0x4, 0x17, 0x9, 0x17, 0x4, 0x18, 0x9, 
    0x18, 0x4, 0x19, 0x9, 0x19, 0x4, 0x1a, 0x9, 0x1a, 0x4, 0x1b, 0x9, 0x1b, 
    0x4, 0x1c, 0x9, 0x1c, 0x4, 0x1d, 0x9, 0x1d, 0x4, 0x1e, 0x9, 0x1e, 0x4, 
    0x1f, 0x9, 0x1f, 0x4, 0x20, 0x9, 0x20, 0x4, 0x21, 0x9, 0x21, 0x4, 0x22, 
    0x9, 0x22, 0x4, 0x23, 0x9, 0x23, 0x4, 0x24, 0x9, 0x24, 0x4, 0x25, 0x9, 
    0x25, 0x4, 0x26, 0x9, 0x26, 0x4, 0x27, 0x9, 0x27, 0x4, 0x28, 0x9, 0x28, 
    0x4, 0x29, 0x9, 0x29, 0x4, 0x2a, 0x9, 0x2a, 0x4, 0x2b, 0x9, 0x2b, 0x4, 
    0x2c, 0x9, 0x2c, 0x4, 0x2d, 0x9, 0x2d, 0x4, 0x2e, 0x9, 0x2e, 0x4, 0x2f, 
    0x9, 0x2f, 0x4, 0x30, 0x9, 0x30, 0x4, 0x31, 0x9, 0x31, 0x4, 0x32, 0x9, 
    0x32, 0x4, 0x33, 0x9, 0x33, 0x4, 0x34, 0x9, 0x34, 0x4, 0x35, 0x9, 0x35, 
    0x4, 0x36, 0x9, 0x36, 0x4, 0x37, 0x9, 0x37, 0x4, 0x38, 0x9, 0x38, 0x4, 
    0x39, 0x9, 0x39, 0x4, 0x3a, 0x9, 0x3a, 0x4, 0x3b, 0x9, 0x3b, 0x4, 0x3c, 
    0x9, 0x3c, 0x4, 0x3d, 0x9, 0x3d, 0x4, 0x3e, 0x9, 0x3e, 0x4, 0x3f, 0x9, 
    0x3f, 0x4, 0x40, 0x9, 0x40, 0x4, 0x41, 0x9, 0x41, 0x4, 0x42, 0x9, 0x42, 
    0x4, 0x43, 0x9, 0x43, 0x4, 0x44, 0x9, 0x44, 0x4, 0x45, 0x9, 0x45, 0x4, 
    0x46, 0x9, 0x46, 0x4, 0x47, 0x9, 0x47, 0x4, 0x48, 0x9, 0x48, 0x4, 0x49, 
    0x9, 0x49, 0x4, 0x4a, 0x9, 0x4a, 0x4, 0x4b, 0x9, 0x4b, 0x4, 0x4c, 0x9, 
    0x4c, 0x4, 0x4d, 0x9, 0x4d, 0x4, 0x4e, 0x9, 0x4e, 0x4, 0x4f, 0x9, 0x4f, 
    0x4, 0x50, 0x9, 0x50, 0x4, 0x51, 0x9, 0x51, 0x4, 0x52, 0x9, 0x52, 0x4, 
    0x53, 0x9, 0x53, 0x4, 0x54, 0x9, 0x54, 0x4, 0x55, 0x9, 0x55, 0x4, 0x56, 
    0x9, 0x56, 0x4, 0x57, 0x9, 0x57, 0x4, 0x58, 0x9, 0x58, 0x4, 0x59, 0x9, 
    0x59, 0x4, 0x5a, 0x9, 0x5a, 0x4, 0x5b, 0x9, 0x5b, 0x4, 0x5c, 0x9, 0x5c, 
    0x4, 0x5d, 0x9, 0x5d, 0x4, 0x5e, 0x9, 0x5e, 0x4, 0x5f, 0x9, 0x5f, 0x4, 
    0x60, 0x9, 0x60, 0x4, 0x61, 0x9, 0x61, 0x4, 0x62, 0x9, 0x62, 0x4, 0x63, 
    0x9, 0x63, 0x4, 0x64, 0x9, 0x64, 0x4, 0x65, 0x9, 0x65, 0x4, 0x66, 0x9, 
    0x66, 0x4, 0x67, 0x9, 0x67, 0x4, 0x68, 0x9, 0x68, 0x4, 0x69, 0x9, 0x69, 
    0x4, 0x6a, 0x9, 0x6a, 0x4, 0x6b, 0x9, 0x6b, 0x4, 0x6c, 0x9, 0x6c, 0x4, 
    0x6d, 0x9, 0x6d, 0x4, 0x6e, 0x9, 0x6e, 0x4, 0x6f, 0x9, 0x6f, 0x4, 0x70, 
    0x9, 0x70, 0x4, 0x71, 0x9, 0x71, 0x4, 0x72, 0x9, 0x72, 0x4, 0x73, 0x9, 
    0x73, 0x4, 0x74, 0x9, 0x74, 0x4, 0x75, 0x9, 0x75, 0x4, 0x76, 0x9, 0x76, 
    0x4, 0x77, 0x9, 0x77, 0x4, 0x78, 0x9, 0x78, 0x4, 0x79, 0x9, 0x79, 0x4, 
    0x7a, 0x9, 0x7a, 0x4, 0x7b, 0x9, 0x7b, 0x4, 0x7c, 0x9, 0x7c, 0x4, 0x7d, 
    0x9, 0x7d, 0x4, 0x7e, 0x9, 0x7e, 0x4, 0x7f, 0x9, 0x7f, 0x4, 0x80, 0x9, 
    0x80, 0x4, 0x81, 0x9, 0x81, 0x4, 0x82, 0x9, 0x82, 0x3, 0x2, 0x7, 0x2, 
    0x106, 0xa, 0x2, 0xc, 0x2, 0xe, 0x2, 0x109, 0xb, 0x2, 0x3, 0x2, 0x3, 
    0x2, 0x7, 0x2, 0x10d, 0xa, 0x2, 0xc, 0x2, 0xe, 0x2, 0x110, 0xb, 0x2, 
    0x7, 0x2, 0x112, 0xa, 0x2, 0xc, 0x2, 0xe, 0x2, 0x115, 0xb, 0x2, 0x3, 
    0x2, 0x3, 0x2, 0x3, 0x3, 0x6, 0x3, 0x11a, 0xa, 0x3, 0xd, 0x3, 0xe, 0x3, 
    0x11b, 0x3, 0x3, 0x6, 0x3, 0x11f, 0xa, 0x3, 0xd, 0x3, 0xe, 0x3, 0x120, 
    0x3, 0x3, 0x5, 0x3, 0x124, 0xa, 0x3, 0x3, 0x4, 0x3, 0x4, 0x3, 0x4, 0x3, 
    0x4, 0x3, 0x4, 0x3, 0x4, 0x3, 0x4, 0x3, 0x4, 0x3, 0x4, 0x3, 0x4, 0x3, 
    0x4, 0x3, 0x4, 0x3, 0x4, 0x5, 0x4, 0x133, 0xa, 0x4, 0x3, 0x5, 0x3, 0x5, 
    0x3, 0x5, 0x5, 0x5, 0x138, 0xa, 0x5, 0x3, 0x6, 0x3, 0x6, 0x3, 0x6, 0x5, 
    0x6, 0x13d, 0xa, 0x6, 0x3, 0x6, 0x6, 0x6, 0x140, 0xa, 0x6, 0xd, 0x6, 
    0xe, 0x6, 0x141, 0x3, 0x6, 0x5, 0x6, 0x145, 0xa, 0x6, 0x3, 0x7, 0x3, 
    0x7, 0x3, 0x7, 0x6, 0x7, 0x14a, 0xa, 0x7, 0xd, 0x7, 0xe, 0x7, 0x14b, 
    0x3, 0x7, 0x5, 0x7, 0x14f, 0xa, 0x7, 0x3, 0x8, 0x3, 0x8, 0x3, 0x8, 0x5, 
    0x8, 0x154, 0xa, 0x8, 0x3, 0x8, 0x5, 0x8, 0x157, 0xa, 0x8, 0x3, 0x8, 
    0x6, 0x8, 0x15a, 0xa, 0x8, 0xd, 0x8, 0xe, 0x8, 0x15b, 0x3, 0x8, 0x5, 
    0x8, 0x15f, 0xa, 0x8, 0x3, 0x9, 0x3, 0x9, 0x3, 0x9, 0x3, 0x9, 0x3, 0x9, 
    0x3, 0x9, 0x3, 0x9, 0x3, 0x9, 0x3, 0x9, 0x3, 0x9, 0x3, 0x9, 0x5, 0x9, 
    0x16c, 0xa, 0x9, 0x5, 0x9, 0x16e, 0xa, 0x9, 0x3, 0xa, 0x3, 0xa, 0x6, 
    0xa, 0x172, 0xa, 0xa, 0xd, 0xa, 0xe, 0xa, 0x173, 0x3, 0xa, 0x5, 0xa, 
    0x177, 0xa, 0xa, 0x3, 0xb, 0x3, 0xb, 0x7, 0xb, 0x17b, 0xa, 0xb, 0xc, 
    0xb, 0xe, 0xb, 0x17e, 0xb, 0xb, 0x3, 0xb, 0x3, 0xb, 0x3, 0xc, 0x3, 0xc, 
    0x3, 0xc, 0x6, 0xc, 0x185, 0xa, 0xc, 0xd, 0xc, 0xe, 0xc, 0x186, 0x3, 
    0xc, 0x5, 0xc, 0x18a, 0xa, 0xc, 0x3, 0xd, 0x3, 0xd, 0x3, 0xe, 0x3, 0xe, 
    0x5, 0xe, 0x190, 0xa, 0xe, 0x3, 0xe, 0x6, 0xe, 0x193, 0xa, 0xe, 0xd, 
    0xe, 0xe, 0xe, 0x194, 0x3, 0xe, 0x5, 0xe, 0x198, 0xa, 0xe, 0x3, 0xf, 
    0x3, 0xf, 0x7, 0xf, 0x19c, 0xa, 0xf, 0xc, 0xf, 0xe, 0xf, 0x19f, 0xb, 
    0xf, 0x3, 0xf, 0x3, 0xf, 0x3, 0x10, 0x3, 0x10, 0x3, 0x10, 0x6, 0x10, 
    0x1a6, 0xa, 0x10, 0xd, 0x10, 0xe, 0x10, 0x1a7, 0x3, 0x10, 0x5, 0x10, 
    0x1ab, 0xa, 0x10, 0x3, 0x11, 0x3, 0x11, 0x3, 0x12, 0x3, 0x12, 0x5, 0x12, 
    0x1b1, 0xa, 0x12, 0x3, 0x12, 0x6, 0x12, 0x1b4, 0xa, 0x12, 0xd, 0x12, 
    0xe, 0x12, 0x1b5, 0x3, 0x12, 0x5, 0x12, 0x1b9, 0xa, 0x12, 0x3, 0x13, 
    0x3, 0x13, 0x3, 0x13, 0x3, 0x13, 0x3, 0x13, 0x6, 0x13, 0x1c0, 0xa, 0x13, 
    0xd, 0x13, 0xe, 0x13, 0x1c1, 0x3, 0x13, 0x5, 0x13, 0x1c5, 0xa, 0x13, 
    0x3, 0x13, 0x3, 0x13, 0x3, 0x13, 0x3, 0x13, 0x6, 0x13, 0x1cb, 0xa, 0x13, 
    0xd, 0x13, 0xe, 0x13, 0x1cc, 0x3, 0x13, 0x5, 0x13, 0x1d0, 0xa, 0x13, 
    0x5, 0x13, 0x1d2, 0xa, 0x13, 0x3, 0x14, 0x3, 0x14, 0x7, 0x14, 0x1d6, 
    0xa, 0x14, 0xc, 0x14, 0xe, 0x14, 0x1d9, 0xb, 0x14, 0x3, 0x14, 0x3, 0x14, 
    0x3, 0x15, 0x3, 0x15, 0x3, 0x15, 0x5, 0x15, 0x1e0, 0xa, 0x15, 0x3, 0x15, 
    0x6, 0x15, 0x1e3, 0xa, 0x15, 0xd, 0x15, 0xe, 0x15, 0x1e4, 0x3, 0x16, 
    0x3, 0x16, 0x3, 0x17, 0x3, 0x17, 0x5, 0x17, 0x1eb, 0xa, 0x17, 0x3, 0x17, 
    0x6, 0x17, 0x1ee, 0xa, 0x17, 0xd, 0x17, 0xe, 0x17, 0x1ef, 0x3, 0x17, 
    0x5, 0x17, 0x1f3, 0xa, 0x17, 0x3, 0x18, 0x3, 0x18, 0x3, 0x18, 0x3, 0x18, 
    0x5, 0x18, 0x1f9, 0xa, 0x18, 0x3, 0x19, 0x3, 0x19, 0x3, 0x19, 0x3, 0x1a, 
    0x7, 0x1a, 0x1ff, 0xa, 0x1a, 0xc, 0x1a, 0xe, 0x1a, 0x202, 0xb, 0x1a, 
    0x3, 0x1a, 0x3, 0x1a, 0x7, 0x1a, 0x206, 0xa, 0x1a, 0xc, 0x1a, 0xe, 0x1a, 
    0x209, 0xb, 0x1a, 0x5, 0x1a, 0x20b, 0xa, 0x1a, 0x3, 0x1a, 0x3, 0x1a, 
    0x3, 0x1a, 0x3, 0x1a, 0x3, 0x1a, 0x6, 0x1a, 0x212, 0xa, 0x1a, 0xd, 0x1a, 
    0xe, 0x1a, 0x213, 0x3, 0x1a, 0x7, 0x1a, 0x217, 0xa, 0x1a, 0xc, 0x1a, 
    0xe, 0x1a, 0x21a, 0xb, 0x1a, 0x3, 0x1a, 0x5, 0x1a, 0x21d, 0xa, 0x1a, 
    0x3, 0x1a, 0x6, 0x1a, 0x220, 0xa, 0x1a, 0xd, 0x1a, 0xe, 0x1a, 0x221, 
    0x3, 0x1a, 0x5, 0x1a, 0x225, 0xa, 0x1a, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 
    0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 
    0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 
    0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 
    0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x3, 0x1b, 0x5, 0x1b, 
    0x243, 0xa, 0x1b, 0x3, 0x1c, 0x5, 0x1c, 0x246, 0xa, 0x1c, 0x3, 0x1c, 
    0x3, 0x1c, 0x5, 0x1c, 0x24a, 0xa, 0x1c, 0x3, 0x1c, 0x6, 0x1c, 0x24d, 
    0xa, 0x1c, 0xd, 0x1c, 0xe, 0x1c, 0x24e, 0x3, 0x1c, 0x5, 0x1c, 0x252, 
    0xa, 0x1c, 0x3, 0x1d, 0x5, 0x1d, 0x255, 0xa, 0x1d, 0x3, 0x1d, 0x5, 0x1d, 
    0x258, 0xa, 0x1d, 0x3, 0x1d, 0x3, 0x1d, 0x5, 0x1d, 0x25c, 0xa, 0x1d, 
    0x3, 0x1d, 0x6, 0x1d, 0x25f, 0xa, 0x1d, 0xd, 0x1d, 0xe, 0x1d, 0x260, 
    0x3, 0x1d, 0x5, 0x1d, 0x264, 0xa, 0x1d, 0x3, 0x1e, 0x5, 0x1e, 0x267, 
    0xa, 0x1e, 0x3, 0x1e, 0x3, 0x1e, 0x5, 0x1e, 0x26b, 0xa, 0x1e, 0x3, 0x1e, 
    0x6, 0x1e, 0x26e, 0xa, 0x1e, 0xd, 0x1e, 0xe, 0x1e, 0x26f, 0x3, 0x1e, 
    0x5, 0x1e, 0x273, 0xa, 0x1e, 0x3, 0x1f, 0x5, 0x1f, 0x276, 0xa, 0x1f, 
    0x3, 0x1f, 0x5, 0x1f, 0x279, 0xa, 0x1f, 0x3, 0x1f, 0x3, 0x1f, 0x5, 0x1f, 
    0x27d, 0xa, 0x1f, 0x3, 0x1f, 0x6, 0x1f, 0x280, 0xa, 0x1f, 0xd, 0x1f, 
    0xe, 0x1f, 0x281, 0x3, 0x1f, 0x5, 0x1f, 0x285, 0xa, 0x1f, 0x3, 0x20, 
    0x5, 0x20, 0x288, 0xa, 0x20, 0x3, 0x20, 0x5, 0x20, 0x28b, 0xa, 0x20, 
    0x3, 0x20, 0x3, 0x20, 0x5, 0x20, 0x28f, 0xa, 0x20, 0x3, 0x20, 0x6, 0x20, 
    0x292, 0xa, 0x20, 0xd, 0x20, 0xe, 0x20, 0x293, 0x3, 0x20, 0x5, 0x20, 
    0x297, 0xa, 0x20, 0x3, 0x21, 0x5, 0x21, 0x29a, 0xa, 0x21, 0x3, 0x21, 
    0x3, 0x21, 0x5, 0x21, 0x29e, 0xa, 0x21, 0x3, 0x21, 0x6, 0x21, 0x2a1, 
    0xa, 0x21, 0xd, 0x21, 0xe, 0x21, 0x2a2, 0x3, 0x21, 0x5, 0x21, 0x2a6, 
    0xa, 0x21, 0x3, 0x22, 0x5, 0x22, 0x2a9, 0xa, 0x22, 0x3, 0x22, 0x3, 0x22, 
    0x5, 0x22, 0x2ad, 0xa, 0x22, 0x3, 0x22, 0x6, 0x22, 0x2b0, 0xa, 0x22, 
    0xd, 0x22, 0xe, 0x22, 0x2b1, 0x3, 0x22, 0x5, 0x22, 0x2b5, 0xa, 0x22, 
    0x3, 0x23, 0x3, 0x23, 0x6, 0x23, 0x2b9, 0xa, 0x23, 0xd, 0x23, 0xe, 0x23, 
    0x2ba, 0x3, 0x23, 0x3, 0x23, 0x3, 0x24, 0x5, 0x24, 0x2c0, 0xa, 0x24, 
    0x3, 0x24, 0x3, 0x24, 0x7, 0x24, 0x2c4, 0xa, 0x24, 0xc, 0x24, 0xe, 0x24, 
    0x2c7, 0xb, 0x24, 0x3, 0x24, 0x7, 0x24, 0x2ca, 0xa, 0x24, 0xc, 0x24, 
    0xe, 0x24, 0x2cd, 0xb, 0x24, 0x3, 0x24, 0x3, 0x24, 0x6, 0x24, 0x2d1, 
    0xa, 0x24, 0xd, 0x24, 0xe, 0x24, 0x2d2, 0x3, 0x24, 0x5, 0x24, 0x2d6, 
    0xa, 0x24, 0x3, 0x25, 0x3, 0x25, 0x3, 0x26, 0x3, 0x26, 0x6, 0x26, 0x2dc, 
    0xa, 0x26, 0xd, 0x26, 0xe, 0x26, 0x2dd, 0x3, 0x26, 0x5, 0x26, 0x2e1, 
    0xa, 0x26, 0x3, 0x27, 0x5, 0x27, 0x2e4, 0xa, 0x27, 0x3, 0x27, 0x3, 0x27, 
    0x5, 0x27, 0x2e8, 0xa, 0x27, 0x3, 0x27, 0x6, 0x27, 0x2eb, 0xa, 0x27, 
    0xd, 0x27, 0xe, 0x27, 0x2ec, 0x3, 0x27, 0x5, 0x27, 0x2f0, 0xa, 0x27, 
    0x3, 0x28, 0x5, 0x28, 0x2f3, 0xa, 0x28, 0x3, 0x28, 0x3, 0x28, 0x5, 0x28, 
    0x2f7, 0xa, 0x28, 0x3, 0x28, 0x6, 0x28, 0x2fa, 0xa, 0x28, 0xd, 0x28, 
    0xe, 0x28, 0x2fb, 0x3, 0x28, 0x5, 0x28, 0x2ff, 0xa, 0x28, 0x3, 0x29, 
    0x5, 0x29, 0x302, 0xa, 0x29, 0x3, 0x29, 0x5, 0x29, 0x305, 0xa, 0x29, 
    0x3, 0x29, 0x3, 0x29, 0x5, 0x29, 0x309, 0xa, 0x29, 0x3, 0x29, 0x6, 0x29, 
    0x30c, 0xa, 0x29, 0xd, 0x29, 0xe, 0x29, 0x30d, 0x3, 0x29, 0x5, 0x29, 
    0x311, 0xa, 0x29, 0x3, 0x2a, 0x5, 0x2a, 0x314, 0xa, 0x2a, 0x3, 0x2a, 
    0x5, 0x2a, 0x317, 0xa, 0x2a, 0x3, 0x2a, 0x3, 0x2a, 0x5, 0x2a, 0x31b, 
    0xa, 0x2a, 0x3, 0x2a, 0x6, 0x2a, 0x31e, 0xa, 0x2a, 0xd, 0x2a, 0xe, 0x2a, 
    0x31f, 0x3, 0x2a, 0x5, 0x2a, 0x323, 0xa, 0x2a, 0x3, 0x2b, 0x5, 0x2b, 
    0x326, 0xa, 0x2b, 0x3, 0x2b, 0x5, 0x2b, 0x329, 0xa, 0x2b, 0x3, 0x2b, 
    0x3, 0x2b, 0x5, 0x2b, 0x32d, 0xa, 0x2b, 0x3, 0x2b, 0x6, 0x2b, 0x330, 
    0xa, 0x2b, 0xd, 0x2b, 0xe, 0x2b, 0x331, 0x3, 0x2b, 0x5, 0x2b, 0x335, 
    0xa, 0x2b, 0x3, 0x2c, 0x5, 0x2c, 0x338, 0xa, 0x2c, 0x3, 0x2c, 0x5, 0x2c, 
    0x33b, 0xa, 0x2c, 0x3, 0x2c, 0x3, 0x2c, 0x5, 0x2c, 0x33f, 0xa, 0x2c, 
    0x3, 0x2c, 0x6, 0x2c, 0x342, 0xa, 0x2c, 0xd, 0x2c, 0xe, 0x2c, 0x343, 
    0x3, 0x2c, 0x5, 0x2c, 0x347, 0xa, 0x2c, 0x3, 0x2d, 0x5, 0x2d, 0x34a, 
    0xa, 0x2d, 0x3, 0x2d, 0x3, 0x2d, 0x5, 0x2d, 0x34e, 0xa, 0x2d, 0x3, 0x2d, 
    0x6, 0x2d, 0x351, 0xa, 0x2d, 0xd, 0x2d, 0xe, 0x2d, 0x352, 0x3, 0x2d, 
    0x5, 0x2d, 0x356, 0xa, 0x2d, 0x3, 0x2e, 0x5, 0x2e, 0x359, 0xa, 0x2e, 
    0x3, 0x2e, 0x5, 0x2e, 0x35c, 0xa, 0x2e, 0x3, 0x2e, 0x3, 0x2e, 0x5, 0x2e, 
    0x360, 0xa, 0x2e, 0x3, 0x2e, 0x6, 0x2e, 0x363, 0xa, 0x2e, 0xd, 0x2e, 
    0xe, 0x2e, 0x364, 0x3, 0x2e, 0x5, 0x2e, 0x368, 0xa, 0x2e, 0x3, 0x2f, 
    0x5, 0x2f, 0x36b, 0xa, 0x2f, 0x3, 0x2f, 0x5, 0x2f, 0x36e, 0xa, 0x2f, 
    0x3, 0x2f, 0x3, 0x2f, 0x5, 0x2f, 0x372, 0xa, 0x2f, 0x3, 0x2f, 0x6, 0x2f, 
    0x375, 0xa, 0x2f, 0xd, 0x2f, 0xe, 0x2f, 0x376, 0x3, 0x2f, 0x5, 0x2f, 
    0x37a, 0xa, 0x2f, 0x3, 0x30, 0x5, 0x30, 0x37d, 0xa, 0x30, 0x3, 0x30, 
    0x5, 0x30, 0x380, 0xa, 0x30, 0x3, 0x30, 0x3, 0x30, 0x5, 0x30, 0x384, 
    0xa, 0x30, 0x3, 0x30, 0x6, 0x30, 0x387, 0xa, 0x30, 0xd, 0x30, 0xe, 0x30, 
    0x388, 0x3, 0x30, 0x5, 0x30, 0x38c, 0xa, 0x30, 0x3, 0x31, 0x5, 0x31, 
    0x38f, 0xa, 0x31, 0x3, 0x31, 0x3, 0x31, 0x5, 0x31, 0x393, 0xa, 0x31, 
    0x3, 0x31, 0x6, 0x31, 0x396, 0xa, 0x31, 0xd, 0x31, 0xe, 0x31, 0x397, 
    0x3, 0x31, 0x5, 0x31, 0x39b, 0xa, 0x31, 0x3, 0x32, 0x5, 0x32, 0x39e, 
    0xa, 0x32, 0x3, 0x32, 0x5, 0x32, 0x3a1, 0xa, 0x32, 0x3, 0x32, 0x3, 0x32, 
    0x5, 0x32, 0x3a5, 0xa, 0x32, 0x3, 0x32, 0x6, 0x32, 0x3a8, 0xa, 0x32, 
    0xd, 0x32, 0xe, 0x32, 0x3a9, 0x3, 0x32, 0x5, 0x32, 0x3ad, 0xa, 0x32, 
    0x3, 0x33, 0x5, 0x33, 0x3b0, 0xa, 0x33, 0x3, 0x33, 0x3, 0x33, 0x5, 0x33, 
    0x3b4, 0xa, 0x33, 0x3, 0x33, 0x6, 0x33, 0x3b7, 0xa, 0x33, 0xd, 0x33, 
    0xe, 0x33, 0x3b8, 0x3, 0x33, 0x5, 0x33, 0x3bc, 0xa, 0x33, 0x3, 0x34, 
    0x5, 0x34, 0x3bf, 0xa, 0x34, 0x3, 0x34, 0x5, 0x34, 0x3c2, 0xa, 0x34, 
    0x3, 0x34, 0x3, 0x34, 0x5, 0x34, 0x3c6, 0xa, 0x34, 0x3, 0x34, 0x6, 0x34, 
    0x3c9, 0xa, 0x34, 0xd, 0x34, 0xe, 0x34, 0x3ca, 0x3, 0x34, 0x5, 0x34, 
    0x3ce, 0xa, 0x34, 0x3, 0x35, 0x5, 0x35, 0x3d1, 0xa, 0x35, 0x3, 0x35, 
    0x5, 0x35, 0x3d4, 0xa, 0x35, 0x3, 0x35, 0x3, 0x35, 0x5, 0x35, 0x3d8, 
    0xa, 0x35, 0x3, 0x35, 0x6, 0x35, 0x3db, 0xa, 0x35, 0xd, 0x35, 0xe, 0x35, 
    0x3dc, 0x3, 0x35, 0x5, 0x35, 0x3e0, 0xa, 0x35, 0x3, 0x36, 0x3, 0x36, 
    0x5, 0x36, 0x3e4, 0xa, 0x36, 0x3, 0x36, 0x3, 0x36, 0x5, 0x36, 0x3e8, 
    0xa, 0x36, 0x3, 0x36, 0x3, 0x36, 0x5, 0x36, 0x3ec, 0xa, 0x36, 0x3, 0x36, 
    0x6, 0x36, 0x3ef, 0xa, 0x36, 0xd, 0x36, 0xe, 0x36, 0x3f0, 0x3, 0x36, 
    0x5, 0x36, 0x3f4, 0xa, 0x36, 0x3, 0x37, 0x3, 0x37, 0x6, 0x37, 0x3f8, 
    0xa, 0x37, 0xd, 0x37, 0xe, 0x37, 0x3f9, 0x3, 0x37, 0x3, 0x37, 0x3, 0x38, 
    0x3, 0x38, 0x6, 0x38, 0x400, 0xa, 0x38, 0xd, 0x38, 0xe, 0x38, 0x401, 
    0x3, 0x38, 0x3, 0x38, 0x3, 0x39, 0x3, 0x39, 0x6, 0x39, 0x408, 0xa, 0x39, 
    0xd, 0x39, 0xe, 0x39, 0x409, 0x3, 0x39, 0x3, 0x39, 0x3, 0x3a, 0x3, 0x3a, 
    0x6, 0x3a, 0x410, 0xa, 0x3a, 0xd, 0x3a, 0xe, 0x3a, 0x411, 0x3, 0x3a, 
    0x3, 0x3a, 0x3, 0x3a, 0x3, 0x3b, 0x3, 0x3b, 0x3, 0x3b, 0x7, 0x3b, 0x41a, 
    0xa, 0x3b, 0xc, 0x3b, 0xe, 0x3b, 0x41d, 0xb, 0x3b, 0x3, 0x3b, 0x7, 0x3b, 
    0x420, 0xa, 0x3b, 0xc, 0x3b, 0xe, 0x3b, 0x423, 0xb, 0x3b, 0x3, 0x3b, 
    0x3, 0x3b, 0x6, 0x3b, 0x427, 0xa, 0x3b, 0xd, 0x3b, 0xe, 0x3b, 0x428, 
    0x3, 0x3b, 0x5, 0x3b, 0x42c, 0xa, 0x3b, 0x3, 0x3c, 0x3, 0x3c, 0x3, 0x3d, 
    0x3, 0x3d, 0x3, 0x3d, 0x6, 0x3d, 0x433, 0xa, 0x3d, 0xd, 0x3d, 0xe, 0x3d, 
    0x434, 0x3, 0x3d, 0x5, 0x3d, 0x438, 0xa, 0x3d, 0x3, 0x3e, 0x3, 0x3e, 
    0x6, 0x3e, 0x43c, 0xa, 0x3e, 0xd, 0x3e, 0xe, 0x3e, 0x43d, 0x3, 0x3e, 
    0x5, 0x3e, 0x441, 0xa, 0x3e, 0x3, 0x3f, 0x3, 0x3f, 0x5, 0x3f, 0x445, 
    0xa, 0x3f, 0x3, 0x3f, 0x3, 0x3f, 0x5, 0x3f, 0x449, 0xa, 0x3f, 0x3, 0x3f, 
    0x6, 0x3f, 0x44c, 0xa, 0x3f, 0xd, 0x3f, 0xe, 0x3f, 0x44d, 0x3, 0x3f, 
    0x5, 0x3f, 0x451, 0xa, 0x3f, 0x3, 0x40, 0x3, 0x40, 0x3, 0x40, 0x5, 0x40, 
    0x456, 0xa, 0x40, 0x3, 0x40, 0x6, 0x40, 0x459, 0xa, 0x40, 0xd, 0x40, 
    0xe, 0x40, 0x45a, 0x3, 0x40, 0x5, 0x40, 0x45e, 0xa, 0x40, 0x3, 0x41, 
    0x3, 0x41, 0x3, 0x41, 0x6, 0x41, 0x463, 0xa, 0x41, 0xd, 0x41, 0xe, 0x41, 
    0x464, 0x3, 0x41, 0x5, 0x41, 0x468, 0xa, 0x41, 0x3, 0x42, 0x3, 0x42, 
    0x3, 0x42, 0x3, 0x42, 0x7, 0x42, 0x46e, 0xa, 0x42, 0xc, 0x42, 0xe, 0x42, 
    0x471, 0xb, 0x42, 0x3, 0x42, 0x6, 0x42, 0x474, 0xa, 0x42, 0xd, 0x42, 
    0xe, 0x42, 0x475, 0x3, 0x42, 0x5, 0x42, 0x479, 0xa, 0x42, 0x3, 0x43, 
    0x3, 0x43, 0x3, 0x44, 0x3, 0x44, 0x5, 0x44, 0x47f, 0xa, 0x44, 0x3, 0x45, 
    0x3, 0x45, 0x3, 0x45, 0x3, 0x45, 0x3, 0x45, 0x3, 0x45, 0x3, 0x45, 0x3, 
    0x45, 0x3, 0x45, 0x3, 0x45, 0x3, 0x45, 0x5, 0x45, 0x48c, 0xa, 0x45, 
    0x3, 0x46, 0x3, 0x46, 0x3, 0x46, 0x3, 0x46, 0x6, 0x46, 0x492, 0xa, 0x46, 
    0xd, 0x46, 0xe, 0x46, 0x493, 0x3, 0x46, 0x5, 0x46, 0x497, 0xa, 0x46, 
    0x3, 0x46, 0x3, 0x46, 0x3, 0x46, 0x6, 0x46, 0x49c, 0xa, 0x46, 0xd, 0x46, 
    0xe, 0x46, 0x49d, 0x3, 0x46, 0x5, 0x46, 0x4a1, 0xa, 0x46, 0x5, 0x46, 
    0x4a3, 0xa, 0x46, 0x3, 0x47, 0x3, 0x47, 0x3, 0x47, 0x6, 0x47, 0x4a8, 
    0xa, 0x47, 0xd, 0x47, 0xe, 0x47, 0x4a9, 0x3, 0x47, 0x3, 0x47, 0x3, 0x48, 
    0x3, 0x48, 0x3, 0x48, 0x7, 0x48, 0x4b1, 0xa, 0x48, 0xc, 0x48, 0xe, 0x48, 
    0x4b4, 0xb, 0x48, 0x3, 0x48, 0x3, 0x48, 0x6, 0x48, 0x4b8, 0xa, 0x48, 
    0xd, 0x48, 0xe, 0x48, 0x4b9, 0x3, 0x48, 0x5, 0x48, 0x4bd, 0xa, 0x48, 
    0x3, 0x49, 0x3, 0x49, 0x3, 0x4a, 0x3, 0x4a, 0x6, 0x4a, 0x4c3, 0xa, 0x4a, 
    0xd, 0x4a, 0xe, 0x4a, 0x4c4, 0x3, 0x4a, 0x5, 0x4a, 0x4c8, 0xa, 0x4a, 
    0x3, 0x4b, 0x3, 0x4b, 0x3, 0x4b, 0x3, 0x4b, 0x3, 0x4b, 0x6, 0x4b, 0x4cf, 
    0xa, 0x4b, 0xd, 0x4b, 0xe, 0x4b, 0x4d0, 0x3, 0x4b, 0x5, 0x4b, 0x4d4, 
    0xa, 0x4b, 0x3, 0x4b, 0x3, 0x4b, 0x3, 0x4b, 0x3, 0x4b, 0x6, 0x4b, 0x4da, 
    0xa, 0x4b, 0xd, 0x4b, 0xe, 0x4b, 0x4db, 0x3, 0x4b, 0x5, 0x4b, 0x4df, 
    0xa, 0x4b, 0x5, 0x4b, 0x4e1, 0xa, 0x4b, 0x3, 0x4c, 0x3, 0x4c, 0x3, 0x4c, 
    0x3, 0x4c, 0x6, 0x4c, 0x4e7, 0xa, 0x4c, 0xd, 0x4c, 0xe, 0x4c, 0x4e8, 
    0x3, 0x4c, 0x5, 0x4c, 0x4ec, 0xa, 0x4c, 0x3, 0x4d, 0x3, 0x4d, 0x3, 0x4d, 
    0x3, 0x4d, 0x6, 0x4d, 0x4f2, 0xa, 0x4d, 0xd, 0x4d, 0xe, 0x4d, 0x4f3, 
    0x3, 0x4d, 0x5, 0x4d, 0x4f7, 0xa, 0x4d, 0x3, 0x4d, 0x3, 0x4d, 0x3, 0x4d, 
    0x6, 0x4d, 0x4fc, 0xa, 0x4d, 0xd, 0x4d, 0xe, 0x4d, 0x4fd, 0x3, 0x4d, 
    0x5, 0x4d, 0x501, 0xa, 0x4d, 0x5, 0x4d, 0x503, 0xa, 0x4d, 0x3, 0x4e, 
    0x3, 0x4e, 0x3, 0x4e, 0x3, 0x4e, 0x6, 0x4e, 0x509, 0xa, 0x4e, 0xd, 0x4e, 
    0xe, 0x4e, 0x50a, 0x3, 0x4e, 0x5, 0x4e, 0x50e, 0xa, 0x4e, 0x3, 0x4e, 
    0x3, 0x4e, 0x3, 0x4e, 0x6, 0x4e, 0x513, 0xa, 0x4e, 0xd, 0x4e, 0xe, 0x4e, 
    0x514, 0x3, 0x4e, 0x5, 0x4e, 0x518, 0xa, 0x4e, 0x5, 0x4e, 0x51a, 0xa, 
    0x4e, 0x3, 0x4f, 0x3, 0x4f, 0x3, 0x4f, 0x3, 0x4f, 0x6, 0x4f, 0x520, 
    0xa, 0x4f, 0xd, 0x4f, 0xe, 0x4f, 0x521, 0x3, 0x4f, 0x5, 0x4f, 0x525, 
    0xa, 0x4f, 0x3, 0x4f, 0x3, 0x4f, 0x3, 0x4f, 0x6, 0x4f, 0x52a, 0xa, 0x4f, 
    0xd, 0x4f, 0xe, 0x4f, 0x52b, 0x3, 0x4f, 0x5, 0x4f, 0x52f, 0xa, 0x4f, 
    0x5, 0x4f, 0x531, 0xa, 0x4f, 0x3, 0x50, 0x3, 0x50, 0x3, 0x50, 0x3, 0x50, 
    0x6, 0x50, 0x537, 0xa, 0x50, 0xd, 0x50, 0xe, 0x50, 0x538, 0x3, 0x50, 
    0x5, 0x50, 0x53c, 0xa, 0x50, 0x3, 0x50, 0x3, 0x50, 0x3, 0x50, 0x6, 0x50, 
    0x541, 0xa, 0x50, 0xd, 0x50, 0xe, 0x50, 0x542, 0x3, 0x50, 0x5, 0x50, 
    0x546, 0xa, 0x50, 0x5, 0x50, 0x548, 0xa, 0x50, 0x3, 0x51, 0x3, 0x51, 
    0x3, 0x51, 0x3, 0x51, 0x6, 0x51, 0x54e, 0xa, 0x51, 0xd, 0x51, 0xe, 0x51, 
    0x54f, 0x3, 0x51, 0x5, 0x51, 0x553, 0xa, 0x51, 0x3, 0x51, 0x3, 0x51, 
    0x3, 0x51, 0x6, 0x51, 0x558, 0xa, 0x51, 0xd, 0x51, 0xe, 0x51, 0x559, 
    0x3, 0x51, 0x5, 0x51, 0x55d, 0xa, 0x51, 0x5, 0x51, 0x55f, 0xa, 0x51, 
    0x3, 0x52, 0x3, 0x52, 0x5, 0x52, 0x563, 0xa, 0x52, 0x3, 0x52, 0x3, 0x52, 
    0x3, 0x52, 0x6, 0x52, 0x568, 0xa, 0x52, 0xd, 0x52, 0xe, 0x52, 0x569, 
    0x3, 0x52, 0x5, 0x52, 0x56d, 0xa, 0x52, 0x3, 0x53, 0x3, 0x53, 0x3, 0x53, 
    0x6, 0x53, 0x572, 0xa, 0x53, 0xd, 0x53, 0xe, 0x53, 0x573, 0x3, 0x53, 
    0x5, 0x53, 0x577, 0xa, 0x53, 0x3, 0x53, 0x3, 0x53, 0x6, 0x53, 0x57b, 
    0xa, 0x53, 0xd, 0x53, 0xe, 0x53, 0x57c, 0x3, 0x53, 0x5, 0x53, 0x580, 
    0xa, 0x53, 0x5, 0x53, 0x582, 0xa, 0x53, 0x3, 0x54, 0x3, 0x54, 0x6, 0x54, 
    0x586, 0xa, 0x54, 0xd, 0x54, 0xe, 0x54, 0x587, 0x3, 0x54, 0x3, 0x54, 
    0x3, 0x55, 0x3, 0x55, 0x7, 0x55, 0x58e, 0xa, 0x55, 0xc, 0x55, 0xe, 0x55, 
    0x591, 0xb, 0x55, 0x3, 0x55, 0x3, 0x55, 0x7, 0x55, 0x595, 0xa, 0x55, 
    0xc, 0x55, 0xe, 0x55, 0x598, 0xb, 0x55, 0x3, 0x56, 0x3, 0x56, 0x3, 0x56, 
    0x3, 0x56, 0x3, 0x56, 0x5, 0x56, 0x59f, 0xa, 0x56, 0x3, 0x57, 0x3, 0x57, 
    0x6, 0x57, 0x5a3, 0xa, 0x57, 0xd, 0x57, 0xe, 0x57, 0x5a4, 0x3, 0x57, 
    0x5, 0x57, 0x5a8, 0xa, 0x57, 0x3, 0x58, 0x3, 0x58, 0x7, 0x58, 0x5ac, 
    0xa, 0x58, 0xc, 0x58, 0xe, 0x58, 0x5af, 0xb, 0x58, 0x3, 0x58, 0x3, 0x58, 
    0x7, 0x58, 0x5b3, 0xa, 0x58, 0xc, 0x58, 0xe, 0x58, 0x5b6, 0xb, 0x58, 
    0x3, 0x58, 0x6, 0x58, 0x5b9, 0xa, 0x58, 0xd, 0x58, 0xe, 0x58, 0x5ba, 
    0x3, 0x58, 0x3, 0x58, 0x6, 0x58, 0x5bf, 0xa, 0x58, 0xd, 0x58, 0xe, 0x58, 
    0x5c0, 0x3, 0x58, 0x5, 0x58, 0x5c4, 0xa, 0x58, 0x3, 0x59, 0x3, 0x59, 
    0x7, 0x59, 0x5c8, 0xa, 0x59, 0xc, 0x59, 0xe, 0x59, 0x5cb, 0xb, 0x59, 
    0x3, 0x59, 0x3, 0x59, 0x7, 0x59, 0x5cf, 0xa, 0x59, 0xc, 0x59, 0xe, 0x59, 
    0x5d2, 0xb, 0x59, 0x3, 0x59, 0x6, 0x59, 0x5d5, 0xa, 0x59, 0xd, 0x59, 
    0xe, 0x59, 0x5d6, 0x3, 0x59, 0x3, 0x59, 0x6, 0x59, 0x5db, 0xa, 0x59, 
    0xd, 0x59, 0xe, 0x59, 0x5dc, 0x3, 0x59, 0x5, 0x59, 0x5e0, 0xa, 0x59, 
    0x3, 0x5a, 0x3, 0x5a, 0x3, 0x5a, 0x3, 0x5a, 0x3, 0x5a, 0x6, 0x5a, 0x5e7, 
    0xa, 0x5a, 0xd, 0x5a, 0xe, 0x5a, 0x5e8, 0x3, 0x5a, 0x3, 0x5a, 0x6, 0x5a, 
    0x5ed, 0xa, 0x5a, 0xd, 0x5a, 0xe, 0x5a, 0x5ee, 0x3, 0x5a, 0x5, 0x5a, 
    0x5f2, 0xa, 0x5a, 0x3, 0x5a, 0x3, 0x5a, 0x3, 0x5a, 0x3, 0x5a, 0x3, 0x5a, 
    0x6, 0x5a, 0x5f9, 0xa, 0x5a, 0xd, 0x5a, 0xe, 0x5a, 0x5fa, 0x3, 0x5a, 
    0x3, 0x5a, 0x6, 0x5a, 0x5ff, 0xa, 0x5a, 0xd, 0x5a, 0xe, 0x5a, 0x600, 
    0x3, 0x5a, 0x3, 0x5a, 0x6, 0x5a, 0x605, 0xa, 0x5a, 0xd, 0x5a, 0xe, 0x5a, 
    0x606, 0x3, 0x5a, 0x5, 0x5a, 0x60a, 0xa, 0x5a, 0x5, 0x5a, 0x60c, 0xa, 
    0x5a, 0x3, 0x5b, 0x3, 0x5b, 0x3, 0x5b, 0x6, 0x5b, 0x611, 0xa, 0x5b, 
    0xd, 0x5b, 0xe, 0x5b, 0x612, 0x3, 0x5b, 0x5, 0x5b, 0x616, 0xa, 0x5b, 
    0x3, 0x5c, 0x3, 0x5c, 0x3, 0x5c, 0x3, 0x5c, 0x6, 0x5c, 0x61c, 0xa, 0x5c, 
    0xd, 0x5c, 0xe, 0x5c, 0x61d, 0x3, 0x5c, 0x5, 0x5c, 0x621, 0xa, 0x5c, 
    0x3, 0x5c, 0x3, 0x5c, 0x3, 0x5c, 0x6, 0x5c, 0x626, 0xa, 0x5c, 0xd, 0x5c, 
    0xe, 0x5c, 0x627, 0x3, 0x5c, 0x5, 0x5c, 0x62b, 0xa, 0x5c, 0x5, 0x5c, 
    0x62d, 0xa, 0x5c, 0x3, 0x5d, 0x3, 0x5d, 0x6, 0x5d, 0x631, 0xa, 0x5d, 
    0xd, 0x5d, 0xe, 0x5d, 0x632, 0x3, 0x5d, 0x3, 0x5d, 0x3, 0x5e, 0x3, 0x5e, 
    0x3, 0x5e, 0x5, 0x5e, 0x63a, 0xa, 0x5e, 0x3, 0x5e, 0x7, 0x5e, 0x63d, 
    0xa, 0x5e, 0xc, 0x5e, 0xe, 0x5e, 0x640, 0xb, 0x5e, 0x3, 0x5e, 0x3, 0x5e, 
    0x7, 0x5e, 0x644, 0xa, 0x5e, 0xc, 0x5e, 0xe, 0x5e, 0x647, 0xb, 0x5e, 
    0x3, 0x5f, 0x3, 0x5f, 0x5, 0x5f, 0x64b, 0xa, 0x5f, 0x3, 0x60, 0x3, 0x60, 
    0x6, 0x60, 0x64f, 0xa, 0x60, 0xd, 0x60, 0xe, 0x60, 0x650, 0x3, 0x60, 
    0x5, 0x60, 0x654, 0xa, 0x60, 0x3, 0x61, 0x3, 0x61, 0x3, 0x61, 0x6, 0x61, 
    0x659, 0xa, 0x61, 0xd, 0x61, 0xe, 0x61, 0x65a, 0x3, 0x61, 0x5, 0x61, 
    0x65e, 0xa, 0x61, 0x3, 0x62, 0x3, 0x62, 0x3, 0x62, 0x6, 0x62, 0x663, 
    0xa, 0x62, 0xd, 0x62, 0xe, 0x62, 0x664, 0x3, 0x62, 0x3, 0x62, 0x6, 0x62, 
    0x669, 0xa, 0x62, 0xd, 0x62, 0xe, 0x62, 0x66a, 0x3, 0x62, 0x5, 0x62, 
    0x66e, 0xa, 0x62, 0x3, 0x62, 0x3, 0x62, 0x6, 0x62, 0x672, 0xa, 0x62, 
    0xd, 0x62, 0xe, 0x62, 0x673, 0x3, 0x62, 0x6, 0x62, 0x677, 0xa, 0x62, 
    0xd, 0x62, 0xe, 0x62, 0x678, 0x3, 0x62, 0x5, 0x62, 0x67c, 0xa, 0x62, 
    0x5, 0x62, 0x67e, 0xa, 0x62, 0x3, 0x63, 0x3, 0x63, 0x3, 0x63, 0x7, 0x63, 
    0x683, 0xa, 0x63, 0xc, 0x63, 0xe, 0x63, 0x686, 0xb, 0x63, 0x3, 0x63, 
    0x6, 0x63, 0x689, 0xa, 0x63, 0xd, 0x63, 0xe, 0x63, 0x68a, 0x3, 0x63, 
    0x5, 0x63, 0x68e, 0xa, 0x63, 0x3, 0x64, 0x3, 0x64, 0x3, 0x65, 0x3, 0x65, 
    0x7, 0x65, 0x694, 0xa, 0x65, 0xc, 0x65, 0xe, 0x65, 0x697, 0xb, 0x65, 
    0x3, 0x65, 0x3, 0x65, 0x5, 0x65, 0x69b, 0xa, 0x65, 0x3, 0x65, 0x6, 0x65, 
    0x69e, 0xa, 0x65, 0xd, 0x65, 0xe, 0x65, 0x69f, 0x5, 0x65, 0x6a2, 0xa, 
    0x65, 0x3, 0x66, 0x3, 0x66, 0x5, 0x66, 0x6a6, 0xa, 0x66, 0x3, 0x67, 
    0x3, 0x67, 0x5, 0x67, 0x6aa, 0xa, 0x67, 0x3, 0x68, 0x3, 0x68, 0x5, 0x68, 
    0x6ae, 0xa, 0x68, 0x3, 0x69, 0x3, 0x69, 0x5, 0x69, 0x6b2, 0xa, 0x69, 
    0x3, 0x69, 0x3, 0x69, 0x3, 0x69, 0x5, 0x69, 0x6b7, 0xa, 0x69, 0x7, 0x69, 
    0x6b9, 0xa, 0x69, 0xc, 0x69, 0xe, 0x69, 0x6bc, 0xb, 0x69, 0x3, 0x69, 
    0x3, 0x69, 0x3, 0x69, 0x5, 0x69, 0x6c1, 0xa, 0x69, 0x3, 0x69, 0x3, 0x69, 
    0x3, 0x69, 0x5, 0x69, 0x6c6, 0xa, 0x69, 0x7, 0x69, 0x6c8, 0xa, 0x69, 
    0xc, 0x69, 0xe, 0x69, 0x6cb, 0xb, 0x69, 0x3, 0x69, 0x5, 0x69, 0x6ce, 
    0xa, 0x69, 0x3, 0x6a, 0x6, 0x6a, 0x6d1, 0xa, 0x6a, 0xd, 0x6a, 0xe, 0x6a, 
    0x6d2, 0x3, 0x6a, 0x3, 0x6a, 0x6, 0x6a, 0x6d7, 0xa, 0x6a, 0xd, 0x6a, 
    0xe, 0x6a, 0x6d8, 0x3, 0x6a, 0x3, 0x6a, 0x5, 0x6a, 0x6dd, 0xa, 0x6a, 
    0x3, 0x6b, 0x3, 0x6b, 0x3, 0x6b, 0x5, 0x6b, 0x6e2, 0xa, 0x6b, 0x3, 0x6c, 
    0x3, 0x6c, 0x3, 0x6c, 0x3, 0x6c, 0x3, 0x6d, 0x3, 0x6d, 0x3, 0x6d, 0x3, 
    0x6d, 0x3, 0x6e, 0x3, 0x6e, 0x3, 0x6e, 0x3, 0x6e, 0x3, 0x6f, 0x3, 0x6f, 
    0x3, 0x6f, 0x5, 0x6f, 0x6f3, 0xa, 0x6f, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 
    0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 
    0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 
    0x3, 0x70, 0x5, 0x70, 0x706, 0xa, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 
    0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 
    0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 
    0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 
    0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 
    0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 
    0x70, 0x3, 0x70, 0x3, 0x70, 0x3, 0x70, 0x7, 0x70, 0x72f, 0xa, 0x70, 
    0xc, 0x70, 0xe, 0x70, 0x732, 0xb, 0x70, 0x3, 0x71, 0x3, 0x71, 0x3, 0x71, 
    0x3, 0x71, 0x5, 0x71, 0x738, 0xa, 0x71, 0x7, 0x71, 0x73a, 0xa, 0x71, 
    0xc, 0x71, 0xe, 0x71, 0x73d, 0xb, 0x71, 0x3, 0x71, 0x3, 0x71, 0x3, 0x72, 
    0x3, 0x72, 0x3, 0x72, 0x3, 0x72, 0x3, 0x72, 0x3, 0x72, 0x3, 0x72, 0x5, 
    0x72, 0x748, 0xa, 0x72, 0x3, 0x73, 0x6, 0x73, 0x74b, 0xa, 0x73, 0xd, 
    0x73, 0xe, 0x73, 0x74c, 0x3, 0x74, 0x3, 0x74, 0x3, 0x74, 0x3, 0x74, 
    0x3, 0x74, 0x3, 0x74, 0x3, 0x74, 0x3, 0x74, 0x3, 0x74, 0x3, 0x74, 0x3, 
    0x74, 0x3, 0x74, 0x3, 0x74, 0x5, 0x74, 0x75c, 0xa, 0x74, 0x3, 0x75, 
    0x3, 0x75, 0x3, 0x75, 0x5, 0x75, 0x761, 0xa, 0x75, 0x7, 0x75, 0x763, 
    0xa, 0x75, 0xc, 0x75, 0xe, 0x75, 0x766, 0xb, 0x75, 0x3, 0x75, 0x3, 0x75, 
    0x3, 0x76, 0x5, 0x76, 0x76b, 0xa, 0x76, 0x3, 0x76, 0x3, 0x76, 0x3, 0x76, 
    0x3, 0x76, 0x3, 0x76, 0x3, 0x76, 0x5, 0x76, 0x773, 0xa, 0x76, 0x3, 0x76, 
    0x3, 0x76, 0x3, 0x76, 0x3, 0x76, 0x3, 0x76, 0x5, 0x76, 0x77a, 0xa, 0x76, 
    0x3, 0x77, 0x3, 0x77, 0x3, 0x77, 0x3, 0x77, 0x3, 0x77, 0x3, 0x77, 0x3, 
    0x77, 0x3, 0x77, 0x3, 0x77, 0x3, 0x77, 0x3, 0x77, 0x3, 0x77, 0x5, 0x77, 
    0x788, 0xa, 0x77, 0x3, 0x78, 0x3, 0x78, 0x3, 0x78, 0x3, 0x78, 0x3, 0x78, 
    0x3, 0x78, 0x5, 0x78, 0x790, 0xa, 0x78, 0x3, 0x78, 0x3, 0x78, 0x7, 0x78, 
    0x794, 0xa, 0x78, 0xc, 0x78, 0xe, 0x78, 0x797, 0xb, 0x78, 0x3, 0x79, 
    0x3, 0x79, 0x3, 0x79, 0x3, 0x7a, 0x5, 0x7a, 0x79d, 0xa, 0x7a, 0x3, 0x7a, 
    0x3, 0x7a, 0x3, 0x7a, 0x3, 0x7a, 0x5, 0x7a, 0x7a3, 0xa, 0x7a, 0x3, 0x7a, 
    0x3, 0x7a, 0x3, 0x7b, 0x3, 0x7b, 0x3, 0x7b, 0x3, 0x7b, 0x3, 0x7c, 0x3, 
    0x7c, 0x3, 0x7c, 0x3, 0x7c, 0x3, 0x7c, 0x3, 0x7c, 0x3, 0x7c, 0x3, 0x7c, 
    0x5, 0x7c, 0x7b3, 0xa, 0x7c, 0x3, 0x7d, 0x3, 0x7d, 0x3, 0x7e, 0x3, 0x7e, 
    0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x3, 
    0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 
    0x3, 0x7f, 0x3, 0x7f, 0x3, 0x7f, 0x5, 0x7f, 0x7c9, 0xa, 0x7f, 0x3, 0x80, 
    0x3, 0x80, 0x3, 0x81, 0x3, 0x81, 0x3, 0x82, 0x3, 0x82, 0x3, 0x82, 0x2, 
    0x3, 0xde, 0x83, 0x2, 0x4, 0x6, 0x8, 0xa, 0xc, 0xe, 0x10, 0x12, 0x14, 
    0x16, 0x18, 0x1a, 0x1c, 0x1e, 0x20, 0x22, 0x24, 0x26, 0x28, 0x2a, 0x2c, 
    0x2e, 0x30, 0x32, 0x34, 0x36, 0x38, 0x3a, 0x3c, 0x3e, 0x40, 0x42, 0x44, 
    0x46, 0x48, 0x4a, 0x4c, 0x4e, 0x50, 0x52, 0x54, 0x56, 0x58, 0x5a, 0x5c, 
    0x5e, 0x60, 0x62, 0x64, 0x66, 0x68, 0x6a, 0x6c, 0x6e, 0x70, 0x72, 0x74, 
    0x76, 0x78, 0x7a, 0x7c, 0x7e, 0x80, 0x82, 0x84, 0x86, 0x88, 0x8a, 0x8c, 
    0x8e, 0x90, 0x92, 0x94, 0x96, 0x98, 0x9a, 0x9c, 0x9e, 0xa0, 0xa2, 0xa4, 
    0xa6, 0xa8, 0xaa, 0xac, 0xae, 0xb0, 0xb2, 0xb4, 0xb6, 0xb8, 0xba, 0xbc, 
    0xbe, 0xc0, 0xc2, 0xc4, 0xc6, 0xc8, 0xca, 0xcc, 0xce, 0xd0, 0xd2, 0xd4, 
    0xd6, 0xd8, 0xda, 0xdc, 0xde, 0xe0, 0xe2, 0xe4, 0xe6, 0xe8, 0xea, 0xec, 
    0xee, 0xf0, 0xf2, 0xf4, 0xf6, 0xf8, 0xfa, 0xfc, 0xfe, 0x100, 0x102, 
    0x2, 0x2b, 0x3, 0x2, 0xe, 0xf, 0x4, 0x2, 0x36, 0x36, 0xda, 0xda, 0x4, 
    0x2, 0x37, 0x37, 0xda, 0xda, 0x4, 0x2, 0x38, 0x38, 0xda, 0xda, 0x4, 
    0x2, 0x39, 0x39, 0xda, 0xda, 0x4, 0x2, 0x3a, 0x3a, 0xda, 0xda, 0x4, 
    0x2, 0x3b, 0x3b, 0xda, 0xda, 0x4, 0x2, 0x3c, 0x3c, 0xda, 0xda, 0x4, 
    0x2, 0x3d, 0x3d, 0xda, 0xda, 0x4, 0x2, 0x3e, 0x3e, 0xda, 0xda, 0x4, 
    0x2, 0x3f, 0x3f, 0xda, 0xda, 0x4, 0x2, 0x40, 0x40, 0xda, 0xda, 0x4, 
    0x2, 0x41, 0x41, 0xda, 0xda, 0x4, 0x2, 0x42, 0x42, 0xda, 0xda, 0x4, 
    0x2, 0x43, 0x43, 0xda, 0xda, 0x4, 0x2, 0x44, 0x44, 0xda, 0xda, 0x4, 
    0x2, 0x45, 0x45, 0xda, 0xda, 0x4, 0x2, 0x46, 0x46, 0xda, 0xda, 0x4, 
    0x2, 0x47, 0x47, 0xda, 0xda, 0x4, 0x2, 0x48, 0x48, 0xda, 0xda, 0x4, 
    0x2, 0x49, 0x49, 0xda, 0xda, 0x4, 0x2, 0x4a, 0x4a, 0xda, 0xda, 0x4, 
    0x2, 0x4b, 0x4b, 0xda, 0xda, 0x4, 0x2, 0x4c, 0x4c, 0xda, 0xda, 0x4, 
    0x2, 0x4e, 0x4e, 0xda, 0xda, 0x4, 0x2, 0x4f, 0x4f, 0xda, 0xda, 0x4, 
    0x2, 0x50, 0x50, 0xda, 0xda, 0x3, 0x2, 0x21, 0x26, 0x3, 0x2, 0xd9, 0xda, 
    0x4, 0x2, 0xac, 0xac, 0xbf, 0xc0, 0x5, 0x2, 0xc1, 0xc1, 0xd1, 0xd1, 
    0xd5, 0xd5, 0x3, 0x2, 0xbf, 0xc0, 0x3, 0x2, 0xb8, 0xb9, 0x3, 0x2, 0xad, 
    0xb0, 0x3, 0x2, 0xb1, 0xb2, 0x4, 0x2, 0xb7, 0xb7, 0xd6, 0xd6, 0x4, 0x2, 
    0xb3, 0xb3, 0xbb, 0xbb, 0x4, 0x2, 0xb4, 0xb4, 0xbc, 0xbc, 0x3, 0x2, 
    0x15, 0x35, 0x3, 0x2, 0x36, 0x50, 0x3, 0x2, 0x51, 0xaa, 0x2, 0x8fa, 
    0x2, 0x107, 0x3, 0x2, 0x2, 0x2, 0x4, 0x119, 0x3, 0x2, 0x2, 0x2, 0x6, 
    0x132, 0x3, 0x2, 0x2, 0x2, 0x8, 0x137, 0x3, 0x2, 0x2, 0x2, 0xa, 0x139, 
    0x3, 0x2, 0x2, 0x2, 0xc, 0x146, 0x3, 0x2, 0x2, 0x2, 0xe, 0x150, 0x3, 
    0x2, 0x2, 0x2, 0x10, 0x16d, 0x3, 0x2, 0x2, 0x2, 0x12, 0x16f, 0x3, 0x2, 
    0x2, 0x2, 0x14, 0x178, 0x3, 0x2, 0x2, 0x2, 0x16, 0x181, 0x3, 0x2, 0x2, 
    0x2, 0x18, 0x18b, 0x3, 0x2, 0x2, 0x2, 0x1a, 0x18d, 0x3, 0x2, 0x2, 0x2, 
    0x1c, 0x199, 0x3, 0x2, 0x2, 0x2, 0x1e, 0x1a2, 0x3, 0x2, 0x2, 0x2, 0x20, 
    0x1ac, 0x3, 0x2, 0x2, 0x2, 0x22, 0x1ae, 0x3, 0x2, 0x2, 0x2, 0x24, 0x1d1, 
    0x3, 0x2, 0x2, 0x2, 0x26, 0x1d3, 0x3, 0x2, 0x2, 0x2, 0x28, 0x1dc, 0x3, 
    0x2, 0x2, 0x2, 0x2a, 0x1e6, 0x3, 0x2, 0x2, 0x2, 0x2c, 0x1e8, 0x3, 0x2, 
    0x2, 0x2, 0x2e, 0x1f4, 0x3, 0x2, 0x2, 0x2, 0x30, 0x1fa, 0x3, 0x2, 0x2, 
    0x2, 0x32, 0x20a, 0x3, 0x2, 0x2, 0x2, 0x34, 0x242, 0x3, 0x2, 0x2, 0x2, 
    0x36, 0x245, 0x3, 0x2, 0x2, 0x2, 0x38, 0x254, 0x3, 0x2, 0x2, 0x2, 0x3a, 
    0x266, 0x3, 0x2, 0x2, 0x2, 0x3c, 0x275, 0x3, 0x2, 0x2, 0x2, 0x3e, 0x287, 
    0x3, 0x2, 0x2, 0x2, 0x40, 0x299, 0x3, 0x2, 0x2, 0x2, 0x42, 0x2a8, 0x3, 
    0x2, 0x2, 0x2, 0x44, 0x2b6, 0x3, 0x2, 0x2, 0x2, 0x46, 0x2bf, 0x3, 0x2, 
    0x2, 0x2, 0x48, 0x2d7, 0x3, 0x2, 0x2, 0x2, 0x4a, 0x2d9, 0x3, 0x2, 0x2, 
    0x2, 0x4c, 0x2e3, 0x3, 0x2, 0x2, 0x2, 0x4e, 0x2f2, 0x3, 0x2, 0x2, 0x2, 
    0x50, 0x301, 0x3, 0x2, 0x2, 0x2, 0x52, 0x313, 0x3, 0x2, 0x2, 0x2, 0x54, 
    0x325, 0x3, 0x2, 0x2, 0x2, 0x56, 0x337, 0x3, 0x2, 0x2, 0x2, 0x58, 0x349, 
    0x3, 0x2, 0x2, 0x2, 0x5a, 0x358, 0x3, 0x2, 0x2, 0x2, 0x5c, 0x36a, 0x3, 
    0x2, 0x2, 0x2, 0x5e, 0x37c, 0x3, 0x2, 0x2, 0x2, 0x60, 0x38e, 0x3, 0x2, 
    0x2, 0x2, 0x62, 0x39d, 0x3, 0x2, 0x2, 0x2, 0x64, 0x3af, 0x3, 0x2, 0x2, 
    0x2, 0x66, 0x3be, 0x3, 0x2, 0x2, 0x2, 0x68, 0x3d0, 0x3, 0x2, 0x2, 0x2, 
    0x6a, 0x3e1, 0x3, 0x2, 0x2, 0x2, 0x6c, 0x3f5, 0x3, 0x2, 0x2, 0x2, 0x6e, 
    0x3fd, 0x3, 0x2, 0x2, 0x2, 0x70, 0x405, 0x3, 0x2, 0x2, 0x2, 0x72, 0x40d, 
    0x3, 0x2, 0x2, 0x2, 0x74, 0x416, 0x3, 0x2, 0x2, 0x2, 0x76, 0x42d, 0x3, 
    0x2, 0x2, 0x2, 0x78, 0x42f, 0x3, 0x2, 0x2, 0x2, 0x7a, 0x439, 0x3, 0x2, 
    0x2, 0x2, 0x7c, 0x442, 0x3, 0x2, 0x2, 0x2, 0x7e, 0x452, 0x3, 0x2, 0x2, 
    0x2, 0x80, 0x45f, 0x3, 0x2, 0x2, 0x2, 0x82, 0x469, 0x3, 0x2, 0x2, 0x2, 
    0x84, 0x47a, 0x3, 0x2, 0x2, 0x2, 0x86, 0x47e, 0x3, 0x2, 0x2, 0x2, 0x88, 
    0x48b, 0x3, 0x2, 0x2, 0x2, 0x8a, 0x4a2, 0x3, 0x2, 0x2, 0x2, 0x8c, 0x4a4, 
    0x3, 0x2, 0x2, 0x2, 0x8e, 0x4ad, 0x3, 0x2, 0x2, 0x2, 0x90, 0x4be, 0x3, 
    0x2, 0x2, 0x2, 0x92, 0x4c0, 0x3, 0x2, 0x2, 0x2, 0x94, 0x4e0, 0x3, 0x2, 
    0x2, 0x2, 0x96, 0x4e2, 0x3, 0x2, 0x2, 0x2, 0x98, 0x502, 0x3, 0x2, 0x2, 
    0x2, 0x9a, 0x519, 0x3, 0x2, 0x2, 0x2, 0x9c, 0x530, 0x3, 0x2, 0x2, 0x2, 
    0x9e, 0x547, 0x3, 0x2, 0x2, 0x2, 0xa0, 0x55e, 0x3, 0x2, 0x2, 0x2, 0xa2, 
    0x560, 0x3, 0x2, 0x2, 0x2, 0xa4, 0x581, 0x3, 0x2, 0x2, 0x2, 0xa6, 0x583, 
    0x3, 0x2, 0x2, 0x2, 0xa8, 0x58b, 0x3, 0x2, 0x2, 0x2, 0xaa, 0x59e, 0x3, 
    0x2, 0x2, 0x2, 0xac, 0x5a0, 0x3, 0x2, 0x2, 0x2, 0xae, 0x5a9, 0x3, 0x2, 
    0x2, 0x2, 0xb0, 0x5c5, 0x3, 0x2, 0x2, 0x2, 0xb2, 0x60b, 0x3, 0x2, 0x2, 
    0x2, 0xb4, 0x60d, 0x3, 0x2, 0x2, 0x2, 0xb6, 0x62c, 0x3, 0x2, 0x2, 0x2, 
    0xb8, 0x62e, 0x3, 0x2, 0x2, 0x2, 0xba, 0x636, 0x3, 0x2, 0x2, 0x2, 0xbc, 
    0x64a, 0x3, 0x2, 0x2, 0x2, 0xbe, 0x64c, 0x3, 0x2, 0x2, 0x2, 0xc0, 0x655, 
    0x3, 0x2, 0x2, 0x2, 0xc2, 0x67d, 0x3, 0x2, 0x2, 0x2, 0xc4, 0x67f, 0x3, 
    0x2, 0x2, 0x2, 0xc6, 0x68f, 0x3, 0x2, 0x2, 0x2, 0xc8, 0x6a1, 0x3, 0x2, 
    0x2, 0x2, 0xca, 0x6a5, 0x3, 0x2, 0x2, 0x2, 0xcc, 0x6a9, 0x3, 0x2, 0x2, 
    0x2, 0xce, 0x6ad, 0x3, 0x2, 0x2, 0x2, 0xd0, 0x6cd, 0x3, 0x2, 0x2, 0x2, 
    0xd2, 0x6dc, 0x3, 0x2, 0x2, 0x2, 0xd4, 0x6e1, 0x3, 0x2, 0x2, 0x2, 0xd6, 
    0x6e3, 0x3, 0x2, 0x2, 0x2, 0xd8, 0x6e7, 0x3, 0x2, 0x2, 0x2, 0xda, 0x6eb, 
    0x3, 0x2, 0x2, 0x2, 0xdc, 0x6ef, 0x3, 0x2, 0x2, 0x2, 0xde, 0x705, 0x3, 
    0x2, 0x2, 0x2, 0xe0, 0x733, 0x3, 0x2, 0x2, 0x2, 0xe2, 0x747, 0x3, 0x2, 
    0x2, 0x2, 0xe4, 0x74a, 0x3, 0x2, 0x2, 0x2, 0xe6, 0x75b, 0x3, 0x2, 0x2, 
    0x2, 0xe8, 0x75d, 0x3, 0x2, 0x2, 0x2, 0xea, 0x779, 0x3, 0x2, 0x2, 0x2, 
    0xec, 0x787, 0x3, 0x2, 0x2, 0x2, 0xee, 0x78f, 0x3, 0x2, 0x2, 0x2, 0xf0, 
    0x798, 0x3, 0x2, 0x2, 0x2, 0xf2, 0x79c, 0x3, 0x2, 0x2, 0x2, 0xf4, 0x7a6, 
    0x3, 0x2, 0x2, 0x2, 0xf6, 0x7b2, 0x3, 0x2, 0x2, 0x2, 0xf8, 0x7b4, 0x3, 
    0x2, 0x2, 0x2, 0xfa, 0x7b6, 0x3, 0x2, 0x2, 0x2, 0xfc, 0x7c8, 0x3, 0x2, 
    0x2, 0x2, 0xfe, 0x7ca, 0x3, 0x2, 0x2, 0x2, 0x100, 0x7cc, 0x3, 0x2, 0x2, 
    0x2, 0x102, 0x7ce, 0x3, 0x2, 0x2, 0x2, 0x104, 0x106, 0x7, 0xdf, 0x2, 
    0x2, 0x105, 0x104, 0x3, 0x2, 0x2, 0x2, 0x106, 0x109, 0x3, 0x2, 0x2, 
    0x2, 0x107, 0x105, 0x3, 0x2, 0x2, 0x2, 0x107, 0x108, 0x3, 0x2, 0x2, 
    0x2, 0x108, 0x113, 0x3, 0x2, 0x2, 0x2, 0x109, 0x107, 0x3, 0x2, 0x2, 
    0x2, 0x10a, 0x10e, 0x5, 0x6, 0x4, 0x2, 0x10b, 0x10d, 0x7, 0xdf, 0x2, 
    0x2, 0x10c, 0x10b, 0x3, 0x2, 0x2, 0x2, 0x10d, 0x110, 0x3, 0x2, 0x2, 
    0x2, 0x10e, 0x10c, 0x3, 0x2, 0x2, 0x2, 0x10e, 0x10f, 0x3, 0x2, 0x2, 
    0x2, 0x10f, 0x112, 0x3, 0x2, 0x2, 0x2, 0x110, 0x10e, 0x3, 0x2, 0x2, 
    0x2, 0x111, 0x10a, 0x3, 0x2, 0x2, 0x2, 0x112, 0x115, 0x3, 0x2, 0x2, 
    0x2, 0x113, 0x111, 0x3, 0x2, 0x2, 0x2, 0x113, 0x114, 0x3, 0x2, 0x2, 
    0x2, 0x114, 0x116, 0x3, 0x2, 0x2, 0x2, 0x115, 0x113, 0x3, 0x2, 0x2, 
    0x2, 0x116, 0x117, 0x7, 0x2, 0x2, 0x3, 0x117, 0x3, 0x3, 0x2, 0x2, 0x2, 
    0x118, 0x11a, 0x7, 0xda, 0x2, 0x2, 0x119, 0x118, 0x3, 0x2, 0x2, 0x2, 
    0x11a, 0x11b, 0x3, 0x2, 0x2, 0x2, 0x11b, 0x119, 0x3, 0x2, 0x2, 0x2, 
    0x11b, 0x11c, 0x3, 0x2, 0x2, 0x2, 0x11c, 0x123, 0x3, 0x2, 0x2, 0x2, 
    0x11d, 0x11f, 0x7, 0xdf, 0x2, 0x2, 0x11e, 0x11d, 0x3, 0x2, 0x2, 0x2, 
    0x11f, 0x120, 0x3, 0x2, 0x2, 0x2, 0x120, 0x11e, 0x3, 0x2, 0x2, 0x2, 
    0x120, 0x121, 0x3, 0x2, 0x2, 0x2, 0x121, 0x124, 0x3, 0x2, 0x2, 0x2, 
    0x122, 0x124, 0x7, 0x2, 0x2, 0x3, 0x123, 0x11e, 0x3, 0x2, 0x2, 0x2, 
    0x123, 0x122, 0x3, 0x2, 0x2, 0x2, 0x124, 0x5, 0x3, 0x2, 0x2, 0x2, 0x125, 
    0x133, 0x5, 0x8, 0x5, 0x2, 0x126, 0x133, 0x5, 0x14, 0xb, 0x2, 0x127, 
    0x133, 0x5, 0x26, 0x14, 0x2, 0x128, 0x133, 0x5, 0x34, 0x1b, 0x2, 0x129, 
    0x133, 0x5, 0x80, 0x41, 0x2, 0x12a, 0x133, 0x5, 0x82, 0x42, 0x2, 0x12b, 
    0x133, 0x5, 0xc2, 0x62, 0x2, 0x12c, 0x133, 0x5, 0x88, 0x45, 0x2, 0x12d, 
    0x133, 0x5, 0x12, 0xa, 0x2, 0x12e, 0x133, 0x5, 0xc4, 0x63, 0x2, 0x12f, 
    0x133, 0x5, 0x1c, 0xf, 0x2, 0x130, 0x133, 0x5, 0x24, 0x13, 0x2, 0x131, 
    0x133, 0x5, 0xa6, 0x54, 0x2, 0x132, 0x125, 0x3, 0x2, 0x2, 0x2, 0x132, 
    0x126, 0x3, 0x2, 0x2, 0x2, 0x132, 0x127, 0x3, 0x2, 0x2, 0x2, 0x132, 
    0x128, 0x3, 0x2, 0x2, 0x2, 0x132, 0x129, 0x3, 0x2, 0x2, 0x2, 0x132, 
    0x12a, 0x3, 0x2, 0x2, 0x2, 0x132, 0x12b, 0x3, 0x2, 0x2, 0x2, 0x132, 
    0x12c, 0x3, 0x2, 0x2, 0x2, 0x132, 0x12d, 0x3, 0x2, 0x2, 0x2, 0x132, 
    0x12e, 0x3, 0x2, 0x2, 0x2, 0x132, 0x12f, 0x3, 0x2, 0x2, 0x2, 0x132, 
    0x130, 0x3, 0x2, 0x2, 0x2, 0x132, 0x131, 0x3, 0x2, 0x2, 0x2, 0x133, 
    0x7, 0x3, 0x2, 0x2, 0x2, 0x134, 0x138, 0x5, 0xa, 0x6, 0x2, 0x135, 0x138, 
    0x5, 0xc, 0x7, 0x2, 0x136, 0x138, 0x5, 0xe, 0x8, 0x2, 0x137, 0x134, 
    0x3, 0x2, 0x2, 0x2, 0x137, 0x135, 0x3, 0x2, 0x2, 0x2, 0x137, 0x136, 
    0x3, 0x2, 0x2, 0x2, 0x138, 0x9, 0x3, 0x2, 0x2, 0x2, 0x139, 0x13a, 0x7, 
    0x7, 0x2, 0x2, 0x13a, 0x13c, 0x5, 0xfa, 0x7e, 0x2, 0x13b, 0x13d, 0x5, 
    0xec, 0x77, 0x2, 0x13c, 0x13b, 0x3, 0x2, 0x2, 0x2, 0x13c, 0x13d, 0x3, 
    0x2, 0x2, 0x2, 0x13d, 0x144, 0x3, 0x2, 0x2, 0x2, 0x13e, 0x140, 0x7, 
    0xdf, 0x2, 0x2, 0x13f, 0x13e, 0x3, 0x2, 0x2, 0x2, 0x140, 0x141, 0x3, 
    0x2, 0x2, 0x2, 0x141, 0x13f, 0x3, 0x2, 0x2, 0x2, 0x141, 0x142, 0x3, 
    0x2, 0x2, 0x2, 0x142, 0x145, 0x3, 0x2, 0x2, 0x2, 0x143, 0x145, 0x7, 
    0x2, 0x2, 0x3, 0x144, 0x13f, 0x3, 0x2, 0x2, 0x2, 0x144, 0x143, 0x3, 
    0x2, 0x2, 0x2, 0x145, 0xb, 0x3, 0x2, 0x2, 0x2, 0x146, 0x147, 0x7, 0x8, 
    0x2, 0x2, 0x147, 0x14e, 0x5, 0xfa, 0x7e, 0x2, 0x148, 0x14a, 0x7, 0xdf, 
    0x2, 0x2, 0x149, 0x148, 0x3, 0x2, 0x2, 0x2, 0x14a, 0x14b, 0x3, 0x2, 
    0x2, 0x2, 0x14b, 0x149, 0x3, 0x2, 0x2, 0x2, 0x14b, 0x14c, 0x3, 0x2, 
    0x2, 0x2, 0x14c, 0x14f, 0x3, 0x2, 0x2, 0x2, 0x14d, 0x14f, 0x7, 0x2, 
    0x2, 0x3, 0x14e, 0x149, 0x3, 0x2, 0x2, 0x2, 0x14e, 0x14d, 0x3, 0x2, 
    0x2, 0x2, 0x14f, 0xd, 0x3, 0x2, 0x2, 0x2, 0x150, 0x151, 0x7, 0x9, 0x2, 
    0x2, 0x151, 0x153, 0x5, 0xfa, 0x7e, 0x2, 0x152, 0x154, 0x7, 0xc0, 0x2, 
    0x2, 0x153, 0x152, 0x3, 0x2, 0x2, 0x2, 0x153, 0x154, 0x3, 0x2, 0x2, 
    0x2, 0x154, 0x156, 0x3, 0x2, 0x2, 0x2, 0x155, 0x157, 0x7, 0xda, 0x2, 
    0x2, 0x156, 0x155, 0x3, 0x2, 0x2, 0x2, 0x156, 0x157, 0x3, 0x2, 0x2, 
    0x2, 0x157, 0x15e, 0x3, 0x2, 0x2, 0x2, 0x158, 0x15a, 0x7, 0xdf, 0x2, 
    0x2, 0x159, 0x158, 0x3, 0x2, 0x2, 0x2, 0x15a, 0x15b, 0x3, 0x2, 0x2, 
    0x2, 0x15b, 0x159, 0x3, 0x2, 0x2, 0x2, 0x15b, 0x15c, 0x3, 0x2, 0x2, 
    0x2, 0x15c, 0x15f, 0x3, 0x2, 0x2, 0x2, 0x15d, 0x15f, 0x7, 0x2, 0x2, 
    0x3, 0x15e, 0x159, 0x3, 0x2, 0x2, 0x2, 0x15e, 0x15d, 0x3, 0x2, 0x2, 
    0x2, 0x15f, 0xf, 0x3, 0x2, 0x2, 0x2, 0x160, 0x161, 0x7, 0x11, 0x2, 0x2, 
    0x161, 0x162, 0x7, 0x1f, 0x2, 0x2, 0x162, 0x163, 0x7, 0xab, 0x2, 0x2, 
    0x163, 0x16e, 0x7, 0x2e, 0x2, 0x2, 0x164, 0x165, 0x7, 0x11, 0x2, 0x2, 
    0x165, 0x166, 0x7, 0x1f, 0x2, 0x2, 0x166, 0x167, 0x7, 0xab, 0x2, 0x2, 
    0x167, 0x16b, 0x7, 0x2d, 0x2, 0x2, 0x168, 0x169, 0x7, 0x27, 0x2, 0x2, 
    0x169, 0x16a, 0x7, 0xab, 0x2, 0x2, 0x16a, 0x16c, 0x7, 0xda, 0x2, 0x2, 
    0x16b, 0x168, 0x3, 0x2, 0x2, 0x2, 0x16b, 0x16c, 0x3, 0x2, 0x2, 0x2, 
    0x16c, 0x16e, 0x3, 0x2, 0x2, 0x2, 0x16d, 0x160, 0x3, 0x2, 0x2, 0x2, 
    0x16d, 0x164, 0x3, 0x2, 0x2, 0x2, 0x16e, 0x11, 0x3, 0x2, 0x2, 0x2, 0x16f, 
    0x176, 0x5, 0x10, 0x9, 0x2, 0x170, 0x172, 0x7, 0xdf, 0x2, 0x2, 0x171, 
    0x170, 0x3, 0x2, 0x2, 0x2, 0x172, 0x173, 0x3, 0x2, 0x2, 0x2, 0x173, 
    0x171, 0x3, 0x2, 0x2, 0x2, 0x173, 0x174, 0x3, 0x2, 0x2, 0x2, 0x174, 
    0x177, 0x3, 0x2, 0x2, 0x2, 0x175, 0x177, 0x7, 0x2, 0x2, 0x3, 0x176, 
    0x171, 0x3, 0x2, 0x2, 0x2, 0x176, 0x175, 0x3, 0x2, 0x2, 0x2, 0x177, 
    0x13, 0x3, 0x2, 0x2, 0x2, 0x178, 0x17c, 0x5, 0x16, 0xc, 0x2, 0x179, 
    0x17b, 0x5, 0x18, 0xd, 0x2, 0x17a, 0x179, 0x3, 0x2, 0x2, 0x2, 0x17b, 
    0x17e, 0x3, 0x2, 0x2, 0x2, 0x17c, 0x17a, 0x3, 0x2, 0x2, 0x2, 0x17c, 
    0x17d, 0x3, 0x2, 0x2, 0x2, 0x17d, 0x17f, 0x3, 0x2, 0x2, 0x2, 0x17e, 
    0x17c, 0x3, 0x2, 0x2, 0x2, 0x17f, 0x180, 0x5, 0x1a, 0xe, 0x2, 0x180, 
    0x15, 0x3, 0x2, 0x2, 0x2, 0x181, 0x182, 0x7, 0xa, 0x2, 0x2, 0x182, 0x189, 
    0x7, 0xda, 0x2, 0x2, 0x183, 0x185, 0x7, 0xdf, 0x2, 0x2, 0x184, 0x183, 
    0x3, 0x2, 0x2, 0x2, 0x185, 0x186, 0x3, 0x2, 0x2, 0x2, 0x186, 0x184, 
    0x3, 0x2, 0x2, 0x2, 0x186, 0x187, 0x3, 0x2, 0x2, 0x2, 0x187, 0x18a, 
    0x3, 0x2, 0x2, 0x2, 0x188, 0x18a, 0x7, 0x2, 0x2, 0x3, 0x189, 0x184, 
    0x3, 0x2, 0x2, 0x2, 0x189, 0x188, 0x3, 0x2, 0x2, 0x2, 0x18a, 0x17, 0x3, 
    0x2, 0x2, 0x2, 0x18b, 0x18c, 0x5, 0x6, 0x4, 0x2, 0x18c, 0x19, 0x3, 0x2, 
    0x2, 0x2, 0x18d, 0x18f, 0x7, 0xb, 0x2, 0x2, 0x18e, 0x190, 0x7, 0xda, 
    0x2, 0x2, 0x18f, 0x18e, 0x3, 0x2, 0x2, 0x2, 0x18f, 0x190, 0x3, 0x2, 
    0x2, 0x2, 0x190, 0x197, 0x3, 0x2, 0x2, 0x2, 0x191, 0x193, 0x7, 0xdf, 
    0x2, 0x2, 0x192, 0x191, 0x3, 0x2, 0x2, 0x2, 0x193, 0x194, 0x3, 0x2, 
    0x2, 0x2, 0x194, 0x192, 0x3, 0x2, 0x2, 0x2, 0x194, 0x195, 0x3, 0x2, 
    0x2, 0x2, 0x195, 0x198, 0x3, 0x2, 0x2, 0x2, 0x196, 0x198, 0x7, 0x2, 
    0x2, 0x3, 0x197, 0x192, 0x3, 0x2, 0x2, 0x2, 0x197, 0x196, 0x3, 0x2, 
    0x2, 0x2, 0x198, 0x1b, 0x3, 0x2, 0x2, 0x2, 0x199, 0x19d, 0x5, 0x1e, 
    0x10, 0x2, 0x19a, 0x19c, 0x5, 0x20, 0x11, 0x2, 0x19b, 0x19a, 0x3, 0x2, 
    0x2, 0x2, 0x19c, 0x19f, 0x3, 0x2, 0x2, 0x2, 0x19d, 0x19b, 0x3, 0x2, 
    0x2, 0x2, 0x19d, 0x19e, 0x3, 0x2, 0x2, 0x2, 0x19e, 0x1a0, 0x3, 0x2, 
    0x2, 0x2, 0x19f, 0x19d, 0x3, 0x2, 0x2, 0x2, 0x1a0, 0x1a1, 0x5, 0x22, 
    0x12, 0x2, 0x1a1, 0x1d, 0x3, 0x2, 0x2, 0x2, 0x1a2, 0x1a3, 0x7, 0xc, 
    0x2, 0x2, 0x1a3, 0x1aa, 0x7, 0xda, 0x2, 0x2, 0x1a4, 0x1a6, 0x7, 0xdf, 
    0x2, 0x2, 0x1a5, 0x1a4, 0x3, 0x2, 0x2, 0x2, 0x1a6, 0x1a7, 0x3, 0x2, 
    0x2, 0x2, 0x1a7, 0x1a5, 0x3, 0x2, 0x2, 0x2, 0x1a7, 0x1a8, 0x3, 0x2, 
    0x2, 0x2, 0x1a8, 0x1ab, 0x3, 0x2, 0x2, 0x2, 0x1a9, 0x1ab, 0x7, 0x2, 
    0x2, 0x3, 0x1aa, 0x1a5, 0x3, 0x2, 0x2, 0x2, 0x1aa, 0x1a9, 0x3, 0x2, 
    0x2, 0x2, 0x1ab, 0x1f, 0x3, 0x2, 0x2, 0x2, 0x1ac, 0x1ad, 0x5, 0x6, 0x4, 
    0x2, 0x1ad, 0x21, 0x3, 0x2, 0x2, 0x2, 0x1ae, 0x1b0, 0x7, 0xd, 0x2, 0x2, 
    0x1af, 0x1b1, 0x7, 0xda, 0x2, 0x2, 0x1b0, 0x1af, 0x3, 0x2, 0x2, 0x2, 
    0x1b0, 0x1b1, 0x3, 0x2, 0x2, 0x2, 0x1b1, 0x1b8, 0x3, 0x2, 0x2, 0x2, 
    0x1b2, 0x1b4, 0x7, 0xdf, 0x2, 0x2, 0x1b3, 0x1b2, 0x3, 0x2, 0x2, 0x2, 
    0x1b4, 0x1b5, 0x3, 0x2, 0x2, 0x2, 0x1b5, 0x1b3, 0x3, 0x2, 0x2, 0x2, 
    0x1b5, 0x1b6, 0x3, 0x2, 0x2, 0x2, 0x1b6, 0x1b9, 0x3, 0x2, 0x2, 0x2, 
    0x1b7, 0x1b9, 0x7, 0x2, 0x2, 0x3, 0x1b8, 0x1b3, 0x3, 0x2, 0x2, 0x2, 
    0x1b8, 0x1b7, 0x3, 0x2, 0x2, 0x2, 0x1b9, 0x23, 0x3, 0x2, 0x2, 0x2, 0x1ba, 
    0x1bb, 0x7, 0xda, 0x2, 0x2, 0x1bb, 0x1bc, 0x5, 0xd2, 0x6a, 0x2, 0x1bc, 
    0x1bd, 0x7, 0x2b, 0x2, 0x2, 0x1bd, 0x1c4, 0x5, 0xe4, 0x73, 0x2, 0x1be, 
    0x1c0, 0x7, 0xdf, 0x2, 0x2, 0x1bf, 0x1be, 0x3, 0x2, 0x2, 0x2, 0x1c0, 
    0x1c1, 0x3, 0x2, 0x2, 0x2, 0x1c1, 0x1bf, 0x3, 0x2, 0x2, 0x2, 0x1c1, 
    0x1c2, 0x3, 0x2, 0x2, 0x2, 0x1c2, 0x1c5, 0x3, 0x2, 0x2, 0x2, 0x1c3, 
    0x1c5, 0x7, 0x2, 0x2, 0x3, 0x1c4, 0x1bf, 0x3, 0x2, 0x2, 0x2, 0x1c4, 
    0x1c3, 0x3, 0x2, 0x2, 0x2, 0x1c5, 0x1d2, 0x3, 0x2, 0x2, 0x2, 0x1c6, 
    0x1c7, 0x7, 0xda, 0x2, 0x2, 0x1c7, 0x1c8, 0x5, 0xd2, 0x6a, 0x2, 0x1c8, 
    0x1cf, 0x7, 0x2b, 0x2, 0x2, 0x1c9, 0x1cb, 0x7, 0xdf, 0x2, 0x2, 0x1ca, 
    0x1c9, 0x3, 0x2, 0x2, 0x2, 0x1cb, 0x1cc, 0x3, 0x2, 0x2, 0x2, 0x1cc, 
    0x1ca, 0x3, 0x2, 0x2, 0x2, 0x1cc, 0x1cd, 0x3, 0x2, 0x2, 0x2, 0x1cd, 
    0x1d0, 0x3, 0x2, 0x2, 0x2, 0x1ce, 0x1d0, 0x7, 0x2, 0x2, 0x3, 0x1cf, 
    0x1ca, 0x3, 0x2, 0x2, 0x2, 0x1cf, 0x1ce, 0x3, 0x2, 0x2, 0x2, 0x1d0, 
    0x1d2, 0x3, 0x2, 0x2, 0x2, 0x1d1, 0x1ba, 0x3, 0x2, 0x2, 0x2, 0x1d1, 
    0x1c6, 0x3, 0x2, 0x2, 0x2, 0x1d2, 0x25, 0x3, 0x2, 0x2, 0x2, 0x1d3, 0x1d7, 
    0x5, 0x28, 0x15, 0x2, 0x1d4, 0x1d6, 0x5, 0x2a, 0x16, 0x2, 0x1d5, 0x1d4, 
    0x3, 0x2, 0x2, 0x2, 0x1d6, 0x1d9, 0x3, 0x2, 0x2, 0x2, 0x1d7, 0x1d5, 
    0x3, 0x2, 0x2, 0x2, 0x1d7, 0x1d8, 0x3, 0x2, 0x2, 0x2, 0x1d8, 0x1da, 
    0x3, 0x2, 0x2, 0x2, 0x1d9, 0x1d7, 0x3, 0x2, 0x2, 0x2, 0x1da, 0x1db, 
    0x5, 0x2c, 0x17, 0x2, 0x1db, 0x27, 0x3, 0x2, 0x2, 0x2, 0x1dc, 0x1dd, 
    0x9, 0x2, 0x2, 0x2, 0x1dd, 0x1df, 0x7, 0xda, 0x2, 0x2, 0x1de, 0x1e0, 
    0x5, 0xd2, 0x6a, 0x2, 0x1df, 0x1de, 0x3, 0x2, 0x2, 0x2, 0x1df, 0x1e0, 
    0x3, 0x2, 0x2, 0x2, 0x1e0, 0x1e2, 0x3, 0x2, 0x2, 0x2, 0x1e1, 0x1e3, 
    0x7, 0xdf, 0x2, 0x2, 0x1e2, 0x1e1, 0x3, 0x2, 0x2, 0x2, 0x1e3, 0x1e4, 
    0x3, 0x2, 0x2, 0x2, 0x1e4, 0x1e2, 0x3, 0x2, 0x2, 0x2, 0x1e4, 0x1e5, 
    0x3, 0x2, 0x2, 0x2, 0x1e5, 0x29, 0x3, 0x2, 0x2, 0x2, 0x1e6, 0x1e7, 0x5, 
    0x6, 0x4, 0x2, 0x1e7, 0x2b, 0x3, 0x2, 0x2, 0x2, 0x1e8, 0x1ea, 0x7, 0x10, 
    0x2, 0x2, 0x1e9, 0x1eb, 0x7, 0xda, 0x2, 0x2, 0x1ea, 0x1e9, 0x3, 0x2, 
    0x2, 0x2, 0x1ea, 0x1eb, 0x3, 0x2, 0x2, 0x2, 0x1eb, 0x1f2, 0x3, 0x2, 
    0x2, 0x2, 0x1ec, 0x1ee, 0x7, 0xdf, 0x2, 0x2, 0x1ed, 0x1ec, 0x3, 0x2, 
    0x2, 0x2, 0x1ee, 0x1ef, 0x3, 0x2, 0x2, 0x2, 0x1ef, 0x1ed, 0x3, 0x2, 
    0x2, 0x2, 0x1ef, 0x1f0, 0x3, 0x2, 0x2, 0x2, 0x1f0, 0x1f3, 0x3, 0x2, 
    0x2, 0x2, 0x1f1, 0x1f3, 0x7, 0x2, 0x2, 0x3, 0x1f2, 0x1ed, 0x3, 0x2, 
    0x2, 0x2, 0x1f2, 0x1f1, 0x3, 0x2, 0x2, 0x2, 0x1f3, 0x2d, 0x3, 0x2, 0x2, 
    0x2, 0x1f4, 0x1f5, 0x7, 0x28, 0x2, 0x2, 0x1f5, 0x1f6, 0x5, 0xde, 0x70, 
    0x2, 0x1f6, 0x1f8, 0x5, 0x32, 0x1a, 0x2, 0x1f7, 0x1f9, 0x5, 0x30, 0x19, 
    0x2, 0x1f8, 0x1f7, 0x3, 0x2, 0x2, 0x2, 0x1f8, 0x1f9, 0x3, 0x2, 0x2, 
    0x2, 0x1f9, 0x2f, 0x3, 0x2, 0x2, 0x2, 0x1fa, 0x1fb, 0x7, 0x29, 0x2, 
    0x2, 0x1fb, 0x1fc, 0x5, 0x32, 0x1a, 0x2, 0x1fc, 0x31, 0x3, 0x2, 0x2, 
    0x2, 0x1fd, 0x1ff, 0x7, 0xdf, 0x2, 0x2, 0x1fe, 0x1fd, 0x3, 0x2, 0x2, 
    0x2, 0x1ff, 0x202, 0x3, 0x2, 0x2, 0x2, 0x200, 0x1fe, 0x3, 0x2, 0x2, 
    0x2, 0x200, 0x201, 0x3, 0x2, 0x2, 0x2, 0x201, 0x203, 0x3, 0x2, 0x2, 
    0x2, 0x202, 0x200, 0x3, 0x2, 0x2, 0x2, 0x203, 0x207, 0x7, 0xc6, 0x2, 
    0x2, 0x204, 0x206, 0x7, 0xdf, 0x2, 0x2, 0x205, 0x204, 0x3, 0x2, 0x2, 
    0x2, 0x206, 0x209, 0x3, 0x2, 0x2, 0x2, 0x207, 0x205, 0x3, 0x2, 0x2, 
    0x2, 0x207, 0x208, 0x3, 0x2, 0x2, 0x2, 0x208, 0x20b, 0x3, 0x2, 0x2, 
    0x2, 0x209, 0x207, 0x3, 0x2, 0x2, 0x2, 0x20a, 0x200, 0x3, 0x2, 0x2, 
    0x2, 0x20a, 0x20b, 0x3, 0x2, 0x2, 0x2, 0x20b, 0x211, 0x3, 0x2, 0x2, 
    0x2, 0x20c, 0x212, 0x5, 0xc4, 0x63, 0x2, 0x20d, 0x212, 0x5, 0x34, 0x1b, 
    0x2, 0x20e, 0x212, 0x5, 0x88, 0x45, 0x2, 0x20f, 0x212, 0x5, 0x2e, 0x18, 
    0x2, 0x210, 0x212, 0x7, 0xdf, 0x2, 0x2, 0x211, 0x20c, 0x3, 0x2, 0x2, 
    0x2, 0x211, 0x20d, 0x3, 0x2, 0x2, 0x2, 0x211, 0x20e, 0x3, 0x2, 0x2, 
    0x2, 0x211, 0x20f, 0x3, 0x2, 0x2, 0x2, 0x211, 0x210, 0x3, 0x2, 0x2, 
    0x2, 0x212, 0x213, 0x3, 0x2, 0x2, 0x2, 0x213, 0x211, 0x3, 0x2, 0x2, 
    0x2, 0x213, 0x214, 0x3, 0x2, 0x2, 0x2, 0x214, 0x21c, 0x3, 0x2, 0x2, 
    0x2, 0x215, 0x217, 0x7, 0xdf, 0x2, 0x2, 0x216, 0x215, 0x3, 0x2, 0x2, 
    0x2, 0x217, 0x21a, 0x3, 0x2, 0x2, 0x2, 0x218, 0x216, 0x3, 0x2, 0x2, 
    0x2, 0x218, 0x219, 0x3, 0x2, 0x2, 0x2, 0x219, 0x21b, 0x3, 0x2, 0x2, 
    0x2, 0x21a, 0x218, 0x3, 0x2, 0x2, 0x2, 0x21b, 0x21d, 0x7, 0xc7, 0x2, 
    0x2, 0x21c, 0x218, 0x3, 0x2, 0x2, 0x2, 0x21c, 0x21d, 0x3, 0x2, 0x2, 
    0x2, 0x21d, 0x224, 0x3, 0x2, 0x2, 0x2, 0x21e, 0x220, 0x7, 0xdf, 0x2, 
    0x2, 0x21f, 0x21e, 0x3, 0x2, 0x2, 0x2, 0x220, 0x221, 0x3, 0x2, 0x2, 
    0x2, 0x221, 0x21f, 0x3, 0x2, 0x2, 0x2, 0x221, 0x222, 0x3, 0x2, 0x2, 
    0x2, 0x222, 0x225, 0x3, 0x2, 0x2, 0x2, 0x223, 0x225, 0x7, 0x2, 0x2, 
    0x3, 0x224, 0x21f, 0x3, 0x2, 0x2, 0x2, 0x224, 0x223, 0x3, 0x2, 0x2, 
    0x2, 0x225, 0x33, 0x3, 0x2, 0x2, 0x2, 0x226, 0x243, 0x5, 0x36, 0x1c, 
    0x2, 0x227, 0x243, 0x5, 0x38, 0x1d, 0x2, 0x228, 0x243, 0x5, 0x3a, 0x1e, 
    0x2, 0x229, 0x243, 0x5, 0x3c, 0x1f, 0x2, 0x22a, 0x243, 0x5, 0x3e, 0x20, 
    0x2, 0x22b, 0x243, 0x5, 0x40, 0x21, 0x2, 0x22c, 0x243, 0x5, 0x42, 0x22, 
    0x2, 0x22d, 0x243, 0x5, 0x44, 0x23, 0x2, 0x22e, 0x243, 0x5, 0x4c, 0x27, 
    0x2, 0x22f, 0x243, 0x5, 0x4e, 0x28, 0x2, 0x230, 0x243, 0x5, 0x50, 0x29, 
    0x2, 0x231, 0x243, 0x5, 0x52, 0x2a, 0x2, 0x232, 0x243, 0x5, 0x54, 0x2b, 
    0x2, 0x233, 0x243, 0x5, 0x56, 0x2c, 0x2, 0x234, 0x243, 0x5, 0x58, 0x2d, 
    0x2, 0x235, 0x243, 0x5, 0x5a, 0x2e, 0x2, 0x236, 0x243, 0x5, 0x5c, 0x2f, 
    0x2, 0x237, 0x243, 0x5, 0x5e, 0x30, 0x2, 0x238, 0x243, 0x5, 0x60, 0x31, 
    0x2, 0x239, 0x243, 0x5, 0x62, 0x32, 0x2, 0x23a, 0x243, 0x5, 0x64, 0x33, 
    0x2, 0x23b, 0x243, 0x5, 0x66, 0x34, 0x2, 0x23c, 0x243, 0x5, 0x68, 0x35, 
    0x2, 0x23d, 0x243, 0x5, 0x6a, 0x36, 0x2, 0x23e, 0x243, 0x5, 0x72, 0x3a, 
    0x2, 0x23f, 0x243, 0x5, 0x7c, 0x3f, 0x2, 0x240, 0x243, 0x5, 0x7e, 0x40, 
    0x2, 0x241, 0x243, 0x5, 0xb8, 0x5d, 0x2, 0x242, 0x226, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x227, 0x3, 0x2, 0x2, 0x2, 0x242, 0x228, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x229, 0x3, 0x2, 0x2, 0x2, 0x242, 0x22a, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x22b, 0x3, 0x2, 0x2, 0x2, 0x242, 0x22c, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x22d, 0x3, 0x2, 0x2, 0x2, 0x242, 0x22e, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x22f, 0x3, 0x2, 0x2, 0x2, 0x242, 0x230, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x231, 0x3, 0x2, 0x2, 0x2, 0x242, 0x232, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x233, 0x3, 0x2, 0x2, 0x2, 0x242, 0x234, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x235, 0x3, 0x2, 0x2, 0x2, 0x242, 0x236, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x237, 0x3, 0x2, 0x2, 0x2, 0x242, 0x238, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x239, 0x3, 0x2, 0x2, 0x2, 0x242, 0x23a, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x23b, 0x3, 0x2, 0x2, 0x2, 0x242, 0x23c, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x23d, 0x3, 0x2, 0x2, 0x2, 0x242, 0x23e, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x23f, 0x3, 0x2, 0x2, 0x2, 0x242, 0x240, 0x3, 0x2, 0x2, 
    0x2, 0x242, 0x241, 0x3, 0x2, 0x2, 0x2, 0x243, 0x35, 0x3, 0x2, 0x2, 0x2, 
    0x244, 0x246, 0x9, 0x3, 0x2, 0x2, 0x245, 0x244, 0x3, 0x2, 0x2, 0x2, 
    0x245, 0x246, 0x3, 0x2, 0x2, 0x2, 0x246, 0x247, 0x3, 0x2, 0x2, 0x2, 
    0x247, 0x249, 0x7, 0x36, 0x2, 0x2, 0x248, 0x24a, 0x5, 0xe4, 0x73, 0x2, 
    0x249, 0x248, 0x3, 0x2, 0x2, 0x2, 0x249, 0x24a, 0x3, 0x2, 0x2, 0x2, 
    0x24a, 0x251, 0x3, 0x2, 0x2, 0x2, 0x24b, 0x24d, 0x7, 0xdf, 0x2, 0x2, 
    0x24c, 0x24b, 0x3, 0x2, 0x2, 0x2, 0x24d, 0x24e, 0x3, 0x2, 0x2, 0x2, 
    0x24e, 0x24c, 0x3, 0x2, 0x2, 0x2, 0x24e, 0x24f, 0x3, 0x2, 0x2, 0x2, 
    0x24f, 0x252, 0x3, 0x2, 0x2, 0x2, 0x250, 0x252, 0x7, 0x2, 0x2, 0x3, 
    0x251, 0x24c, 0x3, 0x2, 0x2, 0x2, 0x251, 0x250, 0x3, 0x2, 0x2, 0x2, 
    0x252, 0x37, 0x3, 0x2, 0x2, 0x2, 0x253, 0x255, 0x9, 0x4, 0x2, 0x2, 0x254, 
    0x253, 0x3, 0x2, 0x2, 0x2, 0x254, 0x255, 0x3, 0x2, 0x2, 0x2, 0x255, 
    0x257, 0x3, 0x2, 0x2, 0x2, 0x256, 0x258, 0x5, 0xd2, 0x6a, 0x2, 0x257, 
    0x256, 0x3, 0x2, 0x2, 0x2, 0x257, 0x258, 0x3, 0x2, 0x2, 0x2, 0x258, 
    0x259, 0x3, 0x2, 0x2, 0x2, 0x259, 0x25b, 0x7, 0x37, 0x2, 0x2, 0x25a, 
    0x25c, 0x5, 0xe4, 0x73, 0x2, 0x25b, 0x25a, 0x3, 0x2, 0x2, 0x2, 0x25b, 
    0x25c, 0x3, 0x2, 0x2, 0x2, 0x25c, 0x263, 0x3, 0x2, 0x2, 0x2, 0x25d, 
    0x25f, 0x7, 0xdf, 0x2, 0x2, 0x25e, 0x25d, 0x3, 0x2, 0x2, 0x2, 0x25f, 
    0x260, 0x3, 0x2, 0x2, 0x2, 0x260, 0x25e, 0x3, 0x2, 0x2, 0x2, 0x260, 
    0x261, 0x3, 0x2, 0x2, 0x2, 0x261, 0x264, 0x3, 0x2, 0x2, 0x2, 0x262, 
    0x264, 0x7, 0x2, 0x2, 0x3, 0x263, 0x25e, 0x3, 0x2, 0x2, 0x2, 0x263, 
    0x262, 0x3, 0x2, 0x2, 0x2, 0x264, 0x39, 0x3, 0x2, 0x2, 0x2, 0x265, 0x267, 
    0x9, 0x5, 0x2, 0x2, 0x266, 0x265, 0x3, 0x2, 0x2, 0x2, 0x266, 0x267, 
    0x3, 0x2, 0x2, 0x2, 0x267, 0x268, 0x3, 0x2, 0x2, 0x2, 0x268, 0x26a, 
    0x7, 0x38, 0x2, 0x2, 0x269, 0x26b, 0x5, 0xe4, 0x73, 0x2, 0x26a, 0x269, 
    0x3, 0x2, 0x2, 0x2, 0x26a, 0x26b, 0x3, 0x2, 0x2, 0x2, 0x26b, 0x272, 
    0x3, 0x2, 0x2, 0x2, 0x26c, 0x26e, 0x7, 0xdf, 0x2, 0x2, 0x26d, 0x26c, 
    0x3, 0x2, 0x2, 0x2, 0x26e, 0x26f, 0x3, 0x2, 0x2, 0x2, 0x26f, 0x26d, 
    0x3, 0x2, 0x2, 0x2, 0x26f, 0x270, 0x3, 0x2, 0x2, 0x2, 0x270, 0x273, 
    0x3, 0x2, 0x2, 0x2, 0x271, 0x273, 0x7, 0x2, 0x2, 0x3, 0x272, 0x26d, 
    0x3, 0x2, 0x2, 0x2, 0x272, 0x271, 0x3, 0x2, 0x2, 0x2, 0x273, 0x3b, 0x3, 
    0x2, 0x2, 0x2, 0x274, 0x276, 0x9, 0x6, 0x2, 0x2, 0x275, 0x274, 0x3, 
    0x2, 0x2, 0x2, 0x275, 0x276, 0x3, 0x2, 0x2, 0x2, 0x276, 0x278, 0x3, 
    0x2, 0x2, 0x2, 0x277, 0x279, 0x5, 0xd2, 0x6a, 0x2, 0x278, 0x277, 0x3, 
    0x2, 0x2, 0x2, 0x278, 0x279, 0x3, 0x2, 0x2, 0x2, 0x279, 0x27a, 0x3, 
    0x2, 0x2, 0x2, 0x27a, 0x27c, 0x7, 0x39, 0x2, 0x2, 0x27b, 0x27d, 0x5, 
    0xe4, 0x73, 0x2, 0x27c, 0x27b, 0x3, 0x2, 0x2, 0x2, 0x27c, 0x27d, 0x3, 
    0x2, 0x2, 0x2, 0x27d, 0x284, 0x3, 0x2, 0x2, 0x2, 0x27e, 0x280, 0x7, 
    0xdf, 0x2, 0x2, 0x27f, 0x27e, 0x3, 0x2, 0x2, 0x2, 0x280, 0x281, 0x3, 
    0x2, 0x2, 0x2, 0x281, 0x27f, 0x3, 0x2, 0x2, 0x2, 0x281, 0x282, 0x3, 
    0x2, 0x2, 0x2, 0x282, 0x285, 0x3, 0x2, 0x2, 0x2, 0x283, 0x285, 0x7, 
    0x2, 0x2, 0x3, 0x284, 0x27f, 0x3, 0x2, 0x2, 0x2, 0x284, 0x283, 0x3, 
    0x2, 0x2, 0x2, 0x285, 0x3d, 0x3, 0x2, 0x2, 0x2, 0x286, 0x288, 0x9, 0x7, 
    0x2, 0x2, 0x287, 0x286, 0x3, 0x2, 0x2, 0x2, 0x287, 0x288, 0x3, 0x2, 
    0x2, 0x2, 0x288, 0x28a, 0x3, 0x2, 0x2, 0x2, 0x289, 0x28b, 0x5, 0xd2, 
    0x6a, 0x2, 0x28a, 0x289, 0x3, 0x2, 0x2, 0x2, 0x28a, 0x28b, 0x3, 0x2, 
    0x2, 0x2, 0x28b, 0x28c, 0x3, 0x2, 0x2, 0x2, 0x28c, 0x28e, 0x7, 0x3a, 
    0x2, 0x2, 0x28d, 0x28f, 0x5, 0xe4, 0x73, 0x2, 0x28e, 0x28d, 0x3, 0x2, 
    0x2, 0x2, 0x28e, 0x28f, 0x3, 0x2, 0x2, 0x2, 0x28f, 0x296, 0x3, 0x2, 
    0x2, 0x2, 0x290, 0x292, 0x7, 0xdf, 0x2, 0x2, 0x291, 0x290, 0x3, 0x2, 
    0x2, 0x2, 0x292, 0x293, 0x3, 0x2, 0x2, 0x2, 0x293, 0x291, 0x3, 0x2, 
    0x2, 0x2, 0x293, 0x294, 0x3, 0x2, 0x2, 0x2, 0x294, 0x297, 0x3, 0x2, 
    0x2, 0x2, 0x295, 0x297, 0x7, 0x2, 0x2, 0x3, 0x296, 0x291, 0x3, 0x2, 
    0x2, 0x2, 0x296, 0x295, 0x3, 0x2, 0x2, 0x2, 0x297, 0x3f, 0x3, 0x2, 0x2, 
    0x2, 0x298, 0x29a, 0x9, 0x8, 0x2, 0x2, 0x299, 0x298, 0x3, 0x2, 0x2, 
    0x2, 0x299, 0x29a, 0x3, 0x2, 0x2, 0x2, 0x29a, 0x29b, 0x3, 0x2, 0x2, 
    0x2, 0x29b, 0x29d, 0x7, 0x3b, 0x2, 0x2, 0x29c, 0x29e, 0x5, 0xe4, 0x73, 
    0x2, 0x29d, 0x29c, 0x3, 0x2, 0x2, 0x2, 0x29d, 0x29e, 0x3, 0x2, 0x2, 
    0x2, 0x29e, 0x2a5, 0x3, 0x2, 0x2, 0x2, 0x29f, 0x2a1, 0x7, 0xdf, 0x2, 
    0x2, 0x2a0, 0x29f, 0x3, 0x2, 0x2, 0x2, 0x2a1, 0x2a2, 0x3, 0x2, 0x2, 
    0x2, 0x2a2, 0x2a0, 0x3, 0x2, 0x2, 0x2, 0x2a2, 0x2a3, 0x3, 0x2, 0x2, 
    0x2, 0x2a3, 0x2a6, 0x3, 0x2, 0x2, 0x2, 0x2a4, 0x2a6, 0x7, 0x2, 0x2, 
    0x3, 0x2a5, 0x2a0, 0x3, 0x2, 0x2, 0x2, 0x2a5, 0x2a4, 0x3, 0x2, 0x2, 
    0x2, 0x2a6, 0x41, 0x3, 0x2, 0x2, 0x2, 0x2a7, 0x2a9, 0x9, 0x9, 0x2, 0x2, 
    0x2a8, 0x2a7, 0x3, 0x2, 0x2, 0x2, 0x2a8, 0x2a9, 0x3, 0x2, 0x2, 0x2, 
    0x2a9, 0x2aa, 0x3, 0x2, 0x2, 0x2, 0x2aa, 0x2ac, 0x7, 0x3c, 0x2, 0x2, 
    0x2ab, 0x2ad, 0x5, 0xe4, 0x73, 0x2, 0x2ac, 0x2ab, 0x3, 0x2, 0x2, 0x2, 
    0x2ac, 0x2ad, 0x3, 0x2, 0x2, 0x2, 0x2ad, 0x2b4, 0x3, 0x2, 0x2, 0x2, 
    0x2ae, 0x2b0, 0x7, 0xdf, 0x2, 0x2, 0x2af, 0x2ae, 0x3, 0x2, 0x2, 0x2, 
    0x2b0, 0x2b1, 0x3, 0x2, 0x2, 0x2, 0x2b1, 0x2af, 0x3, 0x2, 0x2, 0x2, 
    0x2b1, 0x2b2, 0x3, 0x2, 0x2, 0x2, 0x2b2, 0x2b5, 0x3, 0x2, 0x2, 0x2, 
    0x2b3, 0x2b5, 0x7, 0x2, 0x2, 0x3, 0x2b4, 0x2af, 0x3, 0x2, 0x2, 0x2, 
    0x2b4, 0x2b3, 0x3, 0x2, 0x2, 0x2, 0x2b5, 0x43, 0x3, 0x2, 0x2, 0x2, 0x2b6, 
    0x2b8, 0x5, 0x46, 0x24, 0x2, 0x2b7, 0x2b9, 0x5, 0x48, 0x25, 0x2, 0x2b8, 
    0x2b7, 0x3, 0x2, 0x2, 0x2, 0x2b9, 0x2ba, 0x3, 0x2, 0x2, 0x2, 0x2ba, 
    0x2b8, 0x3, 0x2, 0x2, 0x2, 0x2ba, 0x2bb, 0x3, 0x2, 0x2, 0x2, 0x2bb, 
    0x2bc, 0x3, 0x2, 0x2, 0x2, 0x2bc, 0x2bd, 0x5, 0x4a, 0x26, 0x2, 0x2bd, 
    0x45, 0x3, 0x2, 0x2, 0x2, 0x2be, 0x2c0, 0x9, 0xa, 0x2, 0x2, 0x2bf, 0x2be, 
    0x3, 0x2, 0x2, 0x2, 0x2bf, 0x2c0, 0x3, 0x2, 0x2, 0x2, 0x2c0, 0x2c1, 
    0x3, 0x2, 0x2, 0x2, 0x2c1, 0x2c5, 0x7, 0x3d, 0x2, 0x2, 0x2c2, 0x2c4, 
    0x7, 0xdf, 0x2, 0x2, 0x2c3, 0x2c2, 0x3, 0x2, 0x2, 0x2, 0x2c4, 0x2c7, 
    0x3, 0x2, 0x2, 0x2, 0x2c5, 0x2c3, 0x3, 0x2, 0x2, 0x2, 0x2c5, 0x2c6, 
    0x3, 0x2, 0x2, 0x2, 0x2c6, 0x2cb, 0x3, 0x2, 0x2, 0x2, 0x2c7, 0x2c5, 
    0x3, 0x2, 0x2, 0x2, 0x2c8, 0x2ca, 0x5, 0xe4, 0x73, 0x2, 0x2c9, 0x2c8, 
    0x3, 0x2, 0x2, 0x2, 0x2ca, 0x2cd, 0x3, 0x2, 0x2, 0x2, 0x2cb, 0x2c9, 
    0x3, 0x2, 0x2, 0x2, 0x2cb, 0x2cc, 0x3, 0x2, 0x2, 0x2, 0x2cc, 0x2ce, 
    0x3, 0x2, 0x2, 0x2, 0x2cd, 0x2cb, 0x3, 0x2, 0x2, 0x2, 0x2ce, 0x2d5, 
    0x7, 0xc6, 0x2, 0x2, 0x2cf, 0x2d1, 0x7, 0xdf, 0x2, 0x2, 0x2d0, 0x2cf, 
    0x3, 0x2, 0x2, 0x2, 0x2d1, 0x2d2, 0x3, 0x2, 0x2, 0x2, 0x2d2, 0x2d0, 
    0x3, 0x2, 0x2, 0x2, 0x2d2, 0x2d3, 0x3, 0x2, 0x2, 0x2, 0x2d3, 0x2d6, 
    0x3, 0x2, 0x2, 0x2, 0x2d4, 0x2d6, 0x7, 0x2, 0x2, 0x3, 0x2d5, 0x2d0, 
    0x3, 0x2, 0x2, 0x2, 0x2d5, 0x2d4, 0x3, 0x2, 0x2, 0x2, 0x2d6, 0x47, 0x3, 
    0x2, 0x2, 0x2, 0x2d7, 0x2d8, 0x5, 0x6, 0x4, 0x2, 0x2d8, 0x49, 0x3, 0x2, 
    0x2, 0x2, 0x2d9, 0x2e0, 0x7, 0xc7, 0x2, 0x2, 0x2da, 0x2dc, 0x7, 0xdf, 
    0x2, 0x2, 0x2db, 0x2da, 0x3, 0x2, 0x2, 0x2, 0x2dc, 0x2dd, 0x3, 0x2, 
    0x2, 0x2, 0x2dd, 0x2db, 0x3, 0x2, 0x2, 0x2, 0x2dd, 0x2de, 0x3, 0x2, 
    0x2, 0x2, 0x2de, 0x2e1, 0x3, 0x2, 0x2, 0x2, 0x2df, 0x2e1, 0x7, 0x2, 
    0x2, 0x3, 0x2e0, 0x2db, 0x3, 0x2, 0x2, 0x2, 0x2e0, 0x2df, 0x3, 0x2, 
    0x2, 0x2, 0x2e1, 0x4b, 0x3, 0x2, 0x2, 0x2, 0x2e2, 0x2e4, 0x9, 0xb, 0x2, 
    0x2, 0x2e3, 0x2e2, 0x3, 0x2, 0x2, 0x2, 0x2e3, 0x2e4, 0x3, 0x2, 0x2, 
    0x2, 0x2e4, 0x2e5, 0x3, 0x2, 0x2, 0x2, 0x2e5, 0x2e7, 0x7, 0x3e, 0x2, 
    0x2, 0x2e6, 0x2e8, 0x5, 0xe4, 0x73, 0x2, 0x2e7, 0x2e6, 0x3, 0x2, 0x2, 
    0x2, 0x2e7, 0x2e8, 0x3, 0x2, 0x2, 0x2, 0x2e8, 0x2ef, 0x3, 0x2, 0x2, 
    0x2, 0x2e9, 0x2eb, 0x7, 0xdf, 0x2, 0x2, 0x2ea, 0x2e9, 0x3, 0x2, 0x2, 
    0x2, 0x2eb, 0x2ec, 0x3, 0x2, 0x2, 0x2, 0x2ec, 0x2ea, 0x3, 0x2, 0x2, 
    0x2, 0x2ec, 0x2ed, 0x3, 0x2, 0x2, 0x2, 0x2ed, 0x2f0, 0x3, 0x2, 0x2, 
    0x2, 0x2ee, 0x2f0, 0x7, 0x2, 0x2, 0x3, 0x2ef, 0x2ea, 0x3, 0x2, 0x2, 
    0x2, 0x2ef, 0x2ee, 0x3, 0x2, 0x2, 0x2, 0x2f0, 0x4d, 0x3, 0x2, 0x2, 0x2, 
    0x2f1, 0x2f3, 0x9, 0xc, 0x2, 0x2, 0x2f2, 0x2f1, 0x3, 0x2, 0x2, 0x2, 
    0x2f2, 0x2f3, 0x3, 0x2, 0x2, 0x2, 0x2f3, 0x2f4, 0x3, 0x2, 0x2, 0x2, 
    0x2f4, 0x2f6, 0x7, 0x3f, 0x2, 0x2, 0x2f5, 0x2f7, 0x5, 0xe4, 0x73, 0x2, 
    0x2f6, 0x2f5, 0x3, 0x2, 0x2, 0x2, 0x2f6, 0x2f7, 0x3, 0x2, 0x2, 0x2, 
    0x2f7, 0x2fe, 0x3, 0x2, 0x2, 0x2, 0x2f8, 0x2fa, 0x7, 0xdf, 0x2, 0x2, 
    0x2f9, 0x2f8, 0x3, 0x2, 0x2, 0x2, 0x2fa, 0x2fb, 0x3, 0x2, 0x2, 0x2, 
    0x2fb, 0x2f9, 0x3, 0x2, 0x2, 0x2, 0x2fb, 0x2fc, 0x3, 0x2, 0x2, 0x2, 
    0x2fc, 0x2ff, 0x3, 0x2, 0x2, 0x2, 0x2fd, 0x2ff, 0x7, 0x2, 0x2, 0x3, 
    0x2fe, 0x2f9, 0x3, 0x2, 0x2, 0x2, 0x2fe, 0x2fd, 0x3, 0x2, 0x2, 0x2, 
    0x2ff, 0x4f, 0x3, 0x2, 0x2, 0x2, 0x300, 0x302, 0x9, 0xd, 0x2, 0x2, 0x301, 
    0x300, 0x3, 0x2, 0x2, 0x2, 0x301, 0x302, 0x3, 0x2, 0x2, 0x2, 0x302, 
    0x304, 0x3, 0x2, 0x2, 0x2, 0x303, 0x305, 0x5, 0xd2, 0x6a, 0x2, 0x304, 
    0x303, 0x3, 0x2, 0x2, 0x2, 0x304, 0x305, 0x3, 0x2, 0x2, 0x2, 0x305, 
    0x306, 0x3, 0x2, 0x2, 0x2, 0x306, 0x308, 0x7, 0x40, 0x2, 0x2, 0x307, 
    0x309, 0x5, 0xe4, 0x73, 0x2, 0x308, 0x307, 0x3, 0x2, 0x2, 0x2, 0x308, 
    0x309, 0x3, 0x2, 0x2, 0x2, 0x309, 0x310, 0x3, 0x2, 0x2, 0x2, 0x30a, 
    0x30c, 0x7, 0xdf, 0x2, 0x2, 0x30b, 0x30a, 0x3, 0x2, 0x2, 0x2, 0x30c, 
    0x30d, 0x3, 0x2, 0x2, 0x2, 0x30d, 0x30b, 0x3, 0x2, 0x2, 0x2, 0x30d, 
    0x30e, 0x3, 0x2, 0x2, 0x2, 0x30e, 0x311, 0x3, 0x2, 0x2, 0x2, 0x30f, 
    0x311, 0x7, 0x2, 0x2, 0x3, 0x310, 0x30b, 0x3, 0x2, 0x2, 0x2, 0x310, 
    0x30f, 0x3, 0x2, 0x2, 0x2, 0x311, 0x51, 0x3, 0x2, 0x2, 0x2, 0x312, 0x314, 
    0x9, 0xe, 0x2, 0x2, 0x313, 0x312, 0x3, 0x2, 0x2, 0x2, 0x313, 0x314, 
    0x3, 0x2, 0x2, 0x2, 0x314, 0x316, 0x3, 0x2, 0x2, 0x2, 0x315, 0x317, 
    0x5, 0xd2, 0x6a, 0x2, 0x316, 0x315, 0x3, 0x2, 0x2, 0x2, 0x316, 0x317, 
    0x3, 0x2, 0x2, 0x2, 0x317, 0x318, 0x3, 0x2, 0x2, 0x2, 0x318, 0x31a, 
    0x7, 0x41, 0x2, 0x2, 0x319, 0x31b, 0x5, 0xe4, 0x73, 0x2, 0x31a, 0x319, 
    0x3, 0x2, 0x2, 0x2, 0x31a, 0x31b, 0x3, 0x2, 0x2, 0x2, 0x31b, 0x322, 
    0x3, 0x2, 0x2, 0x2, 0x31c, 0x31e, 0x7, 0xdf, 0x2, 0x2, 0x31d, 0x31c, 
    0x3, 0x2, 0x2, 0x2, 0x31e, 0x31f, 0x3, 0x2, 0x2, 0x2, 0x31f, 0x31d, 
    0x3, 0x2, 0x2, 0x2, 0x31f, 0x320, 0x3, 0x2, 0x2, 0x2, 0x320, 0x323, 
    0x3, 0x2, 0x2, 0x2, 0x321, 0x323, 0x7, 0x2, 0x2, 0x3, 0x322, 0x31d, 
    0x3, 0x2, 0x2, 0x2, 0x322, 0x321, 0x3, 0x2, 0x2, 0x2, 0x323, 0x53, 0x3, 
    0x2, 0x2, 0x2, 0x324, 0x326, 0x9, 0xf, 0x2, 0x2, 0x325, 0x324, 0x3, 
    0x2, 0x2, 0x2, 0x325, 0x326, 0x3, 0x2, 0x2, 0x2, 0x326, 0x328, 0x3, 
    0x2, 0x2, 0x2, 0x327, 0x329, 0x5, 0xd2, 0x6a, 0x2, 0x328, 0x327, 0x3, 
    0x2, 0x2, 0x2, 0x328, 0x329, 0x3, 0x2, 0x2, 0x2, 0x329, 0x32a, 0x3, 
    0x2, 0x2, 0x2, 0x32a, 0x32c, 0x7, 0x42, 0x2, 0x2, 0x32b, 0x32d, 0x5, 
    0xe4, 0x73, 0x2, 0x32c, 0x32b, 0x3, 0x2, 0x2, 0x2, 0x32c, 0x32d, 0x3, 
    0x2, 0x2, 0x2, 0x32d, 0x334, 0x3, 0x2, 0x2, 0x2, 0x32e, 0x330, 0x7, 
    0xdf, 0x2, 0x2, 0x32f, 0x32e, 0x3, 0x2, 0x2, 0x2, 0x330, 0x331, 0x3, 
    0x2, 0x2, 0x2, 0x331, 0x32f, 0x3, 0x2, 0x2, 0x2, 0x331, 0x332, 0x3, 
    0x2, 0x2, 0x2, 0x332, 0x335, 0x3, 0x2, 0x2, 0x2, 0x333, 0x335, 0x7, 
    0x2, 0x2, 0x3, 0x334, 0x32f, 0x3, 0x2, 0x2, 0x2, 0x334, 0x333, 0x3, 
    0x2, 0x2, 0x2, 0x335, 0x55, 0x3, 0x2, 0x2, 0x2, 0x336, 0x338, 0x9, 0x10, 
    0x2, 0x2, 0x337, 0x336, 0x3, 0x2, 0x2, 0x2, 0x337, 0x338, 0x3, 0x2, 
    0x2, 0x2, 0x338, 0x33a, 0x3, 0x2, 0x2, 0x2, 0x339, 0x33b, 0x5, 0xd2, 
    0x6a, 0x2, 0x33a, 0x339, 0x3, 0x2, 0x2, 0x2, 0x33a, 0x33b, 0x3, 0x2, 
    0x2, 0x2, 0x33b, 0x33c, 0x3, 0x2, 0x2, 0x2, 0x33c, 0x33e, 0x7, 0x43, 
    0x2, 0x2, 0x33d, 0x33f, 0x5, 0xe4, 0x73, 0x2, 0x33e, 0x33d, 0x3, 0x2, 
    0x2, 0x2, 0x33e, 0x33f, 0x3, 0x2, 0x2, 0x2, 0x33f, 0x346, 0x3, 0x2, 
    0x2, 0x2, 0x340, 0x342, 0x7, 0xdf, 0x2, 0x2, 0x341, 0x340, 0x3, 0x2, 
    0x2, 0x2, 0x342, 0x343, 0x3, 0x2, 0x2, 0x2, 0x343, 0x341, 0x3, 0x2, 
    0x2, 0x2, 0x343, 0x344, 0x3, 0x2, 0x2, 0x2, 0x344, 0x347, 0x3, 0x2, 
    0x2, 0x2, 0x345, 0x347, 0x7, 0x2, 0x2, 0x3, 0x346, 0x341, 0x3, 0x2, 
    0x2, 0x2, 0x346, 0x345, 0x3, 0x2, 0x2, 0x2, 0x347, 0x57, 0x3, 0x2, 0x2, 
    0x2, 0x348, 0x34a, 0x9, 0x11, 0x2, 0x2, 0x349, 0x348, 0x3, 0x2, 0x2, 
    0x2, 0x349, 0x34a, 0x3, 0x2, 0x2, 0x2, 0x34a, 0x34b, 0x3, 0x2, 0x2, 
    0x2, 0x34b, 0x34d, 0x7, 0x44, 0x2, 0x2, 0x34c, 0x34e, 0x5, 0xe4, 0x73, 
    0x2, 0x34d, 0x34c, 0x3, 0x2, 0x2, 0x2, 0x34d, 0x34e, 0x3, 0x2, 0x2, 
    0x2, 0x34e, 0x355, 0x3, 0x2, 0x2, 0x2, 0x34f, 0x351, 0x7, 0xdf, 0x2, 
    0x2, 0x350, 0x34f, 0x3, 0x2, 0x2, 0x2, 0x351, 0x352, 0x3, 0x2, 0x2, 
    0x2, 0x352, 0x350, 0x3, 0x2, 0x2, 0x2, 0x352, 0x353, 0x3, 0x2, 0x2, 
    0x2, 0x353, 0x356, 0x3, 0x2, 0x2, 0x2, 0x354, 0x356, 0x7, 0x2, 0x2, 
    0x3, 0x355, 0x350, 0x3, 0x2, 0x2, 0x2, 0x355, 0x354, 0x3, 0x2, 0x2, 
    0x2, 0x356, 0x59, 0x3, 0x2, 0x2, 0x2, 0x357, 0x359, 0x9, 0x12, 0x2, 
    0x2, 0x358, 0x357, 0x3, 0x2, 0x2, 0x2, 0x358, 0x359, 0x3, 0x2, 0x2, 
    0x2, 0x359, 0x35b, 0x3, 0x2, 0x2, 0x2, 0x35a, 0x35c, 0x5, 0xd2, 0x6a, 
    0x2, 0x35b, 0x35a, 0x3, 0x2, 0x2, 0x2, 0x35b, 0x35c, 0x3, 0x2, 0x2, 
    0x2, 0x35c, 0x35d, 0x3, 0x2, 0x2, 0x2, 0x35d, 0x35f, 0x7, 0x45, 0x2, 
    0x2, 0x35e, 0x360, 0x5, 0xe4, 0x73, 0x2, 0x35f, 0x35e, 0x3, 0x2, 0x2, 
    0x2, 0x35f, 0x360, 0x3, 0x2, 0x2, 0x2, 0x360, 0x367, 0x3, 0x2, 0x2, 
    0x2, 0x361, 0x363, 0x7, 0xdf, 0x2, 0x2, 0x362, 0x361, 0x3, 0x2, 0x2, 
    0x2, 0x363, 0x364, 0x3, 0x2, 0x2, 0x2, 0x364, 0x362, 0x3, 0x2, 0x2, 
    0x2, 0x364, 0x365, 0x3, 0x2, 0x2, 0x2, 0x365, 0x368, 0x3, 0x2, 0x2, 
    0x2, 0x366, 0x368, 0x7, 0x2, 0x2, 0x3, 0x367, 0x362, 0x3, 0x2, 0x2, 
    0x2, 0x367, 0x366, 0x3, 0x2, 0x2, 0x2, 0x368, 0x5b, 0x3, 0x2, 0x2, 0x2, 
    0x369, 0x36b, 0x9, 0x13, 0x2, 0x2, 0x36a, 0x369, 0x3, 0x2, 0x2, 0x2, 
    0x36a, 0x36b, 0x3, 0x2, 0x2, 0x2, 0x36b, 0x36d, 0x3, 0x2, 0x2, 0x2, 
    0x36c, 0x36e, 0x5, 0xd2, 0x6a, 0x2, 0x36d, 0x36c, 0x3, 0x2, 0x2, 0x2, 
    0x36d, 0x36e, 0x3, 0x2, 0x2, 0x2, 0x36e, 0x36f, 0x3, 0x2, 0x2, 0x2, 
    0x36f, 0x371, 0x7, 0x46, 0x2, 0x2, 0x370, 0x372, 0x5, 0xe4, 0x73, 0x2, 
    0x371, 0x370, 0x3, 0x2, 0x2, 0x2, 0x371, 0x372, 0x3, 0x2, 0x2, 0x2, 
    0x372, 0x379, 0x3, 0x2, 0x2, 0x2, 0x373, 0x375, 0x7, 0xdf, 0x2, 0x2, 
    0x374, 0x373, 0x3, 0x2, 0x2, 0x2, 0x375, 0x376, 0x3, 0x2, 0x2, 0x2, 
    0x376, 0x374, 0x3, 0x2, 0x2, 0x2, 0x376, 0x377, 0x3, 0x2, 0x2, 0x2, 
    0x377, 0x37a, 0x3, 0x2, 0x2, 0x2, 0x378, 0x37a, 0x7, 0x2, 0x2, 0x3, 
    0x379, 0x374, 0x3, 0x2, 0x2, 0x2, 0x379, 0x378, 0x3, 0x2, 0x2, 0x2, 
    0x37a, 0x5d, 0x3, 0x2, 0x2, 0x2, 0x37b, 0x37d, 0x9, 0x14, 0x2, 0x2, 
    0x37c, 0x37b, 0x3, 0x2, 0x2, 0x2, 0x37c, 0x37d, 0x3, 0x2, 0x2, 0x2, 
    0x37d, 0x37f, 0x3, 0x2, 0x2, 0x2, 0x37e, 0x380, 0x5, 0xd2, 0x6a, 0x2, 
    0x37f, 0x37e, 0x3, 0x2, 0x2, 0x2, 0x37f, 0x380, 0x3, 0x2, 0x2, 0x2, 
    0x380, 0x381, 0x3, 0x2, 0x2, 0x2, 0x381, 0x383, 0x7, 0x47, 0x2, 0x2, 
    0x382, 0x384, 0x5, 0xe4, 0x73, 0x2, 0x383, 0x382, 0x3, 0x2, 0x2, 0x2, 
    0x383, 0x384, 0x3, 0x2, 0x2, 0x2, 0x384, 0x38b, 0x3, 0x2, 0x2, 0x2, 
    0x385, 0x387, 0x7, 0xdf, 0x2, 0x2, 0x386, 0x385, 0x3, 0x2, 0x2, 0x2, 
    0x387, 0x388, 0x3, 0x2, 0x2, 0x2, 0x388, 0x386, 0x3, 0x2, 0x2, 0x2, 
    0x388, 0x389, 0x3, 0x2, 0x2, 0x2, 0x389, 0x38c, 0x3, 0x2, 0x2, 0x2, 
    0x38a, 0x38c, 0x7, 0x2, 0x2, 0x3, 0x38b, 0x386, 0x3, 0x2, 0x2, 0x2, 
    0x38b, 0x38a, 0x3, 0x2, 0x2, 0x2, 0x38c, 0x5f, 0x3, 0x2, 0x2, 0x2, 0x38d, 
    0x38f, 0x9, 0x15, 0x2, 0x2, 0x38e, 0x38d, 0x3, 0x2, 0x2, 0x2, 0x38e, 
    0x38f, 0x3, 0x2, 0x2, 0x2, 0x38f, 0x390, 0x3, 0x2, 0x2, 0x2, 0x390, 
    0x392, 0x7, 0x48, 0x2, 0x2, 0x391, 0x393, 0x5, 0xe4, 0x73, 0x2, 0x392, 
    0x391, 0x3, 0x2, 0x2, 0x2, 0x392, 0x393, 0x3, 0x2, 0x2, 0x2, 0x393, 
    0x39a, 0x3, 0x2, 0x2, 0x2, 0x394, 0x396, 0x7, 0xdf, 0x2, 0x2, 0x395, 
    0x394, 0x3, 0x2, 0x2, 0x2, 0x396, 0x397, 0x3, 0x2, 0x2, 0x2, 0x397, 
    0x395, 0x3, 0x2, 0x2, 0x2, 0x397, 0x398, 0x3, 0x2, 0x2, 0x2, 0x398, 
    0x39b, 0x3, 0x2, 0x2, 0x2, 0x399, 0x39b, 0x7, 0x2, 0x2, 0x3, 0x39a, 
    0x395, 0x3, 0x2, 0x2, 0x2, 0x39a, 0x399, 0x3, 0x2, 0x2, 0x2, 0x39b, 
    0x61, 0x3, 0x2, 0x2, 0x2, 0x39c, 0x39e, 0x9, 0x16, 0x2, 0x2, 0x39d, 
    0x39c, 0x3, 0x2, 0x2, 0x2, 0x39d, 0x39e, 0x3, 0x2, 0x2, 0x2, 0x39e, 
    0x3a0, 0x3, 0x2, 0x2, 0x2, 0x39f, 0x3a1, 0x5, 0xd2, 0x6a, 0x2, 0x3a0, 
    0x39f, 0x3, 0x2, 0x2, 0x2, 0x3a0, 0x3a1, 0x3, 0x2, 0x2, 0x2, 0x3a1, 
    0x3a2, 0x3, 0x2, 0x2, 0x2, 0x3a2, 0x3a4, 0x7, 0x49, 0x2, 0x2, 0x3a3, 
    0x3a5, 0x5, 0xe4, 0x73, 0x2, 0x3a4, 0x3a3, 0x3, 0x2, 0x2, 0x2, 0x3a4, 
    0x3a5, 0x3, 0x2, 0x2, 0x2, 0x3a5, 0x3ac, 0x3, 0x2, 0x2, 0x2, 0x3a6, 
    0x3a8, 0x7, 0xdf, 0x2, 0x2, 0x3a7, 0x3a6, 0x3, 0x2, 0x2, 0x2, 0x3a8, 
    0x3a9, 0x3, 0x2, 0x2, 0x2, 0x3a9, 0x3a7, 0x3, 0x2, 0x2, 0x2, 0x3a9, 
    0x3aa, 0x3, 0x2, 0x2, 0x2, 0x3aa, 0x3ad, 0x3, 0x2, 0x2, 0x2, 0x3ab, 
    0x3ad, 0x7, 0x2, 0x2, 0x3, 0x3ac, 0x3a7, 0x3, 0x2, 0x2, 0x2, 0x3ac, 
    0x3ab, 0x3, 0x2, 0x2, 0x2, 0x3ad, 0x63, 0x3, 0x2, 0x2, 0x2, 0x3ae, 0x3b0, 
    0x9, 0x17, 0x2, 0x2, 0x3af, 0x3ae, 0x3, 0x2, 0x2, 0x2, 0x3af, 0x3b0, 
    0x3, 0x2, 0x2, 0x2, 0x3b0, 0x3b1, 0x3, 0x2, 0x2, 0x2, 0x3b1, 0x3b3, 
    0x7, 0x4a, 0x2, 0x2, 0x3b2, 0x3b4, 0x5, 0xe4, 0x73, 0x2, 0x3b3, 0x3b2, 
    0x3, 0x2, 0x2, 0x2, 0x3b3, 0x3b4, 0x3, 0x2, 0x2, 0x2, 0x3b4, 0x3bb, 
    0x3, 0x2, 0x2, 0x2, 0x3b5, 0x3b7, 0x7, 0xdf, 0x2, 0x2, 0x3b6, 0x3b5, 
    0x3, 0x2, 0x2, 0x2, 0x3b7, 0x3b8, 0x3, 0x2, 0x2, 0x2, 0x3b8, 0x3b6, 
    0x3, 0x2, 0x2, 0x2, 0x3b8, 0x3b9, 0x3, 0x2, 0x2, 0x2, 0x3b9, 0x3bc, 
    0x3, 0x2, 0x2, 0x2, 0x3ba, 0x3bc, 0x7, 0x2, 0x2, 0x3, 0x3bb, 0x3b6, 
    0x3, 0x2, 0x2, 0x2, 0x3bb, 0x3ba, 0x3, 0x2, 0x2, 0x2, 0x3bc, 0x65, 0x3, 
    0x2, 0x2, 0x2, 0x3bd, 0x3bf, 0x9, 0x18, 0x2, 0x2, 0x3be, 0x3bd, 0x3, 
    0x2, 0x2, 0x2, 0x3be, 0x3bf, 0x3, 0x2, 0x2, 0x2, 0x3bf, 0x3c1, 0x3, 
    0x2, 0x2, 0x2, 0x3c0, 0x3c2, 0x5, 0xd2, 0x6a, 0x2, 0x3c1, 0x3c0, 0x3, 
    0x2, 0x2, 0x2, 0x3c1, 0x3c2, 0x3, 0x2, 0x2, 0x2, 0x3c2, 0x3c3, 0x3, 
    0x2, 0x2, 0x2, 0x3c3, 0x3c5, 0x7, 0x4b, 0x2, 0x2, 0x3c4, 0x3c6, 0x5, 
    0xe4, 0x73, 0x2, 0x3c5, 0x3c4, 0x3, 0x2, 0x2, 0x2, 0x3c5, 0x3c6, 0x3, 
    0x2, 0x2, 0x2, 0x3c6, 0x3cd, 0x3, 0x2, 0x2, 0x2, 0x3c7, 0x3c9, 0x7, 
    0xdf, 0x2, 0x2, 0x3c8, 0x3c7, 0x3, 0x2, 0x2, 0x2, 0x3c9, 0x3ca, 0x3, 
    0x2, 0x2, 0x2, 0x3ca, 0x3c8, 0x3, 0x2, 0x2, 0x2, 0x3ca, 0x3cb, 0x3, 
    0x2, 0x2, 0x2, 0x3cb, 0x3ce, 0x3, 0x2, 0x2, 0x2, 0x3cc, 0x3ce, 0x7, 
    0x2, 0x2, 0x3, 0x3cd, 0x3c8, 0x3, 0x2, 0x2, 0x2, 0x3cd, 0x3cc, 0x3, 
    0x2, 0x2, 0x2, 0x3ce, 0x67, 0x3, 0x2, 0x2, 0x2, 0x3cf, 0x3d1, 0x9, 0x19, 
    0x2, 0x2, 0x3d0, 0x3cf, 0x3, 0x2, 0x2, 0x2, 0x3d0, 0x3d1, 0x3, 0x2, 
    0x2, 0x2, 0x3d1, 0x3d3, 0x3, 0x2, 0x2, 0x2, 0x3d2, 0x3d4, 0x5, 0xd2, 
    0x6a, 0x2, 0x3d3, 0x3d2, 0x3, 0x2, 0x2, 0x2, 0x3d3, 0x3d4, 0x3, 0x2, 
    0x2, 0x2, 0x3d4, 0x3d5, 0x3, 0x2, 0x2, 0x2, 0x3d5, 0x3d7, 0x7, 0x4c, 
    0x2, 0x2, 0x3d6, 0x3d8, 0x5, 0xe4, 0x73, 0x2, 0x3d7, 0x3d6, 0x3, 0x2, 
    0x2, 0x2, 0x3d7, 0x3d8, 0x3, 0x2, 0x2, 0x2, 0x3d8, 0x3df, 0x3, 0x2, 
    0x2, 0x2, 0x3d9, 0x3db, 0x7, 0xdf, 0x2, 0x2, 0x3da, 0x3d9, 0x3, 0x2, 
    0x2, 0x2, 0x3db, 0x3dc, 0x3, 0x2, 0x2, 0x2, 0x3dc, 0x3da, 0x3, 0x2, 
    0x2, 0x2, 0x3dc, 0x3dd, 0x3, 0x2, 0x2, 0x2, 0x3dd, 0x3e0, 0x3, 0x2, 
    0x2, 0x2, 0x3de, 0x3e0, 0x7, 0x2, 0x2, 0x3, 0x3df, 0x3da, 0x3, 0x2, 
    0x2, 0x2, 0x3df, 0x3de, 0x3, 0x2, 0x2, 0x2, 0x3e0, 0x69, 0x3, 0x2, 0x2, 
    0x2, 0x3e1, 0x3e3, 0x7, 0x4d, 0x2, 0x2, 0x3e2, 0x3e4, 0x5, 0x6c, 0x37, 
    0x2, 0x3e3, 0x3e2, 0x3, 0x2, 0x2, 0x2, 0x3e3, 0x3e4, 0x3, 0x2, 0x2, 
    0x2, 0x3e4, 0x3e7, 0x3, 0x2, 0x2, 0x2, 0x3e5, 0x3e6, 0x7, 0xda, 0x2, 
    0x2, 0x3e6, 0x3e8, 0x5, 0x6e, 0x38, 0x2, 0x3e7, 0x3e5, 0x3, 0x2, 0x2, 
    0x2, 0x3e7, 0x3e8, 0x3, 0x2, 0x2, 0x2, 0x3e8, 0x3eb, 0x3, 0x2, 0x2, 
    0x2, 0x3e9, 0x3ea, 0x7, 0xda, 0x2, 0x2, 0x3ea, 0x3ec, 0x5, 0x6e, 0x38, 
    0x2, 0x3eb, 0x3e9, 0x3, 0x2, 0x2, 0x2, 0x3eb, 0x3ec, 0x3, 0x2, 0x2, 
    0x2, 0x3ec, 0x3f3, 0x3, 0x2, 0x2, 0x2, 0x3ed, 0x3ef, 0x7, 0xdf, 0x2, 
    0x2, 0x3ee, 0x3ed, 0x3, 0x2, 0x2, 0x2, 0x3ef, 0x3f0, 0x3, 0x2, 0x2, 
    0x2, 0x3f0, 0x3ee, 0x3, 0x2, 0x2, 0x2, 0x3f0, 0x3f1, 0x3, 0x2, 0x2, 
    0x2, 0x3f1, 0x3f4, 0x3, 0x2, 0x2, 0x2, 0x3f2, 0x3f4, 0x7, 0x2, 0x2, 
    0x3, 0x3f3, 0x3ee, 0x3, 0x2, 0x2, 0x2, 0x3f3, 0x3f2, 0x3, 0x2, 0x2, 
    0x2, 0x3f4, 0x6b, 0x3, 0x2, 0x2, 0x2, 0x3f5, 0x3f7, 0x7, 0xc2, 0x2, 
    0x2, 0x3f6, 0x3f8, 0x5, 0xd2, 0x6a, 0x2, 0x3f7, 0x3f6, 0x3, 0x2, 0x2, 
    0x2, 0x3f8, 0x3f9, 0x3, 0x2, 0x2, 0x2, 0x3f9, 0x3f7, 0x3, 0x2, 0x2, 
    0x2, 0x3f9, 0x3fa, 0x3, 0x2, 0x2, 0x2, 0x3fa, 0x3fb, 0x3, 0x2, 0x2, 
    0x2, 0x3fb, 0x3fc, 0x7, 0xc3, 0x2, 0x2, 0x3fc, 0x6d, 0x3, 0x2, 0x2, 
    0x2, 0x3fd, 0x3ff, 0x7, 0xc2, 0x2, 0x2, 0x3fe, 0x400, 0x5, 0xd2, 0x6a, 
    0x2, 0x3ff, 0x3fe, 0x3, 0x2, 0x2, 0x2, 0x400, 0x401, 0x3, 0x2, 0x2, 
    0x2, 0x401, 0x3ff, 0x3, 0x2, 0x2, 0x2, 0x401, 0x402, 0x3, 0x2, 0x2, 
    0x2, 0x402, 0x403, 0x3, 0x2, 0x2, 0x2, 0x403, 0x404, 0x7, 0xc3, 0x2, 
    0x2, 0x404, 0x6f, 0x3, 0x2, 0x2, 0x2, 0x405, 0x407, 0x7, 0xc2, 0x2, 
    0x2, 0x406, 0x408, 0x5, 0xd2, 0x6a, 0x2, 0x407, 0x406, 0x3, 0x2, 0x2, 
    0x2, 0x408, 0x409, 0x3, 0x2, 0x2, 0x2, 0x409, 0x407, 0x3, 0x2, 0x2, 
    0x2, 0x409, 0x40a, 0x3, 0x2, 0x2, 0x2, 0x40a, 0x40b, 0x3, 0x2, 0x2, 
    0x2, 0x40b, 0x40c, 0x7, 0xc3, 0x2, 0x2, 0x40c, 0x71, 0x3, 0x2, 0x2, 
    0x2, 0x40d, 0x40f, 0x5, 0x74, 0x3b, 0x2, 0x40e, 0x410, 0x5, 0x76, 0x3c, 
    0x2, 0x40f, 0x40e, 0x3, 0x2, 0x2, 0x2, 0x410, 0x411, 0x3, 0x2, 0x2, 
    0x2, 0x411, 0x40f, 0x3, 0x2, 0x2, 0x2, 0x411, 0x412, 0x3, 0x2, 0x2, 
    0x2, 0x412, 0x413, 0x3, 0x2, 0x2, 0x2, 0x413, 0x414, 0x5, 0x78, 0x3d, 
    0x2, 0x414, 0x415, 0x5, 0x7a, 0x3e, 0x2, 0x415, 0x73, 0x3, 0x2, 0x2, 
    0x2, 0x416, 0x417, 0x9, 0x1a, 0x2, 0x2, 0x417, 0x41b, 0x7, 0x4e, 0x2, 
    0x2, 0x418, 0x41a, 0x7, 0xdf, 0x2, 0x2, 0x419, 0x418, 0x3, 0x2, 0x2, 
    0x2, 0x41a, 0x41d, 0x3, 0x2, 0x2, 0x2, 0x41b, 0x419, 0x3, 0x2, 0x2, 
    0x2, 0x41b, 0x41c, 0x3, 0x2, 0x2, 0x2, 0x41c, 0x421, 0x3, 0x2, 0x2, 
    0x2, 0x41d, 0x41b, 0x3, 0x2, 0x2, 0x2, 0x41e, 0x420, 0x5, 0xe4, 0x73, 
    0x2, 0x41f, 0x41e, 0x3, 0x2, 0x2, 0x2, 0x420, 0x423, 0x3, 0x2, 0x2, 
    0x2, 0x421, 0x41f, 0x3, 0x2, 0x2, 0x2, 0x421, 0x422, 0x3, 0x2, 0x2, 
    0x2, 0x422, 0x424, 0x3, 0x2, 0x2, 0x2, 0x423, 0x421, 0x3, 0x2, 0x2, 
    0x2, 0x424, 0x42b, 0x7, 0xc6, 0x2, 0x2, 0x425, 0x427, 0x7, 0xdf, 0x2, 
    0x2, 0x426, 0x425, 0x3, 0x2, 0x2, 0x2, 0x427, 0x428, 0x3, 0x2, 0x2, 
    0x2, 0x428, 0x426, 0x3, 0x2, 0x2, 0x2, 0x428, 0x429, 0x3, 0x2, 0x2, 
    0x2, 0x429, 0x42c, 0x3, 0x2, 0x2, 0x2, 0x42a, 0x42c, 0x7, 0x2, 0x2, 
    0x3, 0x42b, 0x426, 0x3, 0x2, 0x2, 0x2, 0x42b, 0x42a, 0x3, 0x2, 0x2, 
    0x2, 0x42c, 0x75, 0x3, 0x2, 0x2, 0x2, 0x42d, 0x42e, 0x5, 0x6, 0x4, 0x2, 
    0x42e, 0x77, 0x3, 0x2, 0x2, 0x2, 0x42f, 0x430, 0x7, 0x13, 0x2, 0x2, 
    0x430, 0x437, 0x5, 0xe4, 0x73, 0x2, 0x431, 0x433, 0x7, 0xdf, 0x2, 0x2, 
    0x432, 0x431, 0x3, 0x2, 0x2, 0x2, 0x433, 0x434, 0x3, 0x2, 0x2, 0x2, 
    0x434, 0x432, 0x3, 0x2, 0x2, 0x2, 0x434, 0x435, 0x3, 0x2, 0x2, 0x2, 
    0x435, 0x438, 0x3, 0x2, 0x2, 0x2, 0x436, 0x438, 0x7, 0x2, 0x2, 0x3, 
    0x437, 0x432, 0x3, 0x2, 0x2, 0x2, 0x437, 0x436, 0x3, 0x2, 0x2, 0x2, 
    0x438, 0x79, 0x3, 0x2, 0x2, 0x2, 0x439, 0x440, 0x7, 0xc7, 0x2, 0x2, 
    0x43a, 0x43c, 0x7, 0xdf, 0x2, 0x2, 0x43b, 0x43a, 0x3, 0x2, 0x2, 0x2, 
    0x43c, 0x43d, 0x3, 0x2, 0x2, 0x2, 0x43d, 0x43b, 0x3, 0x2, 0x2, 0x2, 
    0x43d, 0x43e, 0x3, 0x2, 0x2, 0x2, 0x43e, 0x441, 0x3, 0x2, 0x2, 0x2, 
    0x43f, 0x441, 0x7, 0x2, 0x2, 0x3, 0x440, 0x43b, 0x3, 0x2, 0x2, 0x2, 
    0x440, 0x43f, 0x3, 0x2, 0x2, 0x2, 0x441, 0x7b, 0x3, 0x2, 0x2, 0x2, 0x442, 
    0x444, 0x9, 0x1b, 0x2, 0x2, 0x443, 0x445, 0x5, 0xd2, 0x6a, 0x2, 0x444, 
    0x443, 0x3, 0x2, 0x2, 0x2, 0x444, 0x445, 0x3, 0x2, 0x2, 0x2, 0x445, 
    0x446, 0x3, 0x2, 0x2, 0x2, 0x446, 0x448, 0x7, 0x4f, 0x2, 0x2, 0x447, 
    0x449, 0x5, 0xe4, 0x73, 0x2, 0x448, 0x447, 0x3, 0x2, 0x2, 0x2, 0x448, 
    0x449, 0x3, 0x2, 0x2, 0x2, 0x449, 0x450, 0x3, 0x2, 0x2, 0x2, 0x44a, 
    0x44c, 0x7, 0xdf, 0x2, 0x2, 0x44b, 0x44a, 0x3, 0x2, 0x2, 0x2, 0x44c, 
    0x44d, 0x3, 0x2, 0x2, 0x2, 0x44d, 0x44b, 0x3, 0x2, 0x2, 0x2, 0x44d, 
    0x44e, 0x3, 0x2, 0x2, 0x2, 0x44e, 0x451, 0x3, 0x2, 0x2, 0x2, 0x44f, 
    0x451, 0x7, 0x2, 0x2, 0x3, 0x450, 0x44b, 0x3, 0x2, 0x2, 0x2, 0x450, 
    0x44f, 0x3, 0x2, 0x2, 0x2, 0x451, 0x7d, 0x3, 0x2, 0x2, 0x2, 0x452, 0x453, 
    0x9, 0x1c, 0x2, 0x2, 0x453, 0x455, 0x7, 0x50, 0x2, 0x2, 0x454, 0x456, 
    0x5, 0xe4, 0x73, 0x2, 0x455, 0x454, 0x3, 0x2, 0x2, 0x2, 0x455, 0x456, 
    0x3, 0x2, 0x2, 0x2, 0x456, 0x45d, 0x3, 0x2, 0x2, 0x2, 0x457, 0x459, 
    0x7, 0xdf, 0x2, 0x2, 0x458, 0x457, 0x3, 0x2, 0x2, 0x2, 0x459, 0x45a, 
    0x3, 0x2, 0x2, 0x2, 0x45a, 0x458, 0x3, 0x2, 0x2, 0x2, 0x45a, 0x45b, 
    0x3, 0x2, 0x2, 0x2, 0x45b, 0x45e, 0x3, 0x2, 0x2, 0x2, 0x45c, 0x45e, 
    0x7, 0x2, 0x2, 0x3, 0x45d, 0x458, 0x3, 0x2, 0x2, 0x2, 0x45d, 0x45c, 
    0x3, 0x2, 0x2, 0x2, 0x45e, 0x7f, 0x3, 0x2, 0x2, 0x2, 0x45f, 0x460, 0x7, 
    0x6, 0x2, 0x2, 0x460, 0x467, 0x5, 0xd2, 0x6a, 0x2, 0x461, 0x463, 0x7, 
    0xdf, 0x2, 0x2, 0x462, 0x461, 0x3, 0x2, 0x2, 0x2, 0x463, 0x464, 0x3, 
    0x2, 0x2, 0x2, 0x464, 0x462, 0x3, 0x2, 0x2, 0x2, 0x464, 0x465, 0x3, 
    0x2, 0x2, 0x2, 0x465, 0x468, 0x3, 0x2, 0x2, 0x2, 0x466, 0x468, 0x7, 
    0x2, 0x2, 0x3, 0x467, 0x462, 0x3, 0x2, 0x2, 0x2, 0x467, 0x466, 0x3, 
    0x2, 0x2, 0x2, 0x468, 0x81, 0x3, 0x2, 0x2, 0x2, 0x469, 0x46a, 0x7, 0x12, 
    0x2, 0x2, 0x46a, 0x46b, 0x5, 0x84, 0x43, 0x2, 0x46b, 0x46f, 0x5, 0x86, 
    0x44, 0x2, 0x46c, 0x46e, 0x5, 0xec, 0x77, 0x2, 0x46d, 0x46c, 0x3, 0x2, 
    0x2, 0x2, 0x46e, 0x471, 0x3, 0x2, 0x2, 0x2, 0x46f, 0x46d, 0x3, 0x2, 
    0x2, 0x2, 0x46f, 0x470, 0x3, 0x2, 0x2, 0x2, 0x470, 0x478, 0x3, 0x2, 
    0x2, 0x2, 0x471, 0x46f, 0x3, 0x2, 0x2, 0x2, 0x472, 0x474, 0x7, 0xdf, 
    0x2, 0x2, 0x473, 0x472, 0x3, 0x2, 0x2, 0x2, 0x474, 0x475, 0x3, 0x2, 
    0x2, 0x2, 0x475, 0x473, 0x3, 0x2, 0x2, 0x2, 0x475, 0x476, 0x3, 0x2, 
    0x2, 0x2, 0x476, 0x479, 0x3, 0x2, 0x2, 0x2, 0x477, 0x479, 0x7, 0x2, 
    0x2, 0x3, 0x478, 0x473, 0x3, 0x2, 0x2, 0x2, 0x478, 0x477, 0x3, 0x2, 
    0x2, 0x2, 0x479, 0x83, 0x3, 0x2, 0x2, 0x2, 0x47a, 0x47b, 0x7, 0xda, 
    0x2, 0x2, 0x47b, 0x85, 0x3, 0x2, 0x2, 0x2, 0x47c, 0x47f, 0x7, 0xda, 
    0x2, 0x2, 0x47d, 0x47f, 0x5, 0x102, 0x82, 0x2, 0x47e, 0x47c, 0x3, 0x2, 
    0x2, 0x2, 0x47e, 0x47d, 0x3, 0x2, 0x2, 0x2, 0x47f, 0x87, 0x3, 0x2, 0x2, 
    0x2, 0x480, 0x48c, 0x5, 0x8a, 0x46, 0x2, 0x481, 0x48c, 0x5, 0x8c, 0x47, 
    0x2, 0x482, 0x48c, 0x5, 0x94, 0x4b, 0x2, 0x483, 0x48c, 0x5, 0x96, 0x4c, 
    0x2, 0x484, 0x48c, 0x5, 0x98, 0x4d, 0x2, 0x485, 0x48c, 0x5, 0x9a, 0x4e, 
    0x2, 0x486, 0x48c, 0x5, 0x9c, 0x4f, 0x2, 0x487, 0x48c, 0x5, 0x9e, 0x50, 
    0x2, 0x488, 0x48c, 0x5, 0xa0, 0x51, 0x2, 0x489, 0x48c, 0x5, 0xa2, 0x52, 
    0x2, 0x48a, 0x48c, 0x5, 0xa4, 0x53, 0x2, 0x48b, 0x480, 0x3, 0x2, 0x2, 
    0x2, 0x48b, 0x481, 0x3, 0x2, 0x2, 0x2, 0x48b, 0x482, 0x3, 0x2, 0x2, 
    0x2, 0x48b, 0x483, 0x3, 0x2, 0x2, 0x2, 0x48b, 0x484, 0x3, 0x2, 0x2, 
    0x2, 0x48b, 0x485, 0x3, 0x2, 0x2, 0x2, 0x48b, 0x486, 0x3, 0x2, 0x2, 
    0x2, 0x48b, 0x487, 0x3, 0x2, 0x2, 0x2, 0x48b, 0x488, 0x3, 0x2, 0x2, 
    0x2, 0x48b, 0x489, 0x3, 0x2, 0x2, 0x2, 0x48b, 0x48a, 0x3, 0x2, 0x2, 
    0x2, 0x48c, 0x89, 0x3, 0x2, 0x2, 0x2, 0x48d, 0x48e, 0x7, 0xda, 0x2, 
    0x2, 0x48e, 0x48f, 0x7, 0x15, 0x2, 0x2, 0x48f, 0x496, 0x5, 0xe4, 0x73, 
    0x2, 0x490, 0x492, 0x7, 0xdf, 0x2, 0x2, 0x491, 0x490, 0x3, 0x2, 0x2, 
    0x2, 0x492, 0x493, 0x3, 0x2, 0x2, 0x2, 0x493, 0x491, 0x3, 0x2, 0x2, 
    0x2, 0x493, 0x494, 0x3, 0x2, 0x2, 0x2, 0x494, 0x497, 0x3, 0x2, 0x2, 
    0x2, 0x495, 0x497, 0x7, 0x2, 0x2, 0x3, 0x496, 0x491, 0x3, 0x2, 0x2, 
    0x2, 0x496, 0x495, 0x3, 0x2, 0x2, 0x2, 0x497, 0x4a3, 0x3, 0x2, 0x2, 
    0x2, 0x498, 0x499, 0x7, 0xda, 0x2, 0x2, 0x499, 0x4a0, 0x7, 0x15, 0x2, 
    0x2, 0x49a, 0x49c, 0x7, 0xdf, 0x2, 0x2, 0x49b, 0x49a, 0x3, 0x2, 0x2, 
    0x2, 0x49c, 0x49d, 0x3, 0x2, 0x2, 0x2, 0x49d, 0x49b, 0x3, 0x2, 0x2, 
    0x2, 0x49d, 0x49e, 0x3, 0x2, 0x2, 0x2, 0x49e, 0x4a1, 0x3, 0x2, 0x2, 
    0x2, 0x49f, 0x4a1, 0x7, 0x2, 0x2, 0x3, 0x4a0, 0x49b, 0x3, 0x2, 0x2, 
    0x2, 0x4a0, 0x49f, 0x3, 0x2, 0x2, 0x2, 0x4a1, 0x4a3, 0x3, 0x2, 0x2, 
    0x2, 0x4a2, 0x48d, 0x3, 0x2, 0x2, 0x2, 0x4a2, 0x498, 0x3, 0x2, 0x2, 
    0x2, 0x4a3, 0x8b, 0x3, 0x2, 0x2, 0x2, 0x4a4, 0x4a5, 0x5, 0x8e, 0x48, 
    0x2, 0x4a5, 0x4a7, 0x5, 0xc2, 0x62, 0x2, 0x4a6, 0x4a8, 0x5, 0x90, 0x49, 
    0x2, 0x4a7, 0x4a6, 0x3, 0x2, 0x2, 0x2, 0x4a8, 0x4a9, 0x3, 0x2, 0x2, 
    0x2, 0x4a9, 0x4a7, 0x3, 0x2, 0x2, 0x2, 0x4a9, 0x4aa, 0x3, 0x2, 0x2, 
    0x2, 0x4aa, 0x4ab, 0x3, 0x2, 0x2, 0x2, 0x4ab, 0x4ac, 0x5, 0x92, 0x4a, 
    0x2, 0x4ac, 0x8d, 0x3, 0x2, 0x2, 0x2, 0x4ad, 0x4ae, 0x7, 0xda, 0x2, 
    0x2, 0x4ae, 0x4b2, 0x7, 0x16, 0x2, 0x2, 0x4af, 0x4b1, 0x7, 0xdf, 0x2, 
    0x2, 0x4b0, 0x4af, 0x3, 0x2, 0x2, 0x2, 0x4b1, 0x4b4, 0x3, 0x2, 0x2, 
    0x2, 0x4b2, 0x4b0, 0x3, 0x2, 0x2, 0x2, 0x4b2, 0x4b3, 0x3, 0x2, 0x2, 
    0x2, 0x4b3, 0x4b5, 0x3, 0x2, 0x2, 0x2, 0x4b4, 0x4b2, 0x3, 0x2, 0x2, 
    0x2, 0x4b5, 0x4bc, 0x7, 0xc6, 0x2, 0x2, 0x4b6, 0x4b8, 0x7, 0xdf, 0x2, 
    0x2, 0x4b7, 0x4b6, 0x3, 0x2, 0x2, 0x2, 0x4b8, 0x4b9, 0x3, 0x2, 0x2, 
    0x2, 0x4b9, 0x4b7, 0x3, 0x2, 0x2, 0x2, 0x4b9, 0x4ba, 0x3, 0x2, 0x2, 
    0x2, 0x4ba, 0x4bd, 0x3, 0x2, 0x2, 0x2, 0x4bb, 0x4bd, 0x7, 0x2, 0x2, 
    0x3, 0x4bc, 0x4b7, 0x3, 0x2, 0x2, 0x2, 0x4bc, 0x4bb, 0x3, 0x2, 0x2, 
    0x2, 0x4bd, 0x8f, 0x3, 0x2, 0x2, 0x2, 0x4be, 0x4bf, 0x5, 0x6, 0x4, 0x2, 
    0x4bf, 0x91, 0x3, 0x2, 0x2, 0x2, 0x4c0, 0x4c7, 0x7, 0xc7, 0x2, 0x2, 
    0x4c1, 0x4c3, 0x7, 0xdf, 0x2, 0x2, 0x4c2, 0x4c1, 0x3, 0x2, 0x2, 0x2, 
    0x4c3, 0x4c4, 0x3, 0x2, 0x2, 0x2, 0x4c4, 0x4c2, 0x3, 0x2, 0x2, 0x2, 
    0x4c4, 0x4c5, 0x3, 0x2, 0x2, 0x2, 0x4c5, 0x4c8, 0x3, 0x2, 0x2, 0x2, 
    0x4c6, 0x4c8, 0x7, 0x2, 0x2, 0x3, 0x4c7, 0x4c2, 0x3, 0x2, 0x2, 0x2, 
    0x4c7, 0x4c6, 0x3, 0x2, 0x2, 0x2, 0x4c8, 0x93, 0x3, 0x2, 0x2, 0x2, 0x4c9, 
    0x4ca, 0x7, 0xda, 0x2, 0x2, 0x4ca, 0x4cb, 0x7, 0x1d, 0x2, 0x2, 0x4cb, 
    0x4cc, 0x5, 0xec, 0x77, 0x2, 0x4cc, 0x4d3, 0x5, 0xe4, 0x73, 0x2, 0x4cd, 
    0x4cf, 0x7, 0xdf, 0x2, 0x2, 0x4ce, 0x4cd, 0x3, 0x2, 0x2, 0x2, 0x4cf, 
    0x4d0, 0x3, 0x2, 0x2, 0x2, 0x4d0, 0x4ce, 0x3, 0x2, 0x2, 0x2, 0x4d0, 
    0x4d1, 0x3, 0x2, 0x2, 0x2, 0x4d1, 0x4d4, 0x3, 0x2, 0x2, 0x2, 0x4d2, 
    0x4d4, 0x7, 0x2, 0x2, 0x3, 0x4d3, 0x4ce, 0x3, 0x2, 0x2, 0x2, 0x4d3, 
    0x4d2, 0x3, 0x2, 0x2, 0x2, 0x4d4, 0x4e1, 0x3, 0x2, 0x2, 0x2, 0x4d5, 
    0x4d6, 0x7, 0xda, 0x2, 0x2, 0x4d6, 0x4d7, 0x7, 0x1d, 0x2, 0x2, 0x4d7, 
    0x4de, 0x5, 0xec, 0x77, 0x2, 0x4d8, 0x4da, 0x7, 0xdf, 0x2, 0x2, 0x4d9, 
    0x4d8, 0x3, 0x2, 0x2, 0x2, 0x4da, 0x4db, 0x3, 0x2, 0x2, 0x2, 0x4db, 
    0x4d9, 0x3, 0x2, 0x2, 0x2, 0x4db, 0x4dc, 0x3, 0x2, 0x2, 0x2, 0x4dc, 
    0x4df, 0x3, 0x2, 0x2, 0x2, 0x4dd, 0x4df, 0x7, 0x2, 0x2, 0x3, 0x4de, 
    0x4d9, 0x3, 0x2, 0x2, 0x2, 0x4de, 0x4dd, 0x3, 0x2, 0x2, 0x2, 0x4df, 
    0x4e1, 0x3, 0x2, 0x2, 0x2, 0x4e0, 0x4c9, 0x3, 0x2, 0x2, 0x2, 0x4e0, 
    0x4d5, 0x3, 0x2, 0x2, 0x2, 0x4e1, 0x95, 0x3, 0x2, 0x2, 0x2, 0x4e2, 0x4e3, 
    0x7, 0xda, 0x2, 0x2, 0x4e3, 0x4e4, 0x7, 0x1e, 0x2, 0x2, 0x4e4, 0x4eb, 
    0x5, 0xec, 0x77, 0x2, 0x4e5, 0x4e7, 0x7, 0xdf, 0x2, 0x2, 0x4e6, 0x4e5, 
    0x3, 0x2, 0x2, 0x2, 0x4e7, 0x4e8, 0x3, 0x2, 0x2, 0x2, 0x4e8, 0x4e6, 
    0x3, 0x2, 0x2, 0x2, 0x4e8, 0x4e9, 0x3, 0x2, 0x2, 0x2, 0x4e9, 0x4ec, 
    0x3, 0x2, 0x2, 0x2, 0x4ea, 0x4ec, 0x7, 0x2, 0x2, 0x3, 0x4eb, 0x4e6, 
    0x3, 0x2, 0x2, 0x2, 0x4eb, 0x4ea, 0x3, 0x2, 0x2, 0x2, 0x4ec, 0x97, 0x3, 
    0x2, 0x2, 0x2, 0x4ed, 0x4ee, 0x7, 0x14, 0x2, 0x2, 0x4ee, 0x4ef, 0x7, 
    0xda, 0x2, 0x2, 0x4ef, 0x4f6, 0x5, 0xe4, 0x73, 0x2, 0x4f0, 0x4f2, 0x7, 
    0xdf, 0x2, 0x2, 0x4f1, 0x4f0, 0x3, 0x2, 0x2, 0x2, 0x4f2, 0x4f3, 0x3, 
    0x2, 0x2, 0x2, 0x4f3, 0x4f1, 0x3, 0x2, 0x2, 0x2, 0x4f3, 0x4f4, 0x3, 
    0x2, 0x2, 0x2, 0x4f4, 0x4f7, 0x3, 0x2, 0x2, 0x2, 0x4f5, 0x4f7, 0x7, 
    0x2, 0x2, 0x3, 0x4f6, 0x4f1, 0x3, 0x2, 0x2, 0x2, 0x4f6, 0x4f5, 0x3, 
    0x2, 0x2, 0x2, 0x4f7, 0x503, 0x3, 0x2, 0x2, 0x2, 0x4f8, 0x4f9, 0x7, 
    0x14, 0x2, 0x2, 0x4f9, 0x500, 0x7, 0xda, 0x2, 0x2, 0x4fa, 0x4fc, 0x7, 
    0xdf, 0x2, 0x2, 0x4fb, 0x4fa, 0x3, 0x2, 0x2, 0x2, 0x4fc, 0x4fd, 0x3, 
    0x2, 0x2, 0x2, 0x4fd, 0x4fb, 0x3, 0x2, 0x2, 0x2, 0x4fd, 0x4fe, 0x3, 
    0x2, 0x2, 0x2, 0x4fe, 0x501, 0x3, 0x2, 0x2, 0x2, 0x4ff, 0x501, 0x7, 
    0x2, 0x2, 0x3, 0x500, 0x4fb, 0x3, 0x2, 0x2, 0x2, 0x500, 0x4ff, 0x3, 
    0x2, 0x2, 0x2, 0x501, 0x503, 0x3, 0x2, 0x2, 0x2, 0x502, 0x4ed, 0x3, 
    0x2, 0x2, 0x2, 0x502, 0x4f8, 0x3, 0x2, 0x2, 0x2, 0x503, 0x99, 0x3, 0x2, 
    0x2, 0x2, 0x504, 0x505, 0x7, 0xda, 0x2, 0x2, 0x505, 0x506, 0x7, 0x17, 
    0x2, 0x2, 0x506, 0x50d, 0x5, 0xe4, 0x73, 0x2, 0x507, 0x509, 0x7, 0xdf, 
    0x2, 0x2, 0x508, 0x507, 0x3, 0x2, 0x2, 0x2, 0x509, 0x50a, 0x3, 0x2, 
    0x2, 0x2, 0x50a, 0x508, 0x3, 0x2, 0x2, 0x2, 0x50a, 0x50b, 0x3, 0x2, 
    0x2, 0x2, 0x50b, 0x50e, 0x3, 0x2, 0x2, 0x2, 0x50c, 0x50e, 0x7, 0x2, 
    0x2, 0x3, 0x50d, 0x508, 0x3, 0x2, 0x2, 0x2, 0x50d, 0x50c, 0x3, 0x2, 
    0x2, 0x2, 0x50e, 0x51a, 0x3, 0x2, 0x2, 0x2, 0x50f, 0x510, 0x7, 0xda, 
    0x2, 0x2, 0x510, 0x517, 0x7, 0x17, 0x2, 0x2, 0x511, 0x513, 0x7, 0xdf, 
    0x2, 0x2, 0x512, 0x511, 0x3, 0x2, 0x2, 0x2, 0x513, 0x514, 0x3, 0x2, 
    0x2, 0x2, 0x514, 0x512, 0x3, 0x2, 0x2, 0x2, 0x514, 0x515, 0x3, 0x2, 
    0x2, 0x2, 0x515, 0x518, 0x3, 0x2, 0x2, 0x2, 0x516, 0x518, 0x7, 0x2, 
    0x2, 0x3, 0x517, 0x512, 0x3, 0x2, 0x2, 0x2, 0x517, 0x516, 0x3, 0x2, 
    0x2, 0x2, 0x518, 0x51a, 0x3, 0x2, 0x2, 0x2, 0x519, 0x504, 0x3, 0x2, 
    0x2, 0x2, 0x519, 0x50f, 0x3, 0x2, 0x2, 0x2, 0x51a, 0x9b, 0x3, 0x2, 0x2, 
    0x2, 0x51b, 0x51c, 0x7, 0xda, 0x2, 0x2, 0x51c, 0x51d, 0x7, 0x18, 0x2, 
    0x2, 0x51d, 0x524, 0x5, 0xe4, 0x73, 0x2, 0x51e, 0x520, 0x7, 0xdf, 0x2, 
    0x2, 0x51f, 0x51e, 0x3, 0x2, 0x2, 0x2, 0x520, 0x521, 0x3, 0x2, 0x2, 
    0x2, 0x521, 0x51f, 0x3, 0x2, 0x2, 0x2, 0x521, 0x522, 0x3, 0x2, 0x2, 
    0x2, 0x522, 0x525, 0x3, 0x2, 0x2, 0x2, 0x523, 0x525, 0x7, 0x2, 0x2, 
    0x3, 0x524, 0x51f, 0x3, 0x2, 0x2, 0x2, 0x524, 0x523, 0x3, 0x2, 0x2, 
    0x2, 0x525, 0x531, 0x3, 0x2, 0x2, 0x2, 0x526, 0x527, 0x7, 0xda, 0x2, 
    0x2, 0x527, 0x52e, 0x7, 0x18, 0x2, 0x2, 0x528, 0x52a, 0x7, 0xdf, 0x2, 
    0x2, 0x529, 0x528, 0x3, 0x2, 0x2, 0x2, 0x52a, 0x52b, 0x3, 0x2, 0x2, 
    0x2, 0x52b, 0x529, 0x3, 0x2, 0x2, 0x2, 0x52b, 0x52c, 0x3, 0x2, 0x2, 
    0x2, 0x52c, 0x52f, 0x3, 0x2, 0x2, 0x2, 0x52d, 0x52f, 0x7, 0x2, 0x2, 
    0x3, 0x52e, 0x529, 0x3, 0x2, 0x2, 0x2, 0x52e, 0x52d, 0x3, 0x2, 0x2, 
    0x2, 0x52f, 0x531, 0x3, 0x2, 0x2, 0x2, 0x530, 0x51b, 0x3, 0x2, 0x2, 
    0x2, 0x530, 0x526, 0x3, 0x2, 0x2, 0x2, 0x531, 0x9d, 0x3, 0x2, 0x2, 0x2, 
    0x532, 0x533, 0x7, 0xda, 0x2, 0x2, 0x533, 0x534, 0x7, 0x19, 0x2, 0x2, 
    0x534, 0x53b, 0x5, 0xe4, 0x73, 0x2, 0x535, 0x537, 0x7, 0xdf, 0x2, 0x2, 
    0x536, 0x535, 0x3, 0x2, 0x2, 0x2, 0x537, 0x538, 0x3, 0x2, 0x2, 0x2, 
    0x538, 0x536, 0x3, 0x2, 0x2, 0x2, 0x538, 0x539, 0x3, 0x2, 0x2, 0x2, 
    0x539, 0x53c, 0x3, 0x2, 0x2, 0x2, 0x53a, 0x53c, 0x7, 0x2, 0x2, 0x3, 
    0x53b, 0x536, 0x3, 0x2, 0x2, 0x2, 0x53b, 0x53a, 0x3, 0x2, 0x2, 0x2, 
    0x53c, 0x548, 0x3, 0x2, 0x2, 0x2, 0x53d, 0x53e, 0x7, 0xda, 0x2, 0x2, 
    0x53e, 0x545, 0x7, 0x19, 0x2, 0x2, 0x53f, 0x541, 0x7, 0xdf, 0x2, 0x2, 
    0x540, 0x53f, 0x3, 0x2, 0x2, 0x2, 0x541, 0x542, 0x3, 0x2, 0x2, 0x2, 
    0x542, 0x540, 0x3, 0x2, 0x2, 0x2, 0x542, 0x543, 0x3, 0x2, 0x2, 0x2, 
    0x543, 0x546, 0x3, 0x2, 0x2, 0x2, 0x544, 0x546, 0x7, 0x2, 0x2, 0x3, 
    0x545, 0x540, 0x3, 0x2, 0x2, 0x2, 0x545, 0x544, 0x3, 0x2, 0x2, 0x2, 
    0x546, 0x548, 0x3, 0x2, 0x2, 0x2, 0x547, 0x532, 0x3, 0x2, 0x2, 0x2, 
    0x547, 0x53d, 0x3, 0x2, 0x2, 0x2, 0x548, 0x9f, 0x3, 0x2, 0x2, 0x2, 0x549, 
    0x54a, 0x7, 0xda, 0x2, 0x2, 0x54a, 0x54b, 0x7, 0x1a, 0x2, 0x2, 0x54b, 
    0x552, 0x5, 0xe4, 0x73, 0x2, 0x54c, 0x54e, 0x7, 0xdf, 0x2, 0x2, 0x54d, 
    0x54c, 0x3, 0x2, 0x2, 0x2, 0x54e, 0x54f, 0x3, 0x2, 0x2, 0x2, 0x54f, 
    0x54d, 0x3, 0x2, 0x2, 0x2, 0x54f, 0x550, 0x3, 0x2, 0x2, 0x2, 0x550, 
    0x553, 0x3, 0x2, 0x2, 0x2, 0x551, 0x553, 0x7, 0x2, 0x2, 0x3, 0x552, 
    0x54d, 0x3, 0x2, 0x2, 0x2, 0x552, 0x551, 0x3, 0x2, 0x2, 0x2, 0x553, 
    0x55f, 0x3, 0x2, 0x2, 0x2, 0x554, 0x555, 0x7, 0xda, 0x2, 0x2, 0x555, 
    0x55c, 0x7, 0x1a, 0x2, 0x2, 0x556, 0x558, 0x7, 0xdf, 0x2, 0x2, 0x557, 
    0x556, 0x3, 0x2, 0x2, 0x2, 0x558, 0x559, 0x3, 0x2, 0x2, 0x2, 0x559, 
    0x557, 0x3, 0x2, 0x2, 0x2, 0x559, 0x55a, 0x3, 0x2, 0x2, 0x2, 0x55a, 
    0x55d, 0x3, 0x2, 0x2, 0x2, 0x55b, 0x55d, 0x7, 0x2, 0x2, 0x3, 0x55c, 
    0x557, 0x3, 0x2, 0x2, 0x2, 0x55c, 0x55b, 0x3, 0x2, 0x2, 0x2, 0x55d, 
    0x55f, 0x3, 0x2, 0x2, 0x2, 0x55e, 0x549, 0x3, 0x2, 0x2, 0x2, 0x55e, 
    0x554, 0x3, 0x2, 0x2, 0x2, 0x55f, 0xa1, 0x3, 0x2, 0x2, 0x2, 0x560, 0x562, 
    0x7, 0x1b, 0x2, 0x2, 0x561, 0x563, 0x5, 0xf0, 0x79, 0x2, 0x562, 0x561, 
    0x3, 0x2, 0x2, 0x2, 0x562, 0x563, 0x3, 0x2, 0x2, 0x2, 0x563, 0x564, 
    0x3, 0x2, 0x2, 0x2, 0x564, 0x565, 0x7, 0xab, 0x2, 0x2, 0x565, 0x56c, 
    0x5, 0xde, 0x70, 0x2, 0x566, 0x568, 0x7, 0xdf, 0x2, 0x2, 0x567, 0x566, 
    0x3, 0x2, 0x2, 0x2, 0x568, 0x569, 0x3, 0x2, 0x2, 0x2, 0x569, 0x567, 
    0x3, 0x2, 0x2, 0x2, 0x569, 0x56a, 0x3, 0x2, 0x2, 0x2, 0x56a, 0x56d, 
    0x3, 0x2, 0x2, 0x2, 0x56b, 0x56d, 0x7, 0x2, 0x2, 0x3, 0x56c, 0x567, 
    0x3, 0x2, 0x2, 0x2, 0x56c, 0x56b, 0x3, 0x2, 0x2, 0x2, 0x56d, 0xa3, 0x3, 
    0x2, 0x2, 0x2, 0x56e, 0x56f, 0x7, 0x1c, 0x2, 0x2, 0x56f, 0x576, 0x5, 
    0xe4, 0x73, 0x2, 0x570, 0x572, 0x7, 0xdf, 0x2, 0x2, 0x571, 0x570, 0x3, 
    0x2, 0x2, 0x2, 0x572, 0x573, 0x3, 0x2, 0x2, 0x2, 0x573, 0x571, 0x3, 
    0x2, 0x2, 0x2, 0x573, 0x574, 0x3, 0x2, 0x2, 0x2, 0x574, 0x577, 0x3, 
    0x2, 0x2, 0x2, 0x575, 0x577, 0x7, 0x2, 0x2, 0x3, 0x576, 0x571, 0x3, 
    0x2, 0x2, 0x2, 0x576, 0x575, 0x3, 0x2, 0x2, 0x2, 0x577, 0x582, 0x3, 
    0x2, 0x2, 0x2, 0x578, 0x57f, 0x7, 0x1c, 0x2, 0x2, 0x579, 0x57b, 0x7, 
    0xdf, 0x2, 0x2, 0x57a, 0x579, 0x3, 0x2, 0x2, 0x2, 0x57b, 0x57c, 0x3, 
    0x2, 0x2, 0x2, 0x57c, 0x57a, 0x3, 0x2, 0x2, 0x2, 0x57c, 0x57d, 0x3, 
    0x2, 0x2, 0x2, 0x57d, 0x580, 0x3, 0x2, 0x2, 0x2, 0x57e, 0x580, 0x7, 
    0x2, 0x2, 0x3, 0x57f, 0x57a, 0x3, 0x2, 0x2, 0x2, 0x57f, 0x57e, 0x3, 
    0x2, 0x2, 0x2, 0x580, 0x582, 0x3, 0x2, 0x2, 0x2, 0x581, 0x56e, 0x3, 
    0x2, 0x2, 0x2, 0x581, 0x578, 0x3, 0x2, 0x2, 0x2, 0x582, 0xa5, 0x3, 0x2, 
    0x2, 0x2, 0x583, 0x585, 0x5, 0xa8, 0x55, 0x2, 0x584, 0x586, 0x5, 0xaa, 
    0x56, 0x2, 0x585, 0x584, 0x3, 0x2, 0x2, 0x2, 0x586, 0x587, 0x3, 0x2, 
    0x2, 0x2, 0x587, 0x585, 0x3, 0x2, 0x2, 0x2, 0x587, 0x588, 0x3, 0x2, 
    0x2, 0x2, 0x588, 0x589, 0x3, 0x2, 0x2, 0x2, 0x589, 0x58a, 0x5, 0xac, 
    0x57, 0x2, 0x58a, 0xa7, 0x3, 0x2, 0x2, 0x2, 0x58b, 0x58f, 0x7, 0x2f, 
    0x2, 0x2, 0x58c, 0x58e, 0x7, 0xdf, 0x2, 0x2, 0x58d, 0x58c, 0x3, 0x2, 
    0x2, 0x2, 0x58e, 0x591, 0x3, 0x2, 0x2, 0x2, 0x58f, 0x58d, 0x3, 0x2, 
    0x2, 0x2, 0x58f, 0x590, 0x3, 0x2, 0x2, 0x2, 0x590, 0x592, 0x3, 0x2, 
    0x2, 0x2, 0x591, 0x58f, 0x3, 0x2, 0x2, 0x2, 0x592, 0x596, 0x7, 0xc6, 
    0x2, 0x2, 0x593, 0x595, 0x7, 0xdf, 0x2, 0x2, 0x594, 0x593, 0x3, 0x2, 
    0x2, 0x2, 0x595, 0x598, 0x3, 0x2, 0x2, 0x2, 0x596, 0x594, 0x3, 0x2, 
    0x2, 0x2, 0x596, 0x597, 0x3, 0x2, 0x2, 0x2, 0x597, 0xa9, 0x3, 0x2, 0x2, 
    0x2, 0x598, 0x596, 0x3, 0x2, 0x2, 0x2, 0x599, 0x59f, 0x5, 0xae, 0x58, 
    0x2, 0x59a, 0x59f, 0x5, 0xb0, 0x59, 0x2, 0x59b, 0x59f, 0x5, 0xb6, 0x5c, 
    0x2, 0x59c, 0x59f, 0x5, 0xb2, 0x5a, 0x2, 0x59d, 0x59f, 0x5, 0xb4, 0x5b, 
    0x2, 0x59e, 0x599, 0x3, 0x2, 0x2, 0x2, 0x59e, 0x59a, 0x3, 0x2, 0x2, 
    0x2, 0x59e, 0x59b, 0x3, 0x2, 0x2, 0x2, 0x59e, 0x59c, 0x3, 0x2, 0x2, 
    0x2, 0x59e, 0x59d, 0x3, 0x2, 0x2, 0x2, 0x59f, 0xab, 0x3, 0x2, 0x2, 0x2, 
    0x5a0, 0x5a7, 0x7, 0xc7, 0x2, 0x2, 0x5a1, 0x5a3, 0x7, 0xdf, 0x2, 0x2, 
    0x5a2, 0x5a1, 0x3, 0x2, 0x2, 0x2, 0x5a3, 0x5a4, 0x3, 0x2, 0x2, 0x2, 
    0x5a4, 0x5a2, 0x3, 0x2, 0x2, 0x2, 0x5a4, 0x5a5, 0x3, 0x2, 0x2, 0x2, 
    0x5a5, 0x5a8, 0x3, 0x2, 0x2, 0x2, 0x5a6, 0x5a8, 0x7, 0x2, 0x2, 0x3, 
    0x5a7, 0x5a2, 0x3, 0x2, 0x2, 0x2, 0x5a7, 0x5a6, 0x3, 0x2, 0x2, 0x2, 
    0x5a8, 0xad, 0x3, 0x2, 0x2, 0x2, 0x5a9, 0x5ad, 0x7, 0x30, 0x2, 0x2, 
    0x5aa, 0x5ac, 0x7, 0xdf, 0x2, 0x2, 0x5ab, 0x5aa, 0x3, 0x2, 0x2, 0x2, 
    0x5ac, 0x5af, 0x3, 0x2, 0x2, 0x2, 0x5ad, 0x5ab, 0x3, 0x2, 0x2, 0x2, 
    0x5ad, 0x5ae, 0x3, 0x2, 0x2, 0x2, 0x5ae, 0x5b0, 0x3, 0x2, 0x2, 0x2, 
    0x5af, 0x5ad, 0x3, 0x2, 0x2, 0x2, 0x5b0, 0x5b4, 0x7, 0xc6, 0x2, 0x2, 
    0x5b1, 0x5b3, 0x7, 0xdf, 0x2, 0x2, 0x5b2, 0x5b1, 0x3, 0x2, 0x2, 0x2, 
    0x5b3, 0x5b6, 0x3, 0x2, 0x2, 0x2, 0x5b4, 0x5b2, 0x3, 0x2, 0x2, 0x2, 
    0x5b4, 0x5b5, 0x3, 0x2, 0x2, 0x2, 0x5b5, 0x5b8, 0x3, 0x2, 0x2, 0x2, 
    0x5b6, 0x5b4, 0x3, 0x2, 0x2, 0x2, 0x5b7, 0x5b9, 0x5, 0xaa, 0x56, 0x2, 
    0x5b8, 0x5b7, 0x3, 0x2, 0x2, 0x2, 0x5b9, 0x5ba, 0x3, 0x2, 0x2, 0x2, 
    0x5ba, 0x5b8, 0x3, 0x2, 0x2, 0x2, 0x5ba, 0x5bb, 0x3, 0x2, 0x2, 0x2, 
    0x5bb, 0x5bc, 0x3, 0x2, 0x2, 0x2, 0x5bc, 0x5c3, 0x7, 0xc7, 0x2, 0x2, 
    0x5bd, 0x5bf, 0x7, 0xdf, 0x2, 0x2, 0x5be, 0x5bd, 0x3, 0x2, 0x2, 0x2, 
    0x5bf, 0x5c0, 0x3, 0x2, 0x2, 0x2, 0x5c0, 0x5be, 0x3, 0x2, 0x2, 0x2, 
    0x5c0, 0x5c1, 0x3, 0x2, 0x2, 0x2, 0x5c1, 0x5c4, 0x3, 0x2, 0x2, 0x2, 
    0x5c2, 0x5c4, 0x7, 0x2, 0x2, 0x3, 0x5c3, 0x5be, 0x3, 0x2, 0x2, 0x2, 
    0x5c3, 0x5c2, 0x3, 0x2, 0x2, 0x2, 0x5c4, 0xaf, 0x3, 0x2, 0x2, 0x2, 0x5c5, 
    0x5c9, 0x7, 0x33, 0x2, 0x2, 0x5c6, 0x5c8, 0x7, 0xdf, 0x2, 0x2, 0x5c7, 
    0x5c6, 0x3, 0x2, 0x2, 0x2, 0x5c8, 0x5cb, 0x3, 0x2, 0x2, 0x2, 0x5c9, 
    0x5c7, 0x3, 0x2, 0x2, 0x2, 0x5c9, 0x5ca, 0x3, 0x2, 0x2, 0x2, 0x5ca, 
    0x5cc, 0x3, 0x2, 0x2, 0x2, 0x5cb, 0x5c9, 0x3, 0x2, 0x2, 0x2, 0x5cc, 
    0x5d0, 0x7, 0xc6, 0x2, 0x2, 0x5cd, 0x5cf, 0x7, 0xdf, 0x2, 0x2, 0x5ce, 
    0x5cd, 0x3, 0x2, 0x2, 0x2, 0x5cf, 0x5d2, 0x3, 0x2, 0x2, 0x2, 0x5d0, 
    0x5ce, 0x3, 0x2, 0x2, 0x2, 0x5d0, 0x5d1, 0x3, 0x2, 0x2, 0x2, 0x5d1, 
    0x5d4, 0x3, 0x2, 0x2, 0x2, 0x5d2, 0x5d0, 0x3, 0x2, 0x2, 0x2, 0x5d3, 
    0x5d5, 0x5, 0xaa, 0x56, 0x2, 0x5d4, 0x5d3, 0x3, 0x2, 0x2, 0x2, 0x5d5, 
    0x5d6, 0x3, 0x2, 0x2, 0x2, 0x5d6, 0x5d4, 0x3, 0x2, 0x2, 0x2, 0x5d6, 
    0x5d7, 0x3, 0x2, 0x2, 0x2, 0x5d7, 0x5d8, 0x3, 0x2, 0x2, 0x2, 0x5d8, 
    0x5df, 0x7, 0xc7, 0x2, 0x2, 0x5d9, 0x5db, 0x7, 0xdf, 0x2, 0x2, 0x5da, 
    0x5d9, 0x3, 0x2, 0x2, 0x2, 0x5db, 0x5dc, 0x3, 0x2, 0x2, 0x2, 0x5dc, 
    0x5da, 0x3, 0x2, 0x2, 0x2, 0x5dc, 0x5dd, 0x3, 0x2, 0x2, 0x2, 0x5dd, 
    0x5e0, 0x3, 0x2, 0x2, 0x2, 0x5de, 0x5e0, 0x7, 0x2, 0x2, 0x3, 0x5df, 
    0x5da, 0x3, 0x2, 0x2, 0x2, 0x5df, 0x5de, 0x3, 0x2, 0x2, 0x2, 0x5e0, 
    0xb1, 0x3, 0x2, 0x2, 0x2, 0x5e1, 0x5e2, 0x7, 0x31, 0x2, 0x2, 0x5e2, 
    0x5e3, 0x7, 0xda, 0x2, 0x2, 0x5e3, 0x5e4, 0x7, 0xab, 0x2, 0x2, 0x5e4, 
    0x5e6, 0x7, 0xc4, 0x2, 0x2, 0x5e5, 0x5e7, 0x5, 0xee, 0x78, 0x2, 0x5e6, 
    0x5e5, 0x3, 0x2, 0x2, 0x2, 0x5e7, 0x5e8, 0x3, 0x2, 0x2, 0x2, 0x5e8, 
    0x5e6, 0x3, 0x2, 0x2, 0x2, 0x5e8, 0x5e9, 0x3, 0x2, 0x2, 0x2, 0x5e9, 
    0x5ea, 0x3, 0x2, 0x2, 0x2, 0x5ea, 0x5f1, 0x7, 0xc5, 0x2, 0x2, 0x5eb, 
    0x5ed, 0x7, 0xdf, 0x2, 0x2, 0x5ec, 0x5eb, 0x3, 0x2, 0x2, 0x2, 0x5ed, 
    0x5ee, 0x3, 0x2, 0x2, 0x2, 0x5ee, 0x5ec, 0x3, 0x2, 0x2, 0x2, 0x5ee, 
    0x5ef, 0x3, 0x2, 0x2, 0x2, 0x5ef, 0x5f2, 0x3, 0x2, 0x2, 0x2, 0x5f0, 
    0x5f2, 0x7, 0x2, 0x2, 0x3, 0x5f1, 0x5ec, 0x3, 0x2, 0x2, 0x2, 0x5f1, 
    0x5f0, 0x3, 0x2, 0x2, 0x2, 0x5f2, 0x60c, 0x3, 0x2, 0x2, 0x2, 0x5f3, 
    0x5fe, 0x7, 0x31, 0x2, 0x2, 0x5f4, 0x5f5, 0x7, 0xda, 0x2, 0x2, 0x5f5, 
    0x5f6, 0x7, 0xab, 0x2, 0x2, 0x5f6, 0x5f8, 0x7, 0xc4, 0x2, 0x2, 0x5f7, 
    0x5f9, 0x5, 0xee, 0x78, 0x2, 0x5f8, 0x5f7, 0x3, 0x2, 0x2, 0x2, 0x5f9, 
    0x5fa, 0x3, 0x2, 0x2, 0x2, 0x5fa, 0x5f8, 0x3, 0x2, 0x2, 0x2, 0x5fa, 
    0x5fb, 0x3, 0x2, 0x2, 0x2, 0x5fb, 0x5fc, 0x3, 0x2, 0x2, 0x2, 0x5fc, 
    0x5fd, 0x7, 0xc5, 0x2, 0x2, 0x5fd, 0x5ff, 0x3, 0x2, 0x2, 0x2, 0x5fe, 
    0x5f4, 0x3, 0x2, 0x2, 0x2, 0x5ff, 0x600, 0x3, 0x2, 0x2, 0x2, 0x600, 
    0x5fe, 0x3, 0x2, 0x2, 0x2, 0x600, 0x601, 0x3, 0x2, 0x2, 0x2, 0x601, 
    0x602, 0x3, 0x2, 0x2, 0x2, 0x602, 0x609, 0x5, 0xec, 0x77, 0x2, 0x603, 
    0x605, 0x7, 0xdf, 0x2, 0x2, 0x604, 0x603, 0x3, 0x2, 0x2, 0x2, 0x605, 
    0x606, 0x3, 0x2, 0x2, 0x2, 0x606, 0x604, 0x3, 0x2, 0x2, 0x2, 0x606, 
    0x607, 0x3, 0x2, 0x2, 0x2, 0x607, 0x60a, 0x3, 0x2, 0x2, 0x2, 0x608, 
    0x60a, 0x7, 0x2, 0x2, 0x3, 0x609, 0x604, 0x3, 0x2, 0x2, 0x2, 0x609, 
    0x608, 0x3, 0x2, 0x2, 0x2, 0x60a, 0x60c, 0x3, 0x2, 0x2, 0x2, 0x60b, 
    0x5e1, 0x3, 0x2, 0x2, 0x2, 0x60b, 0x5f3, 0x3, 0x2, 0x2, 0x2, 0x60c, 
    0xb3, 0x3, 0x2, 0x2, 0x2, 0x60d, 0x60e, 0x7, 0x32, 0x2, 0x2, 0x60e, 
    0x615, 0x5, 0xec, 0x77, 0x2, 0x60f, 0x611, 0x7, 0xdf, 0x2, 0x2, 0x610, 
    0x60f, 0x3, 0x2, 0x2, 0x2, 0x611, 0x612, 0x3, 0x2, 0x2, 0x2, 0x612, 
    0x610, 0x3, 0x2, 0x2, 0x2, 0x612, 0x613, 0x3, 0x2, 0x2, 0x2, 0x613, 
    0x616, 0x3, 0x2, 0x2, 0x2, 0x614, 0x616, 0x7, 0x2, 0x2, 0x3, 0x615, 
    0x610, 0x3, 0x2, 0x2, 0x2, 0x615, 0x614, 0x3, 0x2, 0x2, 0x2, 0x616, 
    0xb5, 0x3, 0x2, 0x2, 0x2, 0x617, 0x618, 0x7, 0x34, 0x2, 0x2, 0x618, 
    0x619, 0x7, 0xda, 0x2, 0x2, 0x619, 0x620, 0x5, 0xe4, 0x73, 0x2, 0x61a, 
    0x61c, 0x7, 0xdf, 0x2, 0x2, 0x61b, 0x61a, 0x3, 0x2, 0x2, 0x2, 0x61c, 
    0x61d, 0x3, 0x2, 0x2, 0x2, 0x61d, 0x61b, 0x3, 0x2, 0x2, 0x2, 0x61d, 
    0x61e, 0x3, 0x2, 0x2, 0x2, 0x61e, 0x621, 0x3, 0x2, 0x2, 0x2, 0x61f, 
    0x621, 0x7, 0x2, 0x2, 0x3, 0x620, 0x61b, 0x3, 0x2, 0x2, 0x2, 0x620, 
    0x61f, 0x3, 0x2, 0x2, 0x2, 0x621, 0x62d, 0x3, 0x2, 0x2, 0x2, 0x622, 
    0x623, 0x7, 0x34, 0x2, 0x2, 0x623, 0x62a, 0x7, 0xda, 0x2, 0x2, 0x624, 
    0x626, 0x7, 0xdf, 0x2, 0x2, 0x625, 0x624, 0x3, 0x2, 0x2, 0x2, 0x626, 
    0x627, 0x3, 0x2, 0x2, 0x2, 0x627, 0x625, 0x3, 0x2, 0x2, 0x2, 0x627, 
    0x628, 0x3, 0x2, 0x2, 0x2, 0x628, 0x62b, 0x3, 0x2, 0x2, 0x2, 0x629, 
    0x62b, 0x7, 0x2, 0x2, 0x3, 0x62a, 0x625, 0x3, 0x2, 0x2, 0x2, 0x62a, 
    0x629, 0x3, 0x2, 0x2, 0x2, 0x62b, 0x62d, 0x3, 0x2, 0x2, 0x2, 0x62c, 
    0x617, 0x3, 0x2, 0x2, 0x2, 0x62c, 0x622, 0x3, 0x2, 0x2, 0x2, 0x62d, 
    0xb7, 0x3, 0x2, 0x2, 0x2, 0x62e, 0x630, 0x5, 0xba, 0x5e, 0x2, 0x62f, 
    0x631, 0x5, 0xbc, 0x5f, 0x2, 0x630, 0x62f, 0x3, 0x2, 0x2, 0x2, 0x631, 
    0x632, 0x3, 0x2, 0x2, 0x2, 0x632, 0x630, 0x3, 0x2, 0x2, 0x2, 0x632, 
    0x633, 0x3, 0x2, 0x2, 0x2, 0x633, 0x634, 0x3, 0x2, 0x2, 0x2, 0x634, 
    0x635, 0x5, 0xbe, 0x60, 0x2, 0x635, 0xb9, 0x3, 0x2, 0x2, 0x2, 0x636, 
    0x637, 0x7, 0xda, 0x2, 0x2, 0x637, 0x639, 0x7, 0x35, 0x2, 0x2, 0x638, 
    0x63a, 0x5, 0xe4, 0x73, 0x2, 0x639, 0x638, 0x3, 0x2, 0x2, 0x2, 0x639, 
    0x63a, 0x3, 0x2, 0x2, 0x2, 0x63a, 0x63e, 0x3, 0x2, 0x2, 0x2, 0x63b, 
    0x63d, 0x7, 0xdf, 0x2, 0x2, 0x63c, 0x63b, 0x3, 0x2, 0x2, 0x2, 0x63d, 
    0x640, 0x3, 0x2, 0x2, 0x2, 0x63e, 0x63c, 0x3, 0x2, 0x2, 0x2, 0x63e, 
    0x63f, 0x3, 0x2, 0x2, 0x2, 0x63f, 0x641, 0x3, 0x2, 0x2, 0x2, 0x640, 
    0x63e, 0x3, 0x2, 0x2, 0x2, 0x641, 0x645, 0x7, 0xc6, 0x2, 0x2, 0x642, 
    0x644, 0x7, 0xdf, 0x2, 0x2, 0x643, 0x642, 0x3, 0x2, 0x2, 0x2, 0x644, 
    0x647, 0x3, 0x2, 0x2, 0x2, 0x645, 0x643, 0x3, 0x2, 0x2, 0x2, 0x645, 
    0x646, 0x3, 0x2, 0x2, 0x2, 0x646, 0xbb, 0x3, 0x2, 0x2, 0x2, 0x647, 0x645, 
    0x3, 0x2, 0x2, 0x2, 0x648, 0x64b, 0x5, 0xc0, 0x61, 0x2, 0x649, 0x64b, 
    0x5, 0x6, 0x4, 0x2, 0x64a, 0x648, 0x3, 0x2, 0x2, 0x2, 0x64a, 0x649, 
    0x3, 0x2, 0x2, 0x2, 0x64b, 0xbd, 0x3, 0x2, 0x2, 0x2, 0x64c, 0x653, 0x7, 
    0xc7, 0x2, 0x2, 0x64d, 0x64f, 0x7, 0xdf, 0x2, 0x2, 0x64e, 0x64d, 0x3, 
    0x2, 0x2, 0x2, 0x64f, 0x650, 0x3, 0x2, 0x2, 0x2, 0x650, 0x64e, 0x3, 
    0x2, 0x2, 0x2, 0x650, 0x651, 0x3, 0x2, 0x2, 0x2, 0x651, 0x654, 0x3, 
    0x2, 0x2, 0x2, 0x652, 0x654, 0x7, 0x2, 0x2, 0x3, 0x653, 0x64e, 0x3, 
    0x2, 0x2, 0x2, 0x653, 0x652, 0x3, 0x2, 0x2, 0x2, 0x654, 0xbf, 0x3, 0x2, 
    0x2, 0x2, 0x655, 0x656, 0x7, 0xda, 0x2, 0x2, 0x656, 0x65d, 0x5, 0xe4, 
    0x73, 0x2, 0x657, 0x659, 0x7, 0xdf, 0x2, 0x2, 0x658, 0x657, 0x3, 0x2, 
    0x2, 0x2, 0x659, 0x65a, 0x3, 0x2, 0x2, 0x2, 0x65a, 0x658, 0x3, 0x2, 
    0x2, 0x2, 0x65a, 0x65b, 0x3, 0x2, 0x2, 0x2, 0x65b, 0x65e, 0x3, 0x2, 
    0x2, 0x2, 0x65c, 0x65e, 0x7, 0x2, 0x2, 0x3, 0x65d, 0x658, 0x3, 0x2, 
    0x2, 0x2, 0x65d, 0x65c, 0x3, 0x2, 0x2, 0x2, 0x65e, 0xc1, 0x3, 0x2, 0x2, 
    0x2, 0x65f, 0x660, 0x7, 0x2a, 0x2, 0x2, 0x660, 0x662, 0x7, 0xc2, 0x2, 
    0x2, 0x661, 0x663, 0x5, 0xe6, 0x74, 0x2, 0x662, 0x661, 0x3, 0x2, 0x2, 
    0x2, 0x663, 0x664, 0x3, 0x2, 0x2, 0x2, 0x664, 0x662, 0x3, 0x2, 0x2, 
    0x2, 0x664, 0x665, 0x3, 0x2, 0x2, 0x2, 0x665, 0x666, 0x3, 0x2, 0x2, 
    0x2, 0x666, 0x66d, 0x7, 0xc3, 0x2, 0x2, 0x667, 0x669, 0x7, 0xdf, 0x2, 
    0x2, 0x668, 0x667, 0x3, 0x2, 0x2, 0x2, 0x669, 0x66a, 0x3, 0x2, 0x2, 
    0x2, 0x66a, 0x668, 0x3, 0x2, 0x2, 0x2, 0x66a, 0x66b, 0x3, 0x2, 0x2, 
    0x2, 0x66b, 0x66e, 0x3, 0x2, 0x2, 0x2, 0x66c, 0x66e, 0x7, 0x2, 0x2, 
    0x3, 0x66d, 0x668, 0x3, 0x2, 0x2, 0x2, 0x66d, 0x66c, 0x3, 0x2, 0x2, 
    0x2, 0x66e, 0x67e, 0x3, 0x2, 0x2, 0x2, 0x66f, 0x671, 0x7, 0x2a, 0x2, 
    0x2, 0x670, 0x672, 0x5, 0xe6, 0x74, 0x2, 0x671, 0x670, 0x3, 0x2, 0x2, 
    0x2, 0x672, 0x673, 0x3, 0x2, 0x2, 0x2, 0x673, 0x671, 0x3, 0x2, 0x2, 
    0x2, 0x673, 0x674, 0x3, 0x2, 0x2, 0x2, 0x674, 0x67b, 0x3, 0x2, 0x2, 
    0x2, 0x675, 0x677, 0x7, 0xdf, 0x2, 0x2, 0x676, 0x675, 0x3, 0x2, 0x2, 
    0x2, 0x677, 0x678, 0x3, 0x2, 0x2, 0x2, 0x678, 0x676, 0x3, 0x2, 0x2, 
    0x2, 0x678, 0x679, 0x3, 0x2, 0x2, 0x2, 0x679, 0x67c, 0x3, 0x2, 0x2, 
    0x2, 0x67a, 0x67c, 0x7, 0x2, 0x2, 0x3, 0x67b, 0x676, 0x3, 0x2, 0x2, 
    0x2, 0x67b, 0x67a, 0x3, 0x2, 0x2, 0x2, 0x67c, 0x67e, 0x3, 0x2, 0x2, 
    0x2, 0x67d, 0x65f, 0x3, 0x2, 0x2, 0x2, 0x67d, 0x66f, 0x3, 0x2, 0x2, 
    0x2, 0x67e, 0xc3, 0x3, 0x2, 0x2, 0x2, 0x67f, 0x680, 0x5, 0xc6, 0x64, 
    0x2, 0x680, 0x684, 0x5, 0xc8, 0x65, 0x2, 0x681, 0x683, 0x5, 0xce, 0x68, 
    0x2, 0x682, 0x681, 0x3, 0x2, 0x2, 0x2, 0x683, 0x686, 0x3, 0x2, 0x2, 
    0x2, 0x684, 0x682, 0x3, 0x2, 0x2, 0x2, 0x684, 0x685, 0x3, 0x2, 0x2, 
    0x2, 0x685, 0x68d, 0x3, 0x2, 0x2, 0x2, 0x686, 0x684, 0x3, 0x2, 0x2, 
    0x2, 0x687, 0x689, 0x7, 0xdf, 0x2, 0x2, 0x688, 0x687, 0x3, 0x2, 0x2, 
    0x2, 0x689, 0x68a, 0x3, 0x2, 0x2, 0x2, 0x68a, 0x688, 0x3, 0x2, 0x2, 
    0x2, 0x68a, 0x68b, 0x3, 0x2, 0x2, 0x2, 0x68b, 0x68e, 0x3, 0x2, 0x2, 
    0x2, 0x68c, 0x68e, 0x7, 0x2, 0x2, 0x3, 0x68d, 0x688, 0x3, 0x2, 0x2, 
    0x2, 0x68d, 0x68c, 0x3, 0x2, 0x2, 0x2, 0x68e, 0xc5, 0x3, 0x2, 0x2, 0x2, 
    0x68f, 0x690, 0x7, 0xda, 0x2, 0x2, 0x690, 0xc7, 0x3, 0x2, 0x2, 0x2, 
    0x691, 0x695, 0x7, 0xc2, 0x2, 0x2, 0x692, 0x694, 0x5, 0xd4, 0x6b, 0x2, 
    0x693, 0x692, 0x3, 0x2, 0x2, 0x2, 0x694, 0x697, 0x3, 0x2, 0x2, 0x2, 
    0x695, 0x693, 0x3, 0x2, 0x2, 0x2, 0x695, 0x696, 0x3, 0x2, 0x2, 0x2, 
    0x696, 0x698, 0x3, 0x2, 0x2, 0x2, 0x697, 0x695, 0x3, 0x2, 0x2, 0x2, 
    0x698, 0x69a, 0x7, 0xc3, 0x2, 0x2, 0x699, 0x69b, 0x5, 0xcc, 0x67, 0x2, 
    0x69a, 0x699, 0x3, 0x2, 0x2, 0x2, 0x69a, 0x69b, 0x3, 0x2, 0x2, 0x2, 
    0x69b, 0x6a2, 0x3, 0x2, 0x2, 0x2, 0x69c, 0x69e, 0x5, 0xca, 0x66, 0x2, 
    0x69d, 0x69c, 0x3, 0x2, 0x2, 0x2, 0x69e, 0x69f, 0x3, 0x2, 0x2, 0x2, 
    0x69f, 0x69d, 0x3, 0x2, 0x2, 0x2, 0x69f, 0x6a0, 0x3, 0x2, 0x2, 0x2, 
    0x6a0, 0x6a2, 0x3, 0x2, 0x2, 0x2, 0x6a1, 0x691, 0x3, 0x2, 0x2, 0x2, 
    0x6a1, 0x69d, 0x3, 0x2, 0x2, 0x2, 0x6a2, 0xc9, 0x3, 0x2, 0x2, 0x2, 0x6a3, 
    0x6a6, 0x5, 0xdc, 0x6f, 0x2, 0x6a4, 0x6a6, 0x5, 0x102, 0x82, 0x2, 0x6a5, 
    0x6a3, 0x3, 0x2, 0x2, 0x2, 0x6a5, 0x6a4, 0x3, 0x2, 0x2, 0x2, 0x6a6, 
    0xcb, 0x3, 0x2, 0x2, 0x2, 0x6a7, 0x6aa, 0x7, 0xda, 0x2, 0x2, 0x6a8, 
    0x6aa, 0x5, 0x102, 0x82, 0x2, 0x6a9, 0x6a7, 0x3, 0x2, 0x2, 0x2, 0x6a9, 
    0x6a8, 0x3, 0x2, 0x2, 0x2, 0x6aa, 0xcd, 0x3, 0x2, 0x2, 0x2, 0x6ab, 0x6ae, 
    0x5, 0xec, 0x77, 0x2, 0x6ac, 0x6ae, 0x5, 0xd0, 0x69, 0x2, 0x6ad, 0x6ab, 
    0x3, 0x2, 0x2, 0x2, 0x6ad, 0x6ac, 0x3, 0x2, 0x2, 0x2, 0x6ae, 0xcf, 0x3, 
    0x2, 0x2, 0x2, 0x6af, 0x6b1, 0x9, 0x1d, 0x2, 0x2, 0x6b0, 0x6b2, 0x7, 
    0xab, 0x2, 0x2, 0x6b1, 0x6b0, 0x3, 0x2, 0x2, 0x2, 0x6b1, 0x6b2, 0x3, 
    0x2, 0x2, 0x2, 0x6b2, 0x6b3, 0x3, 0x2, 0x2, 0x2, 0x6b3, 0x6ba, 0x7, 
    0xc2, 0x2, 0x2, 0x6b4, 0x6b6, 0x5, 0xea, 0x76, 0x2, 0x6b5, 0x6b7, 0x7, 
    0xc9, 0x2, 0x2, 0x6b6, 0x6b5, 0x3, 0x2, 0x2, 0x2, 0x6b6, 0x6b7, 0x3, 
    0x2, 0x2, 0x2, 0x6b7, 0x6b9, 0x3, 0x2, 0x2, 0x2, 0x6b8, 0x6b4, 0x3, 
    0x2, 0x2, 0x2, 0x6b9, 0x6bc, 0x3, 0x2, 0x2, 0x2, 0x6ba, 0x6b8, 0x3, 
    0x2, 0x2, 0x2, 0x6ba, 0x6bb, 0x3, 0x2, 0x2, 0x2, 0x6bb, 0x6bd, 0x3, 
    0x2, 0x2, 0x2, 0x6bc, 0x6ba, 0x3, 0x2, 0x2, 0x2, 0x6bd, 0x6ce, 0x7, 
    0xc3, 0x2, 0x2, 0x6be, 0x6c0, 0x9, 0x1d, 0x2, 0x2, 0x6bf, 0x6c1, 0x7, 
    0xab, 0x2, 0x2, 0x6c0, 0x6bf, 0x3, 0x2, 0x2, 0x2, 0x6c0, 0x6c1, 0x3, 
    0x2, 0x2, 0x2, 0x6c1, 0x6c2, 0x3, 0x2, 0x2, 0x2, 0x6c2, 0x6c9, 0x7, 
    0xc4, 0x2, 0x2, 0x6c3, 0x6c5, 0x5, 0xea, 0x76, 0x2, 0x6c4, 0x6c6, 0x7, 
    0xc9, 0x2, 0x2, 0x6c5, 0x6c4, 0x3, 0x2, 0x2, 0x2, 0x6c5, 0x6c6, 0x3, 
    0x2, 0x2, 0x2, 0x6c6, 0x6c8, 0x3, 0x2, 0x2, 0x2, 0x6c7, 0x6c3, 0x3, 
    0x2, 0x2, 0x2, 0x6c8, 0x6cb, 0x3, 0x2, 0x2, 0x2, 0x6c9, 0x6c7, 0x3, 
    0x2, 0x2, 0x2, 0x6c9, 0x6ca, 0x3, 0x2, 0x2, 0x2, 0x6ca, 0x6cc, 0x3, 
    0x2, 0x2, 0x2, 0x6cb, 0x6c9, 0x3, 0x2, 0x2, 0x2, 0x6cc, 0x6ce, 0x7, 
    0xc5, 0x2, 0x2, 0x6cd, 0x6af, 0x3, 0x2, 0x2, 0x2, 0x6cd, 0x6be, 0x3, 
    0x2, 0x2, 0x2, 0x6ce, 0xd1, 0x3, 0x2, 0x2, 0x2, 0x6cf, 0x6d1, 0x5, 0xd4, 
    0x6b, 0x2, 0x6d0, 0x6cf, 0x3, 0x2, 0x2, 0x2, 0x6d1, 0x6d2, 0x3, 0x2, 
    0x2, 0x2, 0x6d2, 0x6d0, 0x3, 0x2, 0x2, 0x2, 0x6d2, 0x6d3, 0x3, 0x2, 
    0x2, 0x2, 0x6d3, 0x6dd, 0x3, 0x2, 0x2, 0x2, 0x6d4, 0x6d6, 0x7, 0xc2, 
    0x2, 0x2, 0x6d5, 0x6d7, 0x5, 0xd4, 0x6b, 0x2, 0x6d6, 0x6d5, 0x3, 0x2, 
    0x2, 0x2, 0x6d7, 0x6d8, 0x3, 0x2, 0x2, 0x2, 0x6d8, 0x6d6, 0x3, 0x2, 
    0x2, 0x2, 0x6d8, 0x6d9, 0x3, 0x2, 0x2, 0x2, 0x6d9, 0x6da, 0x3, 0x2, 
    0x2, 0x2, 0x6da, 0x6db, 0x7, 0xc3, 0x2, 0x2, 0x6db, 0x6dd, 0x3, 0x2, 
    0x2, 0x2, 0x6dc, 0x6d0, 0x3, 0x2, 0x2, 0x2, 0x6dc, 0x6d4, 0x3, 0x2, 
    0x2, 0x2, 0x6dd, 0xd3, 0x3, 0x2, 0x2, 0x2, 0x6de, 0x6e2, 0x5, 0xdc, 
    0x6f, 0x2, 0x6df, 0x6e2, 0x5, 0xd6, 0x6c, 0x2, 0x6e0, 0x6e2, 0x5, 0xda, 
    0x6e, 0x2, 0x6e1, 0x6de, 0x3, 0x2, 0x2, 0x2, 0x6e1, 0x6df, 0x3, 0x2, 
    0x2, 0x2, 0x6e1, 0x6e0, 0x3, 0x2, 0x2, 0x2, 0x6e2, 0xd5, 0x3, 0x2, 0x2, 
    0x2, 0x6e3, 0x6e4, 0x5, 0xdc, 0x6f, 0x2, 0x6e4, 0x6e5, 0x7, 0xab, 0x2, 
    0x2, 0x6e5, 0x6e6, 0x5, 0xdc, 0x6f, 0x2, 0x6e6, 0xd7, 0x3, 0x2, 0x2, 
    0x2, 0x6e7, 0x6e8, 0x5, 0xdc, 0x6f, 0x2, 0x6e8, 0x6e9, 0x7, 0xc9, 0x2, 
    0x2, 0x6e9, 0x6ea, 0x5, 0xdc, 0x6f, 0x2, 0x6ea, 0xd9, 0x3, 0x2, 0x2, 
    0x2, 0x6eb, 0x6ec, 0x5, 0xdc, 0x6f, 0x2, 0x6ec, 0x6ed, 0x7, 0xbd, 0x2, 
    0x2, 0x6ed, 0x6ee, 0x5, 0xdc, 0x6f, 0x2, 0x6ee, 0xdb, 0x3, 0x2, 0x2, 
    0x2, 0x6ef, 0x6f2, 0x9, 0x1e, 0x2, 0x2, 0x6f0, 0x6f1, 0x7, 0xcc, 0x2, 
    0x2, 0x6f1, 0x6f3, 0x5, 0xdc, 0x6f, 0x2, 0x6f2, 0x6f0, 0x3, 0x2, 0x2, 
    0x2, 0x6f2, 0x6f3, 0x3, 0x2, 0x2, 0x2, 0x6f3, 0xdd, 0x3, 0x2, 0x2, 0x2, 
    0x6f4, 0x6f5, 0x8, 0x70, 0x1, 0x2, 0x6f5, 0x6f6, 0x7, 0xc2, 0x2, 0x2, 
    0x6f6, 0x6f7, 0x5, 0xde, 0x70, 0x2, 0x6f7, 0x6f8, 0x7, 0xc3, 0x2, 0x2, 
    0x6f8, 0x706, 0x3, 0x2, 0x2, 0x2, 0x6f9, 0x6fa, 0x7, 0xc6, 0x2, 0x2, 
    0x6fa, 0x6fb, 0x5, 0xde, 0x70, 0x2, 0x6fb, 0x6fc, 0x7, 0xc7, 0x2, 0x2, 
    0x6fc, 0x706, 0x3, 0x2, 0x2, 0x2, 0x6fd, 0x6fe, 0x7, 0xd2, 0x2, 0x2, 
    0x6fe, 0x6ff, 0x5, 0xde, 0x70, 0x2, 0x6ff, 0x700, 0x7, 0xd2, 0x2, 0x2, 
    0x700, 0x706, 0x3, 0x2, 0x2, 0x2, 0x701, 0x706, 0x5, 0xe0, 0x71, 0x2, 
    0x702, 0x703, 0x9, 0x1f, 0x2, 0x2, 0x703, 0x706, 0x5, 0xde, 0x70, 0xf, 
    0x704, 0x706, 0x5, 0xe2, 0x72, 0x2, 0x705, 0x6f4, 0x3, 0x2, 0x2, 0x2, 
    0x705, 0x6f9, 0x3, 0x2, 0x2, 0x2, 0x705, 0x6fd, 0x3, 0x2, 0x2, 0x2, 
    0x705, 0x701, 0x3, 0x2, 0x2, 0x2, 0x705, 0x702, 0x3, 0x2, 0x2, 0x2, 
    0x705, 0x704, 0x3, 0x2, 0x2, 0x2, 0x706, 0x730, 0x3, 0x2, 0x2, 0x2, 
    0x707, 0x708, 0xc, 0x10, 0x2, 0x2, 0x708, 0x709, 0x7, 0xba, 0x2, 0x2, 
    0x709, 0x72f, 0x5, 0xde, 0x70, 0x10, 0x70a, 0x70b, 0xc, 0xe, 0x2, 0x2, 
    0x70b, 0x70c, 0x9, 0x20, 0x2, 0x2, 0x70c, 0x72f, 0x5, 0xde, 0x70, 0xf, 
    0x70d, 0x70e, 0xc, 0xd, 0x2, 0x2, 0x70e, 0x70f, 0x9, 0x21, 0x2, 0x2, 
    0x70f, 0x72f, 0x5, 0xde, 0x70, 0xe, 0x710, 0x711, 0xc, 0xc, 0x2, 0x2, 
    0x711, 0x712, 0x9, 0x22, 0x2, 0x2, 0x712, 0x72f, 0x5, 0xde, 0x70, 0xd, 
    0x713, 0x714, 0xc, 0xb, 0x2, 0x2, 0x714, 0x715, 0x9, 0x23, 0x2, 0x2, 
    0x715, 0x72f, 0x5, 0xde, 0x70, 0xc, 0x716, 0x717, 0xc, 0xa, 0x2, 0x2, 
    0x717, 0x718, 0x9, 0x24, 0x2, 0x2, 0x718, 0x72f, 0x5, 0xde, 0x70, 0xb, 
    0x719, 0x71a, 0xc, 0x9, 0x2, 0x2, 0x71a, 0x71b, 0x7, 0xb5, 0x2, 0x2, 
    0x71b, 0x72f, 0x5, 0xde, 0x70, 0xa, 0x71c, 0x71d, 0xc, 0x8, 0x2, 0x2, 
    0x71d, 0x71e, 0x9, 0x25, 0x2, 0x2, 0x71e, 0x72f, 0x5, 0xde, 0x70, 0x9, 
    0x71f, 0x720, 0xc, 0x7, 0x2, 0x2, 0x720, 0x721, 0x7, 0xb6, 0x2, 0x2, 
    0x721, 0x72f, 0x5, 0xde, 0x70, 0x8, 0x722, 0x723, 0xc, 0x6, 0x2, 0x2, 
    0x723, 0x724, 0x9, 0x26, 0x2, 0x2, 0x724, 0x72f, 0x5, 0xde, 0x70, 0x7, 
    0x725, 0x726, 0xc, 0x5, 0x2, 0x2, 0x726, 0x727, 0x9, 0x27, 0x2, 0x2, 
    0x727, 0x72f, 0x5, 0xde, 0x70, 0x6, 0x728, 0x729, 0xc, 0x4, 0x2, 0x2, 
    0x729, 0x72a, 0x7, 0xc8, 0x2, 0x2, 0x72a, 0x72b, 0x5, 0xde, 0x70, 0x2, 
    0x72b, 0x72c, 0x7, 0xbd, 0x2, 0x2, 0x72c, 0x72d, 0x5, 0xde, 0x70, 0x4, 
    0x72d, 0x72f, 0x3, 0x2, 0x2, 0x2, 0x72e, 0x707, 0x3, 0x2, 0x2, 0x2, 
    0x72e, 0x70a, 0x3, 0x2, 0x2, 0x2, 0x72e, 0x70d, 0x3, 0x2, 0x2, 0x2, 
    0x72e, 0x710, 0x3, 0x2, 0x2, 0x2, 0x72e, 0x713, 0x3, 0x2, 0x2, 0x2, 
    0x72e, 0x716, 0x3, 0x2, 0x2, 0x2, 0x72e, 0x719, 0x3, 0x2, 0x2, 0x2, 
    0x72e, 0x71c, 0x3, 0x2, 0x2, 0x2, 0x72e, 0x71f, 0x3, 0x2, 0x2, 0x2, 
    0x72e, 0x722, 0x3, 0x2, 0x2, 0x2, 0x72e, 0x725, 0x3, 0x2, 0x2, 0x2, 
    0x72e, 0x728, 0x3, 0x2, 0x2, 0x2, 0x72f, 0x732, 0x3, 0x2, 0x2, 0x2, 
    0x730, 0x72e, 0x3, 0x2, 0x2, 0x2, 0x730, 0x731, 0x3, 0x2, 0x2, 0x2, 
    0x731, 0xdf, 0x3, 0x2, 0x2, 0x2, 0x732, 0x730, 0x3, 0x2, 0x2, 0x2, 0x733, 
    0x734, 0x7, 0xda, 0x2, 0x2, 0x734, 0x73b, 0x7, 0xc2, 0x2, 0x2, 0x735, 
    0x737, 0x5, 0xde, 0x70, 0x2, 0x736, 0x738, 0x7, 0xc9, 0x2, 0x2, 0x737, 
    0x736, 0x3, 0x2, 0x2, 0x2, 0x737, 0x738, 0x3, 0x2, 0x2, 0x2, 0x738, 
    0x73a, 0x3, 0x2, 0x2, 0x2, 0x739, 0x735, 0x3, 0x2, 0x2, 0x2, 0x73a, 
    0x73d, 0x3, 0x2, 0x2, 0x2, 0x73b, 0x739, 0x3, 0x2, 0x2, 0x2, 0x73b, 
    0x73c, 0x3, 0x2, 0x2, 0x2, 0x73c, 0x73e, 0x3, 0x2, 0x2, 0x2, 0x73d, 
    0x73b, 0x3, 0x2, 0x2, 0x2, 0x73e, 0x73f, 0x7, 0xc3, 0x2, 0x2, 0x73f, 
    0xe1, 0x3, 0x2, 0x2, 0x2, 0x740, 0x748, 0x7, 0xd9, 0x2, 0x2, 0x741, 
    0x748, 0x7, 0xda, 0x2, 0x2, 0x742, 0x748, 0x7, 0xdb, 0x2, 0x2, 0x743, 
    0x748, 0x7, 0xdc, 0x2, 0x2, 0x744, 0x748, 0x5, 0xfe, 0x80, 0x2, 0x745, 
    0x748, 0x5, 0x100, 0x81, 0x2, 0x746, 0x748, 0x5, 0x102, 0x82, 0x2, 0x747, 
    0x740, 0x3, 0x2, 0x2, 0x2, 0x747, 0x741, 0x3, 0x2, 0x2, 0x2, 0x747, 
    0x742, 0x3, 0x2, 0x2, 0x2, 0x747, 0x743, 0x3, 0x2, 0x2, 0x2, 0x747, 
    0x744, 0x3, 0x2, 0x2, 0x2, 0x747, 0x745, 0x3, 0x2, 0x2, 0x2, 0x747, 
    0x746, 0x3, 0x2, 0x2, 0x2, 0x748, 0xe3, 0x3, 0x2, 0x2, 0x2, 0x749, 0x74b, 
    0x5, 0xe6, 0x74, 0x2, 0x74a, 0x749, 0x3, 0x2, 0x2, 0x2, 0x74b, 0x74c, 
    0x3, 0x2, 0x2, 0x2, 0x74c, 0x74a, 0x3, 0x2, 0x2, 0x2, 0x74c, 0x74d, 
    0x3, 0x2, 0x2, 0x2, 0x74d, 0xe5, 0x3, 0x2, 0x2, 0x2, 0x74e, 0x74f, 0x5, 
    0xee, 0x78, 0x2, 0x74f, 0x750, 0x7, 0xab, 0x2, 0x2, 0x750, 0x751, 0x5, 
    0xe8, 0x75, 0x2, 0x751, 0x75c, 0x3, 0x2, 0x2, 0x2, 0x752, 0x753, 0x5, 
    0xee, 0x78, 0x2, 0x753, 0x754, 0x7, 0xab, 0x2, 0x2, 0x754, 0x755, 0x5, 
    0xde, 0x70, 0x2, 0x755, 0x75c, 0x3, 0x2, 0x2, 0x2, 0x756, 0x757, 0x5, 
    0xee, 0x78, 0x2, 0x757, 0x758, 0x7, 0xab, 0x2, 0x2, 0x758, 0x759, 0x5, 
    0xfa, 0x7e, 0x2, 0x759, 0x75c, 0x3, 0x2, 0x2, 0x2, 0x75a, 0x75c, 0x5, 
    0xee, 0x78, 0x2, 0x75b, 0x74e, 0x3, 0x2, 0x2, 0x2, 0x75b, 0x752, 0x3, 
    0x2, 0x2, 0x2, 0x75b, 0x756, 0x3, 0x2, 0x2, 0x2, 0x75b, 0x75a, 0x3, 
    0x2, 0x2, 0x2, 0x75c, 0xe7, 0x3, 0x2, 0x2, 0x2, 0x75d, 0x764, 0x7, 0xc4, 
    0x2, 0x2, 0x75e, 0x760, 0x5, 0xea, 0x76, 0x2, 0x75f, 0x761, 0x7, 0xc9, 
    0x2, 0x2, 0x760, 0x75f, 0x3, 0x2, 0x2, 0x2, 0x760, 0x761, 0x3, 0x2, 
    0x2, 0x2, 0x761, 0x763, 0x3, 0x2, 0x2, 0x2, 0x762, 0x75e, 0x3, 0x2, 
    0x2, 0x2, 0x763, 0x766, 0x3, 0x2, 0x2, 0x2, 0x764, 0x762, 0x3, 0x2, 
    0x2, 0x2, 0x764, 0x765, 0x3, 0x2, 0x2, 0x2, 0x765, 0x767, 0x3, 0x2, 
    0x2, 0x2, 0x766, 0x764, 0x3, 0x2, 0x2, 0x2, 0x767, 0x768, 0x7, 0xc5, 
    0x2, 0x2, 0x768, 0xe9, 0x3, 0x2, 0x2, 0x2, 0x769, 0x76b, 0x9, 0x21, 
    0x2, 0x2, 0x76a, 0x769, 0x3, 0x2, 0x2, 0x2, 0x76a, 0x76b, 0x3, 0x2, 
    0x2, 0x2, 0x76b, 0x772, 0x3, 0x2, 0x2, 0x2, 0x76c, 0x773, 0x7, 0xd9, 
    0x2, 0x2, 0x76d, 0x773, 0x7, 0xda, 0x2, 0x2, 0x76e, 0x773, 0x7, 0xdc, 
    0x2, 0x2, 0x76f, 0x773, 0x5, 0xfe, 0x80, 0x2, 0x770, 0x773, 0x5, 0x100, 
    0x81, 0x2, 0x771, 0x773, 0x5, 0x102, 0x82, 0x2, 0x772, 0x76c, 0x3, 0x2, 
    0x2, 0x2, 0x772, 0x76d, 0x3, 0x2, 0x2, 0x2, 0x772, 0x76e, 0x3, 0x2, 
    0x2, 0x2, 0x772, 0x76f, 0x3, 0x2, 0x2, 0x2, 0x772, 0x770, 0x3, 0x2, 
    0x2, 0x2, 0x772, 0x771, 0x3, 0x2, 0x2, 0x2, 0x773, 0x77a, 0x3, 0x2, 
    0x2, 0x2, 0x774, 0x77a, 0x7, 0xdb, 0x2, 0x2, 0x775, 0x776, 0x7, 0xc2, 
    0x2, 0x2, 0x776, 0x777, 0x5, 0xde, 0x70, 0x2, 0x777, 0x778, 0x7, 0xc3, 
    0x2, 0x2, 0x778, 0x77a, 0x3, 0x2, 0x2, 0x2, 0x779, 0x76a, 0x3, 0x2, 
    0x2, 0x2, 0x779, 0x774, 0x3, 0x2, 0x2, 0x2, 0x779, 0x775, 0x3, 0x2, 
    0x2, 0x2, 0x77a, 0xeb, 0x3, 0x2, 0x2, 0x2, 0x77b, 0x77c, 0x5, 0xee, 
    0x78, 0x2, 0x77c, 0x77d, 0x7, 0xab, 0x2, 0x2, 0x77d, 0x77e, 0x5, 0xe8, 
    0x75, 0x2, 0x77e, 0x788, 0x3, 0x2, 0x2, 0x2, 0x77f, 0x780, 0x5, 0xee, 
    0x78, 0x2, 0x780, 0x781, 0x7, 0xab, 0x2, 0x2, 0x781, 0x782, 0x5, 0xde, 
    0x70, 0x2, 0x782, 0x788, 0x3, 0x2, 0x2, 0x2, 0x783, 0x784, 0x5, 0xee, 
    0x78, 0x2, 0x784, 0x785, 0x7, 0xab, 0x2, 0x2, 0x785, 0x786, 0x5, 0xfa, 
    0x7e, 0x2, 0x786, 0x788, 0x3, 0x2, 0x2, 0x2, 0x787, 0x77b, 0x3, 0x2, 
    0x2, 0x2, 0x787, 0x77f, 0x3, 0x2, 0x2, 0x2, 0x787, 0x783, 0x3, 0x2, 
    0x2, 0x2, 0x788, 0xed, 0x3, 0x2, 0x2, 0x2, 0x789, 0x790, 0x7, 0xda, 
    0x2, 0x2, 0x78a, 0x790, 0x5, 0xfe, 0x80, 0x2, 0x78b, 0x790, 0x5, 0x100, 
    0x81, 0x2, 0x78c, 0x790, 0x5, 0x102, 0x82, 0x2, 0x78d, 0x790, 0x7, 0xc, 
    0x2, 0x2, 0x78e, 0x790, 0x7, 0x14, 0x2, 0x2, 0x78f, 0x789, 0x3, 0x2, 
    0x2, 0x2, 0x78f, 0x78a, 0x3, 0x2, 0x2, 0x2, 0x78f, 0x78b, 0x3, 0x2, 
    0x2, 0x2, 0x78f, 0x78c, 0x3, 0x2, 0x2, 0x2, 0x78f, 0x78d, 0x3, 0x2, 
    0x2, 0x2, 0x78f, 0x78e, 0x3, 0x2, 0x2, 0x2, 0x790, 0x795, 0x3, 0x2, 
    0x2, 0x2, 0x791, 0x792, 0x7, 0xbd, 0x2, 0x2, 0x792, 0x794, 0x7, 0xda, 
    0x2, 0x2, 0x793, 0x791, 0x3, 0x2, 0x2, 0x2, 0x794, 0x797, 0x3, 0x2, 
    0x2, 0x2, 0x795, 0x793, 0x3, 0x2, 0x2, 0x2, 0x795, 0x796, 0x3, 0x2, 
    0x2, 0x2, 0x796, 0xef, 0x3, 0x2, 0x2, 0x2, 0x797, 0x795, 0x3, 0x2, 0x2, 
    0x2, 0x798, 0x799, 0x7, 0xbd, 0x2, 0x2, 0x799, 0x79a, 0x9, 0x1e, 0x2, 
    0x2, 0x79a, 0xf1, 0x3, 0x2, 0x2, 0x2, 0x79b, 0x79d, 0x7, 0xda, 0x2, 
    0x2, 0x79c, 0x79b, 0x3, 0x2, 0x2, 0x2, 0x79c, 0x79d, 0x3, 0x2, 0x2, 
    0x2, 0x79d, 0x79e, 0x3, 0x2, 0x2, 0x2, 0x79e, 0x7a2, 0x7, 0xc2, 0x2, 
    0x2, 0x79f, 0x7a3, 0x5, 0xde, 0x70, 0x2, 0x7a0, 0x7a3, 0x5, 0xd8, 0x6d, 
    0x2, 0x7a1, 0x7a3, 0x5, 0xdc, 0x6f, 0x2, 0x7a2, 0x79f, 0x3, 0x2, 0x2, 
    0x2, 0x7a2, 0x7a0, 0x3, 0x2, 0x2, 0x2, 0x7a2, 0x7a1, 0x3, 0x2, 0x2, 
    0x2, 0x7a3, 0x7a4, 0x3, 0x2, 0x2, 0x2, 0x7a4, 0x7a5, 0x7, 0xc3, 0x2, 
    0x2, 0x7a5, 0xf3, 0x3, 0x2, 0x2, 0x2, 0x7a6, 0x7a7, 0x5, 0xf2, 0x7a, 
    0x2, 0x7a7, 0x7a8, 0x7, 0xab, 0x2, 0x2, 0x7a8, 0x7a9, 0x5, 0xde, 0x70, 
    0x2, 0x7a9, 0xf5, 0x3, 0x2, 0x2, 0x2, 0x7aa, 0x7ab, 0x5, 0xf8, 0x7d, 
    0x2, 0x7ab, 0x7ac, 0x5, 0xde, 0x70, 0x2, 0x7ac, 0x7b3, 0x3, 0x2, 0x2, 
    0x2, 0x7ad, 0x7ae, 0x5, 0xf8, 0x7d, 0x2, 0x7ae, 0x7af, 0x7, 0xc6, 0x2, 
    0x2, 0x7af, 0x7b0, 0x5, 0xde, 0x70, 0x2, 0x7b0, 0x7b1, 0x7, 0xc7, 0x2, 
    0x2, 0x7b1, 0x7b3, 0x3, 0x2, 0x2, 0x2, 0x7b2, 0x7aa, 0x3, 0x2, 0x2, 
    0x2, 0x7b2, 0x7ad, 0x3, 0x2, 0x2, 0x2, 0x7b3, 0xf7, 0x3, 0x2, 0x2, 0x2, 
    0x7b4, 0x7b5, 0x5, 0xde, 0x70, 0x2, 0x7b5, 0xf9, 0x3, 0x2, 0x2, 0x2, 
    0x7b6, 0x7b7, 0x5, 0xfc, 0x7f, 0x2, 0x7b7, 0xfb, 0x3, 0x2, 0x2, 0x2, 
    0x7b8, 0x7c9, 0x7, 0xda, 0x2, 0x2, 0x7b9, 0x7c9, 0x7, 0xdb, 0x2, 0x2, 
    0x7ba, 0x7bb, 0x7, 0xda, 0x2, 0x2, 0x7bb, 0x7c9, 0x5, 0xfc, 0x7f, 0x2, 
    0x7bc, 0x7bd, 0x7, 0xd2, 0x2, 0x2, 0x7bd, 0x7be, 0x5, 0xfc, 0x7f, 0x2, 
    0x7be, 0x7bf, 0x7, 0xd2, 0x2, 0x2, 0x7bf, 0x7c9, 0x3, 0x2, 0x2, 0x2, 
    0x7c0, 0x7c1, 0x7, 0xd1, 0x2, 0x2, 0x7c1, 0x7c9, 0x5, 0xfc, 0x7f, 0x2, 
    0x7c2, 0x7c3, 0x7, 0xcc, 0x2, 0x2, 0x7c3, 0x7c9, 0x5, 0xfc, 0x7f, 0x2, 
    0x7c4, 0x7c5, 0x7, 0xc0, 0x2, 0x2, 0x7c5, 0x7c9, 0x5, 0xfc, 0x7f, 0x2, 
    0x7c6, 0x7c7, 0x7, 0xca, 0x2, 0x2, 0x7c7, 0x7c9, 0x5, 0xfc, 0x7f, 0x2, 
    0x7c8, 0x7b8, 0x3, 0x2, 0x2, 0x2, 0x7c8, 0x7b9, 0x3, 0x2, 0x2, 0x2, 
    0x7c8, 0x7ba, 0x3, 0x2, 0x2, 0x2, 0x7c8, 0x7bc, 0x3, 0x2, 0x2, 0x2, 
    0x7c8, 0x7c0, 0x3, 0x2, 0x2, 0x2, 0x7c8, 0x7c2, 0x3, 0x2, 0x2, 0x2, 
    0x7c8, 0x7c4, 0x3, 0x2, 0x2, 0x2, 0x7c8, 0x7c6, 0x3, 0x2, 0x2, 0x2, 
    0x7c9, 0xfd, 0x3, 0x2, 0x2, 0x2, 0x7ca, 0x7cb, 0x9, 0x28, 0x2, 0x2, 
    0x7cb, 0xff, 0x3, 0x2, 0x2, 0x2, 0x7cc, 0x7cd, 0x9, 0x29, 0x2, 0x2, 
    0x7cd, 0x101, 0x3, 0x2, 0x2, 0x2, 0x7ce, 0x7cf, 0x9, 0x2a, 0x2, 0x2, 
    0x7cf, 0x103, 0x3, 0x2, 0x2, 0x2, 0x151, 0x107, 0x10e, 0x113, 0x11b, 
    0x120, 0x123, 0x132, 0x137, 0x13c, 0x141, 0x144, 0x14b, 0x14e, 0x153, 
    0x156, 0x15b, 0x15e, 0x16b, 0x16d, 0x173, 0x176, 0x17c, 0x186, 0x189, 
    0x18f, 0x194, 0x197, 0x19d, 0x1a7, 0x1aa, 0x1b0, 0x1b5, 0x1b8, 0x1c1, 
    0x1c4, 0x1cc, 0x1cf, 0x1d1, 0x1d7, 0x1df, 0x1e4, 0x1ea, 0x1ef, 0x1f2, 
    0x1f8, 0x200, 0x207, 0x20a, 0x211, 0x213, 0x218, 0x21c, 0x221, 0x224, 
    0x242, 0x245, 0x249, 0x24e, 0x251, 0x254, 0x257, 0x25b, 0x260, 0x263, 
    0x266, 0x26a, 0x26f, 0x272, 0x275, 0x278, 0x27c, 0x281, 0x284, 0x287, 
    0x28a, 0x28e, 0x293, 0x296, 0x299, 0x29d, 0x2a2, 0x2a5, 0x2a8, 0x2ac, 
    0x2b1, 0x2b4, 0x2ba, 0x2bf, 0x2c5, 0x2cb, 0x2d2, 0x2d5, 0x2dd, 0x2e0, 
    0x2e3, 0x2e7, 0x2ec, 0x2ef, 0x2f2, 0x2f6, 0x2fb, 0x2fe, 0x301, 0x304, 
    0x308, 0x30d, 0x310, 0x313, 0x316, 0x31a, 0x31f, 0x322, 0x325, 0x328, 
    0x32c, 0x331, 0x334, 0x337, 0x33a, 0x33e, 0x343, 0x346, 0x349, 0x34d, 
    0x352, 0x355, 0x358, 0x35b, 0x35f, 0x364, 0x367, 0x36a, 0x36d, 0x371, 
    0x376, 0x379, 0x37c, 0x37f, 0x383, 0x388, 0x38b, 0x38e, 0x392, 0x397, 
    0x39a, 0x39d, 0x3a0, 0x3a4, 0x3a9, 0x3ac, 0x3af, 0x3b3, 0x3b8, 0x3bb, 
    0x3be, 0x3c1, 0x3c5, 0x3ca, 0x3cd, 0x3d0, 0x3d3, 0x3d7, 0x3dc, 0x3df, 
    0x3e3, 0x3e7, 0x3eb, 0x3f0, 0x3f3, 0x3f9, 0x401, 0x409, 0x411, 0x41b, 
    0x421, 0x428, 0x42b, 0x434, 0x437, 0x43d, 0x440, 0x444, 0x448, 0x44d, 
    0x450, 0x455, 0x45a, 0x45d, 0x464, 0x467, 0x46f, 0x475, 0x478, 0x47e, 
    0x48b, 0x493, 0x496, 0x49d, 0x4a0, 0x4a2, 0x4a9, 0x4b2, 0x4b9, 0x4bc, 
    0x4c4, 0x4c7, 0x4d0, 0x4d3, 0x4db, 0x4de, 0x4e0, 0x4e8, 0x4eb, 0x4f3, 
    0x4f6, 0x4fd, 0x500, 0x502, 0x50a, 0x50d, 0x514, 0x517, 0x519, 0x521, 
    0x524, 0x52b, 0x52e, 0x530, 0x538, 0x53b, 0x542, 0x545, 0x547, 0x54f, 
    0x552, 0x559, 0x55c, 0x55e, 0x562, 0x569, 0x56c, 0x573, 0x576, 0x57c, 
    0x57f, 0x581, 0x587, 0x58f, 0x596, 0x59e, 0x5a4, 0x5a7, 0x5ad, 0x5b4, 
    0x5ba, 0x5c0, 0x5c3, 0x5c9, 0x5d0, 0x5d6, 0x5dc, 0x5df, 0x5e8, 0x5ee, 
    0x5f1, 0x5fa, 0x600, 0x606, 0x609, 0x60b, 0x612, 0x615, 0x61d, 0x620, 
    0x627, 0x62a, 0x62c, 0x632, 0x639, 0x63e, 0x645, 0x64a, 0x650, 0x653, 
    0x65a, 0x65d, 0x664, 0x66a, 0x66d, 0x673, 0x678, 0x67b, 0x67d, 0x684, 
    0x68a, 0x68d, 0x695, 0x69a, 0x69f, 0x6a1, 0x6a5, 0x6a9, 0x6ad, 0x6b1, 
    0x6b6, 0x6ba, 0x6c0, 0x6c5, 0x6c9, 0x6cd, 0x6d2, 0x6d8, 0x6dc, 0x6e1, 
    0x6f2, 0x705, 0x72e, 0x730, 0x737, 0x73b, 0x747, 0x74c, 0x75b, 0x760, 
    0x764, 0x76a, 0x772, 0x779, 0x787, 0x78f, 0x795, 0x79c, 0x7a2, 0x7b2, 
    0x7c8, 
  };

  atn::ATNDeserializer deserializer;
  _atn = deserializer.deserialize(_serializedATN);

  size_t count = _atn.getNumberOfDecisions();
  _decisionToDFA.reserve(count);
  for (size_t i = 0; i < count; i++) { 
    _decisionToDFA.emplace_back(_atn.getDecisionState(i), i);
  }
}

SPECTREParser::Initializer SPECTREParser::_init;
