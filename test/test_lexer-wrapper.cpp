//
// Created by lsjtop10 on 2026-12-26.
//

#include <gtest/gtest.h>

#include "internal/lexer/lexer.h"
#include "internal/session/AstContext.h"
#include "internal/tokens.h"

TEST(lexerWrapper, shouldReturnsEOFTokensWhenReachingEOF) {
    //arange
    auto source_map = session::SourceMap::create(
        "memory temp",
        "우호오오 오후우우");
    auto ast_ctx = session::AstContext::create();

    auto session = session::Session{
        .diagnose = session::DiagnoseContext{},
        .str_pool = session::StringPool{},
        .source = source_map,
        .ast_ctx = ast_ctx,
    };

    //session scope
    auto lex = laxer::Lexer::create(std::reference_wrapper<session::Session>(session));

    Token tok{};

    //act and assert
    tok = lex.peek(0);
    EXPECT_EQ(tok.type, TokenKind::BLOCK_START);
    tok = lex.peek(1);
    EXPECT_EQ(tok.type, TokenKind::BLOCK_END);

    tok = lex.consume();
    EXPECT_EQ(tok.type, TokenKind::BLOCK_START);
    tok = lex.peek(0);
    EXPECT_EQ(tok.type, TokenKind::BLOCK_END);

    tok = lex.consume();
    EXPECT_EQ(tok.type, TokenKind::BLOCK_END);
    tok = lex.peek(0);
    EXPECT_EQ(tok.type, TokenKind::EOF_TOK);
}


TEST(lexerWrapper, shouldParseInt32Val) {
    //arange
    auto source_map = session::SourceMap::create(
        "memory temp",
        "우호오오 100 오후우우");

    auto ast_ctx = session::AstContext::create();

    auto session = session::Session{
        .diagnose = session::DiagnoseContext{},
        .str_pool = session::StringPool{},
        .source = source_map,
        .ast_ctx = ast_ctx,
    };
    //session scope
    auto lex = laxer::Lexer::create(std::reference_wrapper<session::Session>(session));

    EXPECT_EQ(lex.peek(0).type, TokenKind::BLOCK_START);
    EXPECT_EQ(lex.peek(1).type, TokenKind::INT32_VAL);

    auto tok_val = lex.peek(2).val;
    if (auto* p = std::get_if<int>(&tok_val)){
        EXPECT_EQ(*p, 100);
    }

    EXPECT_EQ(lex.peek(2).type, TokenKind::BLOCK_END);
}


TEST(lexerWrapper, shouldParsefloat32Val) {
    //arange
    auto source_map = session::SourceMap::create(
        "memory temp",
        "우호오오 1.24 오후우우");

    auto ast_ctx = session::AstContext::create();

    auto session = session::Session{
        .diagnose = session::DiagnoseContext{},
        .str_pool = session::StringPool{},
        .source = source_map,
        .ast_ctx = ast_ctx,
    };
    auto lex = laxer::Lexer::create(std::reference_wrapper<session::Session>(session));

    //session scope

    EXPECT_EQ(lex.peek(0).type, TokenKind::BLOCK_START);
    EXPECT_EQ(lex.peek(1).type, TokenKind::FLOAT32_VAL);

    auto tok_val = lex.peek(2).val;
    if (auto* v = std::get_if<float>(&tok_val)){
        EXPECT_EQ(*v, 1.24);
    }

    EXPECT_EQ(lex.peek(2).type, TokenKind::BLOCK_END);
}


TEST(lexerWrapper, shouldParseChar16Val) {
    //arange
    auto source_map = session::SourceMap::create(
        "memory temp",
        "우호오오 뚜아!야알기 오후우우");

    auto ast_ctx = session::AstContext::create();

    auto session = session::Session{
        .diagnose = session::DiagnoseContext{},
        .str_pool = session::StringPool{},
        .source = source_map,
        .ast_ctx = ast_ctx,
    };

    auto lex = laxer::Lexer::create(std::reference_wrapper<session::Session>(session));

    //session scope
    EXPECT_EQ(lex.peek(0).type, TokenKind::BLOCK_START);
    EXPECT_EQ(lex.peek(1).type, TokenKind::CHAR16_VAL);

    auto tok_val = lex.peek(2).val;
    if (auto* v = std::get_if<char16_t>(&tok_val)){
        EXPECT_EQ(*v, u'야');
    }

    EXPECT_EQ(lex.peek(2).type, TokenKind::BLOCK_END);
}

TEST(lexerWrapper, shouldParseStrLit) {
    //arange
    auto source_map = session::SourceMap::create(
        "memory temp",
        "우호오오 뭐!나는 고릴라다참나 오후우우");

    auto ast_ctx = session::AstContext::create();

    auto session = session::Session{
        .diagnose = session::DiagnoseContext{},
        .str_pool = session::StringPool{},
        .source = source_map,
        .ast_ctx = ast_ctx,
    };

    auto lex = laxer::Lexer::create(std::reference_wrapper<session::Session>(session));

    //session scope
    EXPECT_EQ(lex.peek(0).type, TokenKind::BLOCK_START);
    EXPECT_EQ(lex.peek(1).type, TokenKind::STRING_LITERAL);

    auto tok_val = lex.peek(2).val;
    if (auto* id = std::get_if<session::StringID>(&tok_val)){

        EXPECT_EQ(session.str_pool.lookup(*id), "나는 고릴라다");
    }

    EXPECT_EQ(lex.peek(2).type, TokenKind::BLOCK_END);
}



TEST(lexerWrapper, shouldReportErrors) {
    //arange
    auto source_map = session::SourceMap::create(
        "memory temp",
        "우호오오 뭐!나는 고릴라다참나 오후우우 빼애");

    auto ast_ctx = session::AstContext::create();

    auto session = session::Session{
        .diagnose = session::DiagnoseContext{},
        .str_pool = session::StringPool{},
        .source = source_map,
        .ast_ctx = ast_ctx,
    };

    auto lex = laxer::Lexer::create(std::reference_wrapper<session::Session>(session));

    //session scope
    EXPECT_EQ(lex.peek(0).type, TokenKind::BLOCK_START);
    EXPECT_EQ(lex.peek(1).type, TokenKind::STRING_LITERAL);

    auto tok_val = lex.peek(2).val;
    if (auto* id = std::get_if<session::StringID>(&tok_val)){

        EXPECT_EQ(session.str_pool.lookup(*id), "나는 고릴라다");
    }

    EXPECT_EQ(lex.peek(2).type, TokenKind::BLOCK_END);
    EXPECT_EQ(lex.peek(3).type, TokenKind::ERR);

    EXPECT_EQ(session.diagnose.has_errors(), true);
}

TEST(lexerWrapper, shouldEgnoreComments) {
    //arange
    auto source_map = session::SourceMap::create(
        "memory temp",
        "우호오오 뭐!나는 고릴라다참나 오후우우 빼액 내동생도 고릴라");

    auto ast_ctx = session::AstContext::create();

    auto session = session::Session{
        .diagnose = session::DiagnoseContext{},
        .str_pool = session::StringPool{},
        .source = source_map,
        .ast_ctx = ast_ctx,
    };

    auto lex = laxer::Lexer::create(std::reference_wrapper<session::Session>(session));

    //session scope
    EXPECT_EQ(lex.peek(0).type, TokenKind::BLOCK_START);
    EXPECT_EQ(lex.peek(1).type, TokenKind::STRING_LITERAL);

    auto tok_val = lex.peek(2).val;
    if (auto* id = std::get_if<session::StringID>(&tok_val)){

        EXPECT_EQ(session.str_pool.lookup(*id), "나는 고릴라다");
    }

    EXPECT_EQ(lex.peek(2).type, TokenKind::BLOCK_END);
    EXPECT_EQ(lex.peek(3).type, TokenKind::EOF_TOK);

    EXPECT_EQ(session.diagnose.has_errors(), false);
}

