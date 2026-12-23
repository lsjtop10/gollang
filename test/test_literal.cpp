#include <gtest/gtest.h>
#include <reflex/debug.h>
#include <string>
#include <vector>

#include "lex.yy.h"
#include "tokens.h"

namespace {
    struct LiteralSuccessTestCase{
        std::string input;
        std::string expected;
    };
}

TEST(lexer, shouldParseCorrectStringLiteral) {

    std::vector<LiteralSuccessTestCase> tcs = std::vector<LiteralSuccessTestCase>{
        {
            .input = "뭐!내가 고릴라라고참나",
            .expected = "뭐 내가 고릴라라고",
        },
        {
            .input = "뭐! 내가고릴라라고ㅋ 참나",
            .expected = " 내가고릴라라고ㅋ",
        },
        {
            .input="뭐!뭐참나",
            .expected="뭐",
        },
        {
            .input="뭐!헉참나참나",
            .expected="뭐",
        },
        {
            .input="뭐!헉헉참나",
            .expected="헉",
        },
        {
            .input = "뭐!헉헉깡참나",
            .expected = "헉깡",
        },
        {
            .input="뭐!안녕헉쾅잘가참나",
            .expected="안녕\n잘가",
        },
        {
            .input="뭐!이름헉퐚고릴라참나",
            .expected="이름\t고릴라",
        }
    };

    for(auto& tc : tcs){
        auto lexer = ReflexLexer(tc.input);

        auto kind =  lexer.lex();
        auto lit = lexer.string_content();

        ASSERT_EQ(kind, TokenKind::STRING_LITERAL);
        ASSERT_EQ(lit, tc.expected);

        kind = lexer.lex();
        
        ASSERT_EQ(kind, TokenKind::EOF_TOK);
    }
}


TEST(lexer, shouldErrorWhenIncorrectStringLiteral) {

    auto tcs = std::vector<std::string>{
        {
            "뭐!",
            "참나",
            "뭐!뭐!참나",
            "헉참나참나",
        },
    };

    for(auto& tc : tcs){
        auto lexer = ReflexLexer(tc);

        auto kind =  lexer.lex();
        auto lit = lexer.string_content();

        ASSERT_EQ(kind, TokenKind::ERR);

        kind = lexer.lex();
        
        ASSERT_EQ(kind, TokenKind::EOF_TOK);
    }
}

TEST(lexer, shouldParseCharLiteral) {


// 뚜아!알기.        빼액 에러 (내용 없음)
// 뚜아!AB알기.      빼액 에러 (두 글자 이상)
// 뚜아A알기.        빼액 에러 (! 없음)


   std::vector<LiteralSuccessTestCase> tcs = std::vector<LiteralSuccessTestCase>{
        {
            .input = "뚜아!A알기",
            .expected = "A",
        },
        {
            .input = "뚜아!.알기",
            .expected = ".",
        },
        {
            .input="뚜아! 알기",
            .expected=" ",
        },
        {
            .input="뚜아!헉쾅알기.",
            .expected="\n",
        },
        {
            .input="뚜아!헉깡알기",
            .expected="\0",
        },
        {
            .input = "뭐!헉헉깡참나",
            .expected = "헉깡",
        },
        {
            .input="뭐!안녕헉쾅잘가참나",
            .expected="안녕\n잘가",
        },
        {
            .input="뭐!이름헉퐚고릴라참나",
            .expected="이름\t고릴라",
        }
    };


    for(auto& tc : tcs){
        auto lexer = ReflexLexer(tc.input);

        auto kind =  lexer.lex();
        auto lit = lexer.string_content();

        ASSERT_EQ(kind, TokenKind::ERR);

        kind = lexer.lex();
        
        ASSERT_EQ(kind, TokenKind::EOF_TOK);
    }
}