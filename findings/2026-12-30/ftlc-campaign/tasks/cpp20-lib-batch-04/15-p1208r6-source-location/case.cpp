// P1208R6 std::source_location
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/source_location.html
// Why: capture file/line/column/function of the call site as a defaulted parameter (replacing __FILE__/__LINE__ macros).
#include <source_location>
#include <string_view>
#include <cstdint>
#include <type_traits>
#include <cstdio>
#include <cstring>

void log(const char* msg, const std::source_location loc = std::source_location::current()) {
    std::string_view f = loc.file_name();
    const char* base = std::strrchr(loc.file_name(), '/');
    base = base ? base + 1 : loc.file_name();
    printf("%s|line=%u|col_pos=%d|func_nonempty=%d|fname_end=%c\n",
           msg, loc.line(), (int)(loc.column() > 0), (int)(std::string_view(loc.function_name()).size() > 0), f.back());
    (void)base;
}

static_assert(std::is_same_v<decltype(std::source_location::current().line()), std::uint_least32_t>);

int main() {
    auto loc = std::source_location::current();
    printf("main_line_ok=%d col_ok=%d\n", (int)(loc.line() > 0), (int)(loc.column() > 0));
    log("a");
    log("b", std::source_location::current());   // explicit passed at call site should be the call line
    constexpr std::source_location cl = std::source_location::current();
    static_assert(cl.line() > 0);
    printf("constexpr=%d\n", (int)(cl.line() > 0));
    // same location from a copy / default-constructed: default has line()==0 (C++20 allows default ctor only via current? check)
    return 0;
}
