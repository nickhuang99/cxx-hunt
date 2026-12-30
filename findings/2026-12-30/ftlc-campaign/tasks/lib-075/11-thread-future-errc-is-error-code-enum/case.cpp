#include <future>
#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::future_errc::broken_promise;
    std::printf("t=%d v=%d\n", (int)std::is_error_code_enum<std::future_errc>::value, ec.value());
    return 0;
}
