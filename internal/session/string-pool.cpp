#include <optional>
#include <string>
#include <string_view>


#include "string-pool.h"

namespace session {
// 문자열 참조만 일시적으로 반환
std::string_view StringPool::lookup(StringLitID lit_id) const{
    if (lit_id.val >= storage_.size()) {
        return std::string_view{};
    }

    return this->storage_.at(lit_id.val);
}


StringLitID StringPool::intern(std::string input) {
    auto str_in = std::move(input);

    // 새 ID 발급 및 storage_에 소유권 이동
    auto new_id = StringLitID{static_cast<uint32_t>(storage_.size())};
    storage_.push_back(std::move(str_in));

    // 반드시 storage_에 안착한 문자열(storage_.back())을 키로 등록!
    // (val은 이미 move되어 비어있으므로 val을 키로 넣으면 절대 안 됨)
    index_map_.emplace(storage_.back(), new_id);

    return new_id;
}

// 내부 스토리지로 복사.
StringLitID StringPool::intern(std::string_view input) {
    // string view에서 string 생성
    auto str_in = std::string(input);
    return intern(std::move(str_in));
}

}  // namespace session
