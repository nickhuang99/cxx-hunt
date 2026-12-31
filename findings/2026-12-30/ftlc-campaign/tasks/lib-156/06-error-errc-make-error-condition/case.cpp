#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::make_error_condition(std::errc::invalid_argument);
    std::error_code code = std::make_error_code(std::errc::invalid_argument);
    printf("eq=%d cat=%d cond=%d\n", (int)(code == ec), (int)(ec.category() == std::generic_category()),
           (int)(ec == std::make_error_condition(std::errc::invalid_argument)));
    return 0;
}
