#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    printf("ec=%d cat=%d val=%d\n", (int)(ec != std::error_code()), (int)(ec.category() == std::generic_category()),
           (int)(ec == std::make_error_code(std::errc::invalid_argument)));
    return 0;
}
