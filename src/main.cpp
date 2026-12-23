#include <print>
#include <string>
#include "tokens.h"

#ifdef _WIN32
#include <windows.h>
#endif

#include "lex.yy.h"

namespace utils{
void printstr(const std::string& str){
  std::print("{}", str);
}

void printstrln(const std::string& str){
  std::println("{}", str);
}
}

int main(){

    
}
