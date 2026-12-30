#include "lexer.h"

#include <cstdint>

#include "internal/session/error.h"

#include "panic.h"
#include "tokens.h"
#include "errors.h"

namespace laxer{

Token Lexer::consume(){
    
    if(buf_.empty()){
        fetch(10);
    }

    const Token tok = buf_.front();
    buf_.pop_front();

    return tok;
}

Token Lexer::peek(const int ahead) {
    if (ahead < 0) {
        util::panic("Cannot peek backward (negative lookahead is prevented).");
    }

    if (static_cast<size_t>(ahead) >= buf_.size()) {
        fetch(static_cast<size_t>(ahead) - buf_.size() + 1 );
    }

    

    return buf_.at(ahead);
}

void Lexer::fetch(const size_t num) {
    for (size_t i = 0; i < num; ++i) {
        TokenKind kind = reflex_lexer_.lex();
        Span span{
            .start = static_cast<uint32_t>(reflex_lexer_.matcher().first()), 
            .end = static_cast<uint32_t>(reflex_lexer_.matcher().last()),
        };

        TokenVal val{};
        session::StringLitID str_id{};
        switch (kind) {
            case TokenKind::INT32_VAL:
                val = std::stoi(reflex_lexer_.text());
                break;
            case TokenKind::INT64_VAL:
                val = std::stoll(reflex_lexer_.text());
                break;
            case TokenKind::CHAR16_VAL:
                val = reflex_lexer_.ch16();
                break;
            case TokenKind::STRING_LITERAL:
                str_id = session_.get().str_pool.intern(
                    reflex_lexer_.take_string_content()
                    );
                val = str_id;
                break;
            case TokenKind::ERR:
                // session_->diagnose.report(span, lexer::format_error_msg(reflex_lexer_.error()));
                session_.get().diagnose.report(span, "test msg");
                val = std::monostate();
                break;
            default:
                val = std::monostate();
                break;
        }

        buf_.push_back(
             Token{
                .type=kind,
                .span=span,
                .val = val,
        });
    }
}

}  // namespace laxer