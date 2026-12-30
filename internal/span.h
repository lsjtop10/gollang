#ifndef C78A11FB_DF4D_472A_BCBD_4B66BC89500C
#define C78A11FB_DF4D_472A_BCBD_4B66BC89500C

#include <algorithm>
#include <cstdint>

struct Span{


    //닫힌 구간 [start, end]에서는 start == end일 때 길이가 1이므로 "길이가 0인 지점(EOF 토큰, 에러 커서)"을 표현하려면
    //end = start - 1 같은 기형적인 값을 써야 한다. 그러므로 반열린 구간으로 설계하면 길이가 0인 토큰도 무리 없이 표현 가능하다.
    // [start, end) 반열린 구간 (단위: 바이트)
    uint32_t start{}; // 포함 (inclusive)
    uint32_t end{};   // 미포함 (exclusive)

    [[nodiscard]] constexpr uint32_t len() const noexcept {
        return end - start;
    }

    [[nodiscard]] constexpr bool empty() const noexcept {
        return start == end;
    }
    
    static constexpr Span merge(const Span& a, const Span& b) noexcept {
        return Span{
            .start=std::min(a.start, b.start),
            .end=std::max(a.end, b.end),
        };
    }
};

#endif /* C78A11FB_DF4D_472A_BCBD_4B66BC89500C */
