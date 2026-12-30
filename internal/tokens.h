#ifndef D6993430_8726_49BA_9189_1CBDB77B8F73
#define D6993430_8726_49BA_9189_1CBDB77B8F73

#include <cstdint>
#include <magic_enum/magic_enum.hpp>
#include <string>
#include <string_view>
#include <variant>
#include <format>

#include "char16-to-utf8-string.h"
#include "internal/session/string-pool.h"
#include "span.h"

template <typename ... ts>
struct overloaded : ts... {using ts::operator()...;};

enum class TokenKind:uint8_t{
    UNKNOWN,
    ERR,
    UNIMPLEMENTED,

    LPAREN, // (
    RPAREN, // )

    LBRACE, // {
    RBRACE, // }
    DOT,

    BLOCK_START,
    BLOCK_END,

    IF_CTL,
    ELSE_CTL,
    IF_CONCAT_CTL,

    ITTER_CTL,

    CONTINUE_CTL,
    BREAK_CTL,

    FUNC_DECL,
    FUNC_CALL,
    FUNC_RETURN,

    BLOCK_VAR_IDENTIFIER, // identifier of the variable of a 우호호호 block.
    IDENTIFIER, // scope name

    BOOL_TYPE, // 두리안
    CHAR16_TYPE, // 딸기
    INT32_TYPE, // 바나나
    FLOAT32_TYPE, // 수박
    INT64_TYPE, // 참외
    FLOAT64_TYPE, // 멜론

    LIST_DECL,

    PLUS_OP, // +
    MINUS_OP, // -
    MUL_OP, // *
    DIV_OP,
    MOD_OP, // %

    L_SHIFT_OP,
    R_SHIFT_OP,

    EQUAL_OP,  // ==
    NOT_EQUAL_OP, // !=

    GT_OP, // grater >
    GT_EQ_OP, //grater or equal >=
    LESS_OP, // <
    LESS_EQ_OP, //less or equal operator <=

    LO_NOT_OP, // logical not operator
    LO_OR_OP, // logical or operator
    LO_AND_OP, // logical and operator
    LO_XOR_OP, // logical xor operator

    BW_NOT_OP, // bitwise not operator
    BW_OR_OP, // bitwise or operator
    BW_AND_OP, // bitwise end operator
    BW_XOR_OP, // bitwise xor operator

    ACCESS_OP, // access op
    ASSIGMENT_OP,
    MOVE_OP,
    TYPE_CONVERSION_OP,

    TRUE_VAL,
    FALSE_VAL,

    INT32_VAL,
    INT64_VAL,
    FLOAT32_VAL,
    FLOAT64_VAL,
    CHAR16_VAL,

    STRING_LITERAL,

    EOF_TOK,
};

constexpr std::string token_kind_to_string(TokenKind kind) {
    return std::string(magic_enum::enum_name(kind));
}

using TokenVal = std::variant<std::monostate, bool, char16_t, int32_t, float, int64_t, double, session::StringLitID>;

struct Token{

    TokenKind type = TokenKind::UNKNOWN;
    Span span{};

    TokenVal val;

};


constexpr std::string token_to_string(const Token& token){
    std::string str;

    str += "type:";
    str += token_kind_to_string(token.type);
    str += '\n';

    str += std::visit(overloaded{
        [](std::monostate) {
            return std::string{};
        },
        [](const bool& input) {
            return std::format("{}", input);
        },
        [](const char16_t& input) {
            return util::char16_to_utf8_literal(input);
        },
        [](const int32_t& input) {
            return std::format("{}", input);
        },
        [](const float& input) {
            return std::format("{}", input);
        },
        [](const int64_t& input) {
            return std::format("{}", input);
        },
        [](const double& input) {
            return std::format("{}", input);
        },
        [](const session::StringLitID& input) {
            return std::format("{}", input.val);
        },
    }, token.val
    );

    return str;
}

#endif /* D6993430_8726_49BA_9189_1CBDB77B8F73 */
