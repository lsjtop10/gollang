#include <print>
#include <string>
#include "tokens.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include "lex.yy.h"

namespace utils{
void print(const std::string& str){
  std::print("{}", str);
}

void println(const std::string& str){
  std::println("{}", str);
}
}

int main(){
  auto lexer = ReflexLexer("우호오오 \n 머리 잡아 딸기\n오후우우");

    TokenKind kind = lexer.lex();

    while (kind != TokenKind::EOF_TOK) {
      utils::print(token_kind_to_string(kind));
      kind = lexer.lex();
    }

}
