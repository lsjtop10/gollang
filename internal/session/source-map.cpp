//
// Created by lsjtop10 on 2026-12-26.
//

#include "source-map.h"

#include <algorithm>

namespace session {

SourceMap SourceMap::create(std::string name, std::string text) {
    auto map = SourceMap(std::move(name), std::move(text));
    map.init();
    return map;
}

void SourceMap::init() {
    size_t pos = 0;
    while ((pos = text_.find('\n', pos)) != std::string_view::npos) {
        line_offsets_.push_back(static_cast<uint32_t>(pos + 1));
        ++pos;
    }
}

std::string_view SourceMap::slice(Span span) const{
    // 1. 범위 초과 방어 (선택 사항이지만 안전을 위해 권장)
    if (span.start > span.end || span.end > text_.size()) {
        return {}; // 또는 panic/assert 처리
    }

    // 2. substr을 통해 복사 없이 뷰(view)만 생성
    return std::string_view(text_).substr(span.start, span.end - span.start);
}


std::pair<int,int> SourceMap::line(const Span span) const {
    if (span.start >= span.end) { return std::pair<int,int>{0,0};}  // 빈 Span(EOF 등) 방어

    const int start_line = locate(span.start).first + 1;
    const int end_line   = locate(span.end - 1).first + 1; // 마지막 포함 문자 기준

    return std::pair<int,int>{
        start_line,
        end_line - start_line + 1
    };
}

std::pair<int,int> SourceMap::byte_col(const Span span) const {
    return std::pair<int,int>{
        locate(span.start).second + 1,
        span.end - span.start
    };
}
int count_runes(std::string_view str_view) {
    int count = 0;
    for (unsigned char ch : str_view) {
        // 상위 2비트(1100'0000)만 뽑았을 때, 후속 바이트 패턴(1000'0000)이 아니면 카운트
        if ((ch & 0b1100'0000) != 0b1000'0000) {
            ++count;
        }
    }
    return count; // 반환문 추가
}

// 반환값: {시작 룬 컬럼(1-based), 길이}
std::pair<int, int> SourceMap::rune_col(Span span) const {
    
    // 1. span.start가 속한 줄의 시작 바이트 오프셋
    const size_t line_idx = locate(span.start).first;
    const size_t line_start_byte = line_offsets_[line_idx];

    // 2. 줄 시작부터 span.start까지의 룬 개수 = 시작 룬 컬럼
    std::string_view prefix_view = std::string_view(text_).substr(
        line_start_byte,
        span.start - line_start_byte
    );
    int start_col = count_runes(prefix_view);

    // 3. span 내부의 룬 개수를 더해 끝 컬럼 계산 (반열린 구간 [start, end) 기준)
    std::string_view span_view = std::string_view(text_).substr(
        span.start,
        span.end - span.start
    );
    int cols = count_runes(span_view);

    return {start_col + 1, cols};
}


// 반환값: 0-based line, 0-based col}
std::pair<int, int> SourceMap::locate(size_t offset) const {
    // offset보다 큰 첫 번째 줄 시작점을 찾음
    auto it = std::ranges::upper_bound(line_offsets_, offset);

    // 바로 이전 원소가 현재 offset이 속한 줄의 시작점
    const size_t line_idx = static_cast<size_t>(std::distance(line_offsets_.begin(), it)) - 1;
    const size_t line_start = line_offsets_.at(line_idx);

    int line_num = static_cast<int>(line_idx);
    int col_num  = static_cast<int>(offset - line_start);

    return {line_num, col_num};
}
// 빈 Span(EOF 등) 방어
}  // namespace session
