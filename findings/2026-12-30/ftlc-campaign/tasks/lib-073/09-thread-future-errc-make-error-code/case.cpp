#include <future>
#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::make_error_code(std::future_errc::broken_promise);
    std::printf("v=%d cat=%d\n", ec.value(), (int)(ec.category() == std::future_category()));
    return 0;
}
