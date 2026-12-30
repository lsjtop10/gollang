%top{
// NOLINTBEGIN
#include "internal/tokens.h"
#include "internal/lexer/errors.h"
#include <print>
 // NOLINTEND
}

%{
// NOLINTBEGIN
%}

%class{
//NOLINTBEGIN
public:
    // TokenKind::ERR 를 반환한 직후에만 유효하다.
    const lexer::Error& error() const {return error_;}
    char16_t ch16(){return ch_;}

    std::string string_content(){
        return string_content_;
    }

    // 위험한 함수.
    std::string take_string_content(){
        auto out = std::move(string_content_);
        string_content_.clear();
        return out;
    }

private:
    lexer::Error error_;
    std::uint32_t tok_begin_ = 0;   // 현재 문자열/문자/주석 리터럴이 시작된 오프셋

    // 방금 매치된 토큰 자체가 에러 위치일 때
    void fail_here(lexer::ErrorCode code, std::string arg = {}) {
        error_ = {
            code,
            { static_cast<std::uint32_t>(matcher().first()), static_cast<std::uint32_t>(matcher().last())},
            std::move(arg)
        };
    }
    // 리터럴/주석의 시작부터 현재 매치 끝까지가 에러 위치일 때
    void fail_from_start(lexer::ErrorCode code, std::string arg = {}) {
        error_ = {code, {tok_begin_, static_cast<std::uint32_t>(matcher().last())}, std::move(arg)};
    }
    
    std::string string_content_;

    char16_t ch_ = '\0';
    int char_len_ = 0;
 // NOLINTEND
}

%option unicode  token-type="TokenKind" lexer=ReflexLexer 

%x COMMENT
%x SC_STRING
%x SC_CHAR

DIGIT   [0-9]
NUMBER  {DIGIT}+
DECIMAL {NUMBER}"."{NUMBER}
IDENT   [\p{L}_][\p{L}\p{N}_]*

%%

"우호오오" { return TokenKind::BLOCK_START;}
"오후우우" { return TokenKind::BLOCK_END;}

{NUMBER}  { return TokenKind::INT32_VAL;}
{DECIMAL} {return TokenKind::FLOAT32_VAL;}
// REAL
"된장" {return TokenKind::TRUE_VAL;}
"똥" {return TokenKind::FALSE_VAL;}

"줄서" {return TokenKind::LIST_DECL;}
"잡아"   {return TokenKind::ASSIGMENT_OP;}                              
"저리가" {return TokenKind::MOVE_OP;}

"머리"|"왼손"|"오른손"|"왼발"|"오른발" {return TokenKind::BLOCK_VAR_IDENTIFIER;}

"툭" {return TokenKind::PLUS_OP;}
"냠냠" {return TokenKind::MINUS_OP;}
"꽈악" {return TokenKind::MUL_OP;}
"쫘악" {return TokenKind::DIV_OP;}
"쪼가리" {return TokenKind::MOD_OP;}

"지랄" {return TokenKind::LO_NOT_OP;}
"아님말고" {return TokenKind::LO_OR_OP;}
"너도" {return TokenKind::LO_AND_OP;}
"싸웠냐" {return TokenKind::LO_XOR_OP;}

"털지랄" {return TokenKind::BW_NOT_OP;}
"털아님말고" {return TokenKind::BW_OR_OP;}
"털너도" {return TokenKind::BW_AND_OP;}
"털싸웠냐" {return TokenKind::BW_XOR_OP;}

"우영차" {return TokenKind::L_SHIFT_OP;}
"오영차" {return TokenKind::R_SHIFT_OP;}

"이김" {return TokenKind::GT_OP;}
"털림" {return TokenKind::LESS_OP;}
"덤빔" {return TokenKind::GT_EQ_OP;}
"쫄았음" {return TokenKind::LESS_EQ_OP;}

"딱" {return TokenKind::EQUAL_OP;}
"쾅" {return TokenKind::NOT_EQUAL_OP;}

"두리안" {return TokenKind::BOOL_TYPE;}
"딸기"   {return TokenKind::CHAR16_TYPE;}
"바나나" {return TokenKind::INT32_TYPE;}
"수박"   {return TokenKind::FLOAT32_TYPE;}
"참외"   {return TokenKind::INT64_TYPE;}
"멜론"   {return TokenKind::FLOAT64_TYPE;}

"바꾸자" {return TokenKind::TYPE_CONVERSION_OP;}

"의" {return TokenKind::ACCESS_OP;}

"찍먹" {return TokenKind::IF_CTL;}
"우웩" {return TokenKind::ELSE_CTL;}
"또" {return TokenKind::IF_CONCAT_CTL;}


"굴러" {return TokenKind::ITTER_CTL;}

"메롱" {return TokenKind::CONTINUE_CTL;}
"돔황챠" {return TokenKind::BREAK_CTL;}

"동생" {return TokenKind::FUNC_DECL;}
"심부름" {return TokenKind::FUNC_CALL;}
"바쳐" {return TokenKind::FUNC_RETURN;}

"가족" {return TokenKind::UNIMPLEMENTED;}

"음" { return TokenKind::LPAREN;}
"어" { return TokenKind::RPAREN;}
"저" { return TokenKind::LBRACE;}
"그" { return TokenKind::RBRACE;}

/* Strings */
"뭐!" {
    tok_begin_ = static_cast<std::uint32_t>(matcher().first());
    string_content_.clear();
    start(SC_STRING);
}

<SC_STRING>{
"뭐!"   {
    fail_here(lexer::ErrorCode::RESERVED_WORD_IN_STRING, str());
    start(INITIAL); return TokenKind::ERR;
}
"참나"  {start(INITIAL); return TokenKind::STRING_LITERAL;}
"헉깡"  { string_content_ += '\0'; }
"헉쾅"  { string_content_ += '\n'; }
"헉퐚"  { string_content_ += '\t'; }
"헉슑"  { string_content_ += '\r'; }

"헉헉"  { string_content_ += "헉"; }
"헉뭐!" { string_content_ += "뭐!"; }

"헉참나" { string_content_ += "참나"; }

"헉뚜아" { string_content_ += "뚜아"; }
"헉알기" { string_content_ += "알기"; }

"헉"(?s:.) {
    fail_here(lexer::ErrorCode::INVALID_STRING_ESCAPE, str());
    start(INITIAL); return TokenKind::ERR;
}

"뚜아!"  {
    fail_here(lexer::ErrorCode::RESERVED_WORD_IN_STRING, str());
    start(INITIAL); return TokenKind::ERR;
}
"알기"   {
    fail_here(lexer::ErrorCode::RESERVED_WORD_IN_STRING, str());
    start(INITIAL); return TokenKind::ERR;
}


<<EOF>> {
    /* error: unterminated string */
    fail_from_start(lexer::ErrorCode::UNTERMINATED_STRING);
    start(INITIAL);
    return TokenKind::ERR;
}
.      { string_content_ += text(); }

}

"뚜아!알기" {
    fail_here(lexer::ErrorCode::EMPTY_CHAR_LITERAL);
    return TokenKind::ERR;
}

"뚜아!" {
    tok_begin_ = static_cast<std::uint32_t>(matcher().first());
    ch_ = u'\0';
    char_len_ = 0;
    start(SC_CHAR);
}

<SC_CHAR>{
"헉깡"   { ch_ = u'\0'; char_len_++; }
"헉쾅"   { ch_ = u'\n'; char_len_++; }
"헉퐚"   { ch_ = u'\t'; char_len_++; }
"헉슑"   { ch_ = u'\r'; char_len_++; }
"헉헉"   { ch_ = u'헉'; char_len_++; }
"헉뭐"   { ch_ = u'뭐'; char_len_++; }

"알기" {
    start(INITIAL);
    if (char_len_ != 1) {
        fail_from_start(char_len_ == 0 ? lexer::ErrorCode::EMPTY_CHAR_LITERAL
                                       : lexer::ErrorCode::CHAR_LITERAL_TOO_LONG);
        return TokenKind::ERR;
    }
    return TokenKind::CHAR16_VAL;
}

(?s:.) {
    int cp = wchr();
    if (cp > 0xFFFF) {
        fail_here(lexer::ErrorCode::CHAR_LITERAL_OUT_OF_RANGE, str());
        start(INITIAL);
        return TokenKind::ERR;
    }
    ch_ = static_cast<char16_t>(cp);
    char_len_++;
}

<<EOF>> {
    fail_from_start(lexer::ErrorCode::UNTERMINATED_CHAR_LITERAL);
    start(INITIAL);
    return TokenKind::ERR;
}
}


<INITIAL> {
"참나" {
    fail_here(lexer::ErrorCode::STRAY_STRING_END);
    return TokenKind::ERR;
}
"알기" {
    fail_here(lexer::ErrorCode::STRAY_CHAR_END);
    return TokenKind::ERR;
}
}

"빼액"[^\n]*    { /* '빼액'부터 줄바꿈 직전까지 모두 소비하고 무시 */ }

"빼애" {tok_begin_ = static_cast<std::uint32_t>(matcher().first()); start(COMMENT);}
<COMMENT>{
"빼액"         {;}// Ignore nasted line comment keyworkd
"애액"        {start(INITIAL);}
"애"+[^애액]* {;} //'애'가 아닌 모든 일반 문자(줄바꿈 포함) 무시
<<EOF>> {
    fail_from_start(lexer::ErrorCode::UNTERMINATED_COMMENT);
    start(INITIAL);
    return TokenKind::ERR;
}
}

"." {return TokenKind::DOT;}

{IDENT} {return TokenKind::IDENTIFIER;}   

[ \t\r\n]+                          { /* 공백 무시 */ ;}
.           { fail_here(lexer::ErrorCode::UNKNOWN_TOK, str());
                return TokenKind::ERR;}
<<EOF>>     {return TokenKind::EOF_TOK;}

%%
 // NOLINTEND
