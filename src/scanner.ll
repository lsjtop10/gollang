%top{
#include <iostream>
#include "tokens.h"

%}

%option unicode  token-type="Token"

DIGIT  [0-9]
NUMBER  {DIGIT}{DIGIT}*
DECIMAL ("."{NUMBER})|({NUMBER}("."{NUMBER}?)?)
REAL    {DECIMAL}([eE][+-]?{NUMBER})?

%%

"우호오오"                          { return CreateToken(TokenType::BLOCK_START, std::string_view(text(), size()));}
"오후우우"                          { return CreateToken(TokenType::BLOCK_END, std::string_view(text(), size()));}

// DIGIT
// DECIMAL
// REAL
"된장" {}
"똥" {}
// "뚜아"
// "알기"
// "뭐"
// "참나"


"줄서" {}
"잡아"   {}                              
"저리가" {}

"머리"|"왼손"|"오른손"|"왼발"|"오른발"  {}

"툭" {}
"냠냠" {}
"꽈악" {}
"쫘악" {}
"쪼가리" {}

"지랄" {}
"너도" {}
"아님말고" {}
"싸웠냐" {}

"털지랄" {}
"털너도" {}
"털아님말고" {}
"털싸웠냐" {}
"우영차" {}
"오영차" {}

"이김" {}
"털림" {}
"덤빔" {}
"쫄았음" {}
"딱" {}
"쾅" {}

"두리안"                            {}
"딸기"                              {}
"바나나" {}
"수박" {}
"참외" {}
"멜론" {}

"바꾸자" {}

"찍먹" {}
"우웩" {}
"또" {}


"굴러" {}
"메롱" {}
"돔황챠" {}

"동생" {}
"심부름" {}
"바쳐" {}

"가족" {}

[ \t\r\n]+                          { /* 공백 무시 */ }
.                                   {}
<<EOF>>     {return CreateToken(TokenType::EOF_TOK, std::string_view{});}

%%
