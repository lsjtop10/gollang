#ifndef B70063AA_5772_47E9_A9C8_C050ACEA3886
#define B70063AA_5772_47E9_A9C8_C050ACEA3886



#include <memory>
#include <string>
#include <utility>

#include "internal/session/session.h"
#include "internal/tokens.h"
#include "lex.yy.h"

namespace laxer{

    
using Error = int;

struct FileInfo{
    std::string path;
    std::string name;
};

class Lexer {
public:
    static Lexer create(std::reference_wrapper<session::Session> session) {
        auto out = Lexer(session);
        return out;
    }
    
    Token consume();
    Token peek(int ahead);

private:
    std::reference_wrapper<session::Session> session_;

    ReflexLexer reflex_lexer_;
    std::deque<Token> buf_;

    explicit Lexer(const std::reference_wrapper<session::Session> session) :
        session_(session),
        reflex_lexer_(
            ReflexLexer(
                reflex::Input
                (session.get().source.text().data(),
                session.get().source.text().size()))){
        void();
    };

    void fetch(size_t num);
};

}



#endif /* B70063AA_5772_47E9_A9C8_C050ACEA3886 */
