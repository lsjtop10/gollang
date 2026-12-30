#include <gtest/gtest.h>
#include <reflex/debug.h>

#include <cstddef>
#include <format>
#include <string>
#include <vector>

#include "internal/lexer/lex.yy.h"
#include "internal/tokens.h"

// gtest가 TokenKind를 출력할 때 자동으로 호출하는 함수
void PrintTo(TokenKind kind, std::ostream* os) {
    *os << token_kind_to_string(kind);
}

std::string format_char16(char16_t c) {
    std::string res = std::format("U+{:04X}", static_cast<uint16_t>(c));
    if (c == u'\0') {
        res += " ('\\0')";
    } else if (c == u'\n') {
        res += " ('\\n')";
    } else if (c == u'\t') {
        res += " ('\\t')";
    } else if (c >= 0x20 && c <= 0x7E) {
        res += std::format(" ('{}')", static_cast<char>(c));
    } else if (c >= 0x80) {
        std::string utf8;
        if (c < 0x800) {
            utf8.push_back(static_cast<char>(0xC0 | (c >> 6)));
            utf8.push_back(static_cast<char>(0x80 | (c & 0x3F)));
        } else {
            utf8.push_back(static_cast<char>(0xE0 | (c >> 12)));
            utf8.push_back(static_cast<char>(0x80 | ((c >> 6) & 0x3F)));
            utf8.push_back(static_cast<char>(0x80 | (c & 0x3F)));
        }
        res += std::format(" ('{}')", utf8);
    }
    return res;
}

testing::AssertionResult assert_char16_eq(const char* expr1, const char* expr2, char16_t val1,
                                          char16_t val2) {
    if (val1 == val2) {
        return testing::AssertionSuccess();
    }
    return testing::AssertionFailure()
           << "Expected equality of these values:\n"
           << "  " << expr1 << "\n    Which is: " << format_char16(val1) << "\n"
           << "  " << expr2 << "\n    Which is: " << format_char16(val2);
}

#define EXPECT_CHAR16_EQ(val1, val2) EXPECT_PRED_FORMAT2(assert_char16_eq, val1, val2)

namespace {
struct LiteralSuccessTestCase {
    std::string input;
    std::string expected;
};

struct CharSuccessTestCase {
    std::string input;
    char16_t expected;
};
}  // namespace

TEST(lexer, shouldParseCorrectStringLiteral) {
    auto tcs = std::vector<LiteralSuccessTestCase>{
        {
            .input = "뭐!내가 고릴라라고참나",
            .expected = "내가 고릴라라고",
        },
        {
            .input = "뭐! 내가고릴라라고ㅋ 참나",
            .expected = " 내가고릴라라고ㅋ ",
        },
        {
            .input = "뭐!뭐참나",
            .expected = "뭐",
        },
        {
            .input = "뭐!헉참나참나",
            .expected = "참나",
        },
        {
            .input = "뭐!헉헉참나",
            .expected = "헉",
        },
        {
            .input = "뭐!헉헉깡참나",
            .expected = "헉깡",
        },
        {
            .input = "뭐!안녕헉쾅잘가참나",
            .expected = "안녕\n잘가",
        },
        {
            .input = "뭐!이름헉퐚고릴라참나",
            .expected = "이름\t고릴라",
        },
        {
            .input = "뭐!뭐참나",
            .expected = "뭐",
        },
    };

    for (const auto& tcase : tcs) {
        SCOPED_TRACE("input" + tcase.input);

        auto lexer = ReflexLexer(tcase.input);

        auto kind = lexer.lex();
        auto lit = lexer.string_content();

        EXPECT_EQ(kind, TokenKind::STRING_LITERAL);
        EXPECT_EQ(lit, tcase.expected);

        kind = lexer.lex();

        EXPECT_EQ(kind, TokenKind::EOF_TOK);
    }
}

TEST(lexer, shouldErrorWhenIncorrectStringLiteral) {
    struct FailTestCase {
        std::string input;
        std::vector<TokenKind> out;
    };

    const std::vector<FailTestCase> tcs = {
        { .input = "뭐!", .out = {TokenKind::ERR, TokenKind::EOF_TOK} },
        { .input = "참나", .out = {TokenKind::ERR, TokenKind::EOF_TOK} },
        {.input = "뭐!참나참나", .out={TokenKind::STRING_LITERAL, TokenKind::ERR, TokenKind::EOF_TOK}},
        // 원래라면 문자열을 두 번 열고 닫는 토큰은 에러로 처리하는 방향이 맞지만. 
        // 언어 설계 목적에 의해 참나참나는 식별자로 처리.
        { .input = "뭐!뭐!참나참나", .out = {TokenKind::ERR, TokenKind::IDENTIFIER, TokenKind::EOF_TOK} },
        
    };

    for (const auto& tcase : tcs) {
        // 실패할 때만 어느 input에서 터졌는지 자동으로 컨텍스트 출력
        SCOPED_TRACE("input: " + tcase.input);

        auto lexer = ReflexLexer(tcase.input);
        std::vector<TokenKind> out_kinds;

        while (true) {
            auto kind = lexer.lex();
            out_kinds.push_back(kind);
            if (kind == TokenKind::EOF_TOK) {
                break;
            }
        }
        // 벡터 크기와 원소를 한 번에 비교 + 실패해도 다음 테스트 케이스 계속 실행
        EXPECT_EQ(tcase.out, out_kinds);
    }
}


TEST(lexer, shouldParseCharLiteral) {
    // 뚜아!알기.        빼액 에러 (내용 없음)
    // 뚜아!AB알기.      빼액 에러 (두 글자 이상)
    // 뚜아A알기.        빼액 에러 (! 없음)

    auto tcs = std::vector<CharSuccessTestCase>{
        {
            .input = "뚜아!A알기",
            .expected = u'A',
        },
        {
            .input = "뚜아!.알기",
            .expected = u'.',
        },
        {
            .input = "뚜아! 알기",
            .expected = u' ',
        },
        {
            .input = "뚜아!헉쾅알기",
            .expected = u'\n',
        },
        {
            .input = "뚜아!헉깡알기",
            .expected = u'\0',
        },
    };

    for (auto& tc : tcs) {
        auto lexer = ReflexLexer(tc.input);

        auto kind = lexer.lex();
        auto lit = lexer.ch16();

        ASSERT_EQ(kind, TokenKind::CHAR16_VAL);
        EXPECT_CHAR16_EQ(lit, tc.expected);

        kind = lexer.lex();
        ASSERT_EQ(kind, TokenKind::EOF_TOK)
            << '\n'
            << "actual: " << token_kind_to_string(kind) << "tc input:" << tc.input;
    }
}