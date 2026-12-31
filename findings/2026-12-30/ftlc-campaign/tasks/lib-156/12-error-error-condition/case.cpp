#include <system_error>
#include <cstdio>
int main() {
    std::error_condition c1(std::make_error_condition(std::errc::invalid_argument));
    std::error_condition c2;
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    printf("c2=%d eq=%d match=%d cat=%d\n", (int)(c2.value() == 0), (int)(c1 == std::make_error_condition(std::errc::invalid_argument)),
           (int)ec.default_error_condition().category() == (int)(c1.category() == std::generic_category()),
           (int)(c1 == std::make_error_condition(std::errc::invalid_argument)));
    return 0;
}
