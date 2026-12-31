#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    printf("%d %d\n", ec.value(), (int)(ec.category() == std::generic_category()));
    return 0;
}
