%top{
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

%}

%option unicode

DIGIT  [0-9]
NUMBER  {DIGIT}{DIGIT}*
DECIMAL ("."{NUMBER})|({NUMBER}("."{NUMBER}?)?)
REAL    {DECIMAL}([eE][+-]?{NUMBER})?

%%


"우호우우"                          { std::cout << "블록 시작" << std::endl;}
"오후우우"                          { std::cout << "블록 끝" << std::endl;}


"머리"|"왼손"|"오른손"|"왼발"|"오른발"  { std::cout << "변수명: " << text() << std::endl;}
"잡아"                                   {std::cout << "할당연산자" << text() << std::endl;}

"두리안"                            { std::cout << "불리언 타입" << std::endl;}
"딸기"                              {std::cout << "문자열 타입" << std::endl;}
"바나나" {std::cout << "i32 타입";}
"수박" {std::cout << "f32 타입";}
"참외" {std::cout << "i64 타입";}
"멜론" {std::cout << "f64 타입";}

[ \t\r\n]+                          { /* 공백 무시 */ }
.                                   { std::cout << "기타: " << text() << std::endl;}
<<EOF>>     {std::cout << "파일 끝"; return 0;}

%%
