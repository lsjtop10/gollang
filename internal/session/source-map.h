#ifndef C2D70D2E_E0CA_4510_9F96_B43B4FC40A0A
#define C2D70D2E_E0CA_4510_9F96_B43B4FC40A0A

#include <lex.yy.h>

#include <string>

#include "internal/span.h"

namespace session{
    class SourceMap{
    public:
        static SourceMap create(std::string name, std::string text);

        [[nodiscard]] std::string_view  file_name() const{
            return name_;
        }

        [[nodiscard]] std::string_view text() const {
            return text_;
        }

        [[nodiscard]] std::string_view slice( Span span) const;

        // returns a pair of 1-based num of the start line and num of the lines.
        [[nodiscard]] std::pair<int,int> line(Span span) const;

        [[nodiscard]] std::pair<int,int> byte_col(Span span) const;
        //
        [[nodiscard]] std::pair<int,int> rune_col(Span span) const;



    private:

        SourceMap(std::string name, std::string text) :
        name_(std::move(name)),
        text_(std::move(text)){};

        void init();

        [[nodiscard]] std::pair<int, int> locate(size_t offset) const;

        std::string name_;
        std::string text_;
        std::vector<size_t> line_offsets_;
    };

    }  // namespace session
#endif /* C2D70D2E_E0CA_4510_9F96_B43B4FC40A0A */
