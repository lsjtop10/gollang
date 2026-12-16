#ifndef D6993430_8726_49BA_9189_1CBDB77B8F73
#define D6993430_8726_49BA_9189_1CBDB77B8F73

#include <ostream>
#include <cstdint>
#include <string>
#include <string_view>


using UniChar = uint16_t;

enum class TokenType:int{
    UNKNOWN,
    BLOCK_START,
    BLOCK_END,
    BOOL_TYPE,
    ASSIGMENT_OP,
    EOF_TOK
};

constexpr std::string TokenTypeToString(TokenType type) {
    using enum TokenType;
    switch (type) {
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
    case EOF_TOK:
        return "EOF";
    }
    return "invalid"; // 모든 경로에서 반환값 보장
}

struct Token{
    enum TokenType type;
    std::string_view text;

};

constexpr Token CreateToken(TokenType type, const std::string_view view) noexcept{
    return Token{
        .type = type,
        .text = view
    };
}

constexpr std::string TokenToString(const Token& token){
    std::string str;

    str += "type:";
    str += TokenTypeToString(token.type);
    str += "\n";

    str += "text:";
    if (!token.text.empty()) {
        str += token.text;
    }

    return str;
}

#endif /* D6993430_8726_49BA_9189_1CBDB77B8F73 */
