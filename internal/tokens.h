#ifndef D6993430_8726_49BA_9189_1CBDB77B8F73
#define D6993430_8726_49BA_9189_1CBDB77B8F73

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <variant>

#include "internal/panic.h"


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
    DEV_OP,
    MOD_OP, // %

    L_SHIFT_OP,
    R_SHIPT_OP,

    EQUL_OP,  // ==
    NOT_EQUL_OP, // !=

    GT_OP, // grater >
    GT_EQ_OP, //grater or equl <=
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
    TYPE_CONVERTION_OP,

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
    using enum TokenKind;
    switch (kind) {
    case UNKNOWN:
        return "unknown";
    case BLOCK_START:
        return "block start";
    case BLOCK_END:
        return "block end";
    case BOOL_TYPE:
        return "bool type";
    case ASSIGMENT_OP:
        return "assigment op";
    case TRUE_VAL:
        return "true literal";
    case IDENTIFIER:
        return "identifier";
    case ERR:
        return "err";
    case EOF_TOK:
        return "EOF";
    case CHAR16_VAL:
        return "CHAR16_VAL";
    case STRING_LITERAL:
        return "string";
    default:
        return "invalid";
    }
 // 모든 경로에서 반환값 보장
}


struct Token{
    public:
    constexpr static Token create(TokenKind, std::nullptr_t) = delete;
    constexpr static Token create(
        TokenKind type,
        const std::string_view view) noexcept{

        if(nullptr == view.data()){
            panic("strinv_view must not be nullptr");
        }

        return Token{
            .type = type,
            .text = view,
        };
    }
    
    TokenKind type;
    std::string_view text;
};


constexpr std::string token_to_string(const Token& token){
    std::string str;

    str += "type:";
    str += token_kind_to_string(token.type);
    str += '\n';

    str += "text:";
    if (!token.text.empty()) {
        str += token.text;
    }

    return str;
}

#endif /* D6993430_8726_49BA_9189_1CBDB77B8F73 */
