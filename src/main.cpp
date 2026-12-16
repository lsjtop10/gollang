#include "tokens.h"
#ifdef _WIN32
#include <windows.h>
#endif

#include "lex.yy.h"


int main(){
  auto lexer = Lexer("우호오오 \n 머리 잡아 딸기\n오후우우");

    Token tok = lexer.lex();
    while (tok.type != TokenType::EOF_TOK) {
        std::cout << TokenToString(tok) << std::endl;
        tok = lexer.lex();
    }

}
