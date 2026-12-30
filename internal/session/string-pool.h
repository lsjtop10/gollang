#ifndef F8F7D724_82D1_48C2_A736_54FE89E603E7
#define F8F7D724_82D1_48C2_A736_54FE89E603E7

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <deque>
#include <unordered_map>

namespace session{
    struct StringLitID {uint32_t val;};

class StringPool{
public:

    // 문자열 참조만 일시적으로 반환. 소유권이 넘어가지 않음에 주의
    [[nodiscard]] std::string_view lookup(StringLitID lit_id) const;

    // 등록하면 이제부터는 Pool 소속.
    // 이미 있는 문자열이면 새로 생성하지 않고 이전에 존재하는 값 반환.
    StringLitID intern(std::string input);

    // 이미 있는 문자열이면 새로 생성하지 않고 이전에 존재하는 값 반환.
    StringLitID intern(std::string_view input);
private:

    std::deque<std::string> storage_;
    std::unordered_map<std::string_view, StringLitID> index_map_;
};
}
#endif /* F8F7D724_82D1_48C2_A736_54FE89E603E7 */
