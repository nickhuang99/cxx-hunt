#include <future>
#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::make_error_condition(std::future_errc::future_already_retrieved);
    std::printf("v=%d eq=%d\n", ec.value(),
                (int)(ec == std::make_error_code(std::future_errc::future_already_retrieved)));
    return 0;
}
