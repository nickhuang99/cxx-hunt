#include <system_error>
#include <functional>
#include <cstdio>
int main() {
    std::error_code a = std::make_error_code(std::errc::invalid_argument);
    std::error_code b = std::make_error_code(std::errc::invalid_argument);
    std::error_code c = std::make_error_code(std::errc::out_of_range);
    std::hash<std::error_code> h;
    printf("same=%d diff=%d\n", (int)(h(a) == h(b)), (int)(h(a) != h(c)));
    return 0;
}
