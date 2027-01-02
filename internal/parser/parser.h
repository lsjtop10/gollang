//
// Created by lsjtop10 on 2026-12-30.
//

#ifndef GOLLANG_PARSER_H
#define GOLLANG_PARSER_H

#include "internal/lexer/lexer.h"
#include "internal/ast.h"

namespace parser {

class Parser {
public:
    Parser create(session::Session session);
    std::vector<Ast> parse(session::Session session);

private:
    laxer::Lexer lexer_;

};

}
#endif  // GOLLANG_PARSER_H
