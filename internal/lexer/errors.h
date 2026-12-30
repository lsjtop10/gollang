#ifndef CC9C8C4F_DADE_432C_A1B4_4425F8433D11
#define CC9C8C4F_DADE_432C_A1B4_4425F8433D11

#include <format>
#include <array>
#include <string>
#include <string_view>
#include "internal/span.h"

namespace lexer {

// 렉서 내부에서만 쓰는 에러 코드.
// 상위 계층으로는 메시지가 완성된 Diagnostic으로 변환해서 넘긴다.
enum class ErrorCode:uint8_t {
    UNTERMINATED_COMMENT,     // 빼애 ... EOF
    UNTERMINATED_STRING,      // 뭐! ... EOF
    UNTERMINATED_CHAR_LITERAL, // 뚜아! ... EOF
    RESERVED_WORD_IN_STRING,    // 문자열 안의 이스케이프되지 않은 뭐! / 뚜아! / 알기 (arg: 해당 토큰)
    INVALID_STRING_ESCAPE,     // 헉 뒤에 알 수 없는 문자 (arg: 헉 + 문자)
    EMPTY_CHAR_LITERAL,        // 뚜아!알기
    CHAR_LITERAL_TOO_LONG,      // 뚜아! 와 알기 사이에 문자가 2개 이상
    CHAR_LITERAL_OUT_OF_RANGE,   // char16_t 범위(U+FFFF)를 넘는 문자 (arg: 해당 문자)
    STRAY_STRING_END,          // 짝 없는 참나
    STRAY_CHAR_END,            // 짝 없는 알기
    UNKNOWN_TOK, // 알 수 없는 토큰
};// unknown

struct Error {
    ErrorCode code{};
    Span span{};
    std::string arg;   // 메시지에 끼워 넣을 값 (없으면 빈 문자열)
};

inline constexpr auto k_anger_prefixes = std::to_array<std::string_view>({
    "빼액!!",
    "고릴라 지금 화났다.",
    "이게 뭐냐? 읽었는데도 모르겠다..",

});

constexpr std::string_view pick_anger_prefix(const Span& span) noexcept {
    // span의 시작 위치(또는 줄/열 번호)를 섞어서 인덱스로 사용
    auto h = static_cast<size_t>(span.start); // Span 필드명에 맞게 수정 (예: span.offset, span.line 등)
    h ^= h >> 16;
    h *= 0x85ebca6b;
    h ^= h >> 13;
    
    return k_anger_prefixes.at(h % k_anger_prefixes.size());
}


inline std::string format_error_msg(const Error& err) {
    using enum ErrorCode;

    const std::string_view prefix = pick_anger_prefix(err.span);

    switch (err.code) {
    case UNKNOWN_TOK:
        return std::format("{} {}는 도대체 무슨 말이냐?", prefix, err.arg);
    case UNTERMINATED_COMMENT:
        return std::format("{} 빼애로 소리쳤는데 애엑으로 안 닫았다. 고릴라는 아직도 소리 지르는 중이다", prefix);
    case UNTERMINATED_STRING:
        return std::format("{} 뭐로 열었으면 참나로 닫아라. 문자열이 끝나지 않았다", prefix);
    case UNTERMINATED_CHAR_LITERAL:
        return std::format("{} 뚜아로 열었으면 알기로 닫아라. 문자가 끝나지 않았다", prefix);
    case RESERVED_WORD_IN_STRING:
        return std::format("{} 문자열 안에 '{}'이(가) 그냥 들어 있다. 고릴라가 헷갈린다. 헉을 붙여서 써라", prefix, err.arg);
    case INVALID_STRING_ESCAPE:
        return std::format("{} '{}'... 이런 헉은 처음 본다. 헉 뒤에는 정해진 소리만 올 수 있다", prefix, err.arg);
    case EMPTY_CHAR_LITERAL:
        return std::format("{} 딸기가 비었다. 알맹이를 하나 넣어라", prefix);
    case CHAR_LITERAL_TOO_LONG:
        return std::format("{} 딸기는 한 알씩만 든다. 두 알 이상은 안 들어간다", prefix);
    case CHAR_LITERAL_OUT_OF_RANGE:
        return std::format("{} '{}'은(는) 딸기에 안 들어간다. 너무 커서 고릴라 손에서 터졌다", prefix, err.arg);
    case STRAY_STRING_END:
        return std::format("{} 참나만 덩그러니 있다. 짝이 되는 뭐는 어디 갔냐", prefix);
    case STRAY_CHAR_END:
        return std::format("{} 알기만 덩그러니 있다. 짝이 되는 뚜아는 어디 갔냐", prefix);
    default:
        return std::format("{} 알 수 없는 에러. 고릴라도 모른다", prefix);
    }
}

}  // namespace lexer

#endif /* CC9C8C4F_DADE_432C_A1B4_4425F8433D11 */
