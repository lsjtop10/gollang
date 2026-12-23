%top{
// NOLINTBEGIN
#include "tokens.h"
#include <print>
%}


%class{
public:
    std::string err_msg(){return err_msg_;}
    int err_line(){return err_line_;}
    int err_col(){return err_col_;}

    std::string string_content(){
        return string_content_;
    }

private:
    std::string err_msg_;
    int err_line_ = 0;
    int err_col_ = 0;

    std::string string_content_;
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
"쫘악" {return TokenKind::DEV_OP;}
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
"오영차" {return TokenKind::R_SHIPT_OP;}

"이김" {return TokenKind::GT_OP;}
"털림" {return TokenKind::LESS_OP;}
"덤빔" {return TokenKind::GT_EQ_OP;}
"쫄았음" {return TokenKind::LESS_EQ_OP;}

"딱" {return TokenKind::EQUL_OP;}
"쾅" {return TokenKind::NOT_EQUL_OP;}

"두리안" {return TokenKind::BOOL_TYPE;}
"딸기"   {return TokenKind::CHAR16_TYPE;}
"바나나" {return TokenKind::INT32_TYPE;}
"수박"   {return TokenKind::FLOAT32_TYPE;}
"참외"   {return TokenKind::INT64_TYPE;}
"멜론"   {return TokenKind::FLOAT64_TYPE;}

"바꾸자" {return TokenKind::TYPE_CONVERTION_OP;}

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
    string_content_.clear();
    start(SC_STRING);
}
<SC_STRING>{
"참나"  {start(INITIAL); return TokenKind::STRING_LITERAL;}
"헉깡"   { string_content_ += '\0'; }
"헉쾅"   { string_content_ += '\n'; }
"헉퐚"  { string_content_ += '\t'; }
"헉슑"  { string_content_ += '\r'; }

"헉헉" { string_content_ += "헉"; }
"헉뭐" { string_content_ += "뭐"; }

"헉참나" { string_content_ += "헉참나"; }

"헉뚜아" { string_content_ += "헉뚜아"; }
"헉알기" { string_content_ += "헉알기"; }

<<EOF>> {
    /* error: unterminated string */
    err_line_ = lines();
    err_col_ = columns();
    start(INITIAL);
    return TokenKind::ERR;
}
.      { string_content_ += text(); }

}

"뚜아!알기" {return TokenKind::ERR;}

"뚜아!" {
    string_content_.clear();
    start(SC_CHAR);
}
<SC_CHAR>{
"헉깡"   { string_content_ += '\0'; }
"헉쾅"   { string_content_ += '\n'; }
"헉퐚"  { string_content_ += '\t'; }
"헉슑"  { string_content_ += '\r'; }

"헉헉" { string_content_ += "헉"; }
"헉뭐" { string_content_ += "뭐"; }

"알기" {
        return TokenKind::CHAR16_VAL;
    }

.    { string_content_ += text(); }

<<EOF>> {
    /* error: unterminated string */
    err_line_ = lines();
    err_col_ = columns();
    start(INITIAL);
    return TokenKind::ERR;
}

}

"빼애" {start(COMMENT);}
<COMMENT>{
"빼액"         {;}// Ignore nasted line comment keyworkd
"애액"        {start(INITIAL);}
"애"+[^애액]* {;} //'애'가 아닌 모든 일반 문자(줄바꿈 포함) 무시
<<EOF>> {
    start(INITIAL);
    err_line_ = lines();
    err_col_ = columns();
    return TokenKind::ERR;
}
}

"." {return TokenKind::DOT;}

{IDENT} {return TokenKind::IDENTIFIER;}   

[ \t\r\n]+                          { /* 공백 무시 */ ;}
.           {return TokenKind::UNKNOWN;}
<<EOF>>     {return TokenKind::EOF_TOK;}

%%

 // NOLINTEND
