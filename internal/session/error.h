#ifndef E3A8A3ED_A15F_4FC4_917F_4167ABFFC06B
#define E3A8A3ED_A15F_4FC4_917F_4167ABFFC06B

#include <string>
#include <vector>

#include "source-map.h"
#include "internal/span.h"

namespace session{

struct Error{
    SourceMap* source{};
    Span span;
    std::string msg;
};

// Diagnose context는 sourcemap과 한 session으로 묶이므로
// 따로 source map을 공유하지는 않음.
class DiagnoseContext{
public:
    void report(Span span, std::string msg);
    [[nodiscard]] bool has_errors() const;
private:
    std::vector<Error> err_buf_;
};
}
#endif /* E3A8A3ED_A15F_4FC4_917F_4167ABFFC06B */
