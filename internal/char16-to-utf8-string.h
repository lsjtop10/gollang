//
// Created by lsjtop10 on 2026-12-25.
//

#ifndef GOLLANG_CHAR16_TO_UTF8_STRING_H
#define GOLLANG_CHAR16_TO_UTF8_STRING_H
#include <ios>
#include <string>

namespace util {
// UTF-8 바이트 헤더 & 마스크 상수
constexpr uint8_t UTF8_2BYTE_PREFIX = 0b1100'0000; // 0xC0 (상위 3비트가 110)
constexpr uint8_t UTF8_3BYTE_PREFIX = 0b1110'0000; // 0xE0 (상위 4비트가 1110)
constexpr uint8_t UTF8_CONT_PREFIX  = 0b1000'0000; // 0x80 (후속 바이트는 항상 10xxxxxx

constexpr uint8_t UTF8_2BYTE_MASK   = 0b0001'1111; // 0x1F (하위 5비트 데이터)
constexpr uint8_t UTF8_3BYTE_MASK   = 0b0000'1111; // 0x0F (하위 4비트 데이터)
constexpr uint8_t UTF8_CONT_MASK    = 0b0011'1111; // 0x3F (하위 6비트 데이터)


constexpr std::string char16_to_utf8_literal(const char16_t ch) {
    switch (ch) {
        case u'\n': return R"('\n')";
        case u'\r': return R"('\r')";
        case u'\t': return R"('\t')";
        case u'\\': return R"('\\')";
        case u'\'': return R"('\'')";
        case u'\0': return R"('\0')";
        default: break;
    }

    // 출력 불가능한 제어 문자나 단독 서로게이트(D800~DFFF)는 \uXXXX 표기
    if (ch < 0x20 || (ch >= 0x7F && ch <= 0x9F) || (ch >= 0xD800 && ch <= 0xDFFF)) {
        constexpr std::string_view hex = "0123456789ABCDEF";
        std::string out = "'\\u0000'";
        out[3] = hex[(ch >> 12) & 0xF];
        out[4] = hex[(ch >> 8) & 0xF];
        out[5] = hex[(ch >> 4) & 0xF];
        out[6] = hex[ch & 0xF];
        return out;
    }

    std::string out = "'";
    if (ch <= 0x7F) {
        // 0xxxxxxx
        // 아스키와 동일
        out.push_back(static_cast<char>(ch));
    } else if (ch <= 0x7FF) {
        // 110xxxxx 10xxxxxx로 표현할 수 있는 최대 숫자는
        // 000111 11111111 => 0x07ff

        // ch MSB 앞 5자리 앞에 110을 붙임. 첫 번째 인코딩이 110(5자리 이므로)
        out.push_back(static_cast<char>(UTF8_2BYTE_PREFIX | ((ch >> 6) & UTF8_2BYTE_MASK)));

        // 나머지 자리에 앞에 10을 붙임. 이때 ch에 남은 LSB8비트 8비트 중 2비트는
        // 이미 소비됐으므로 제외
        out.push_back(static_cast<char>(UTF8_CONT_MASK | (ch & UTF8_CONT_MASK)));
    } else { //1110xxxx 10xxxxxx 10xxxxxx
        out.push_back(static_cast<char>(UTF8_3BYTE_PREFIX | ((ch >> 12) & UTF8_3BYTE_MASK)));
        out.push_back(static_cast<char>(UTF8_CONT_PREFIX  | ((ch >> 6)  & UTF8_CONT_MASK)));
        out.push_back(static_cast<char>(UTF8_CONT_PREFIX  | (ch & UTF8_CONT_MASK)));
    }
    out.push_back('\'');
    return out;
}
}


#endif  // GOLLANG_CHAR16_TO_UTF8_STRING_H
