#ifndef F1AC35C4_8F50_4628_8A4D_AF0A6E879702
#define F1AC35C4_8F50_4628_8A4D_AF0A6E879702

#include <cstdlib>
#include <print>           // C++23 (C++20이라면 <format> + std::fwrite 조합 사용)
#include <source_location>
#include <stacktrace>
#include <string_view>

namespace util {

#if defined(_MSC_VER)
    #define PANIC_TRAP() __debugbreak()
#elif defined(__clang__) || defined(__GNUC__)
    #define PANIC_TRAP() __builtin_trap()
#else
    #define PANIC_TRAP() std::abort()
#endif

[[noreturn]] inline void panic(
    std::string_view message,
    const std::source_location& loc = std::source_location::current(),
    const std::stacktrace trace = std::stacktrace::current()
) noexcept {
    // C++23 std::println은 힙 할당 없이 stderr에 직접 포맷팅 출력 가능
    std::println(
        stderr,
        "\n[PANIC] {}\n  --> {}:{}:{} ({}) \n\nStack Trace:\n{}",
        message,
        loc.file_name(),
        loc.line(),
        loc.column(),
        loc.function_name(),
        trace
    );
    std::fflush(stderr);

    PANIC_TRAP();
    std::abort();
}
}

#endif /* F1AC35C4_8F50_4628_8A4D_AF0A6E879702 */
