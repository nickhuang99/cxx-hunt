#include <ios>
#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::make_error_condition(std::io_errc::stream);
    std::printf("val=%d eq=%d\n", ec.value(), (int)(ec == std::make_error_code(std::io_errc::stream)));
    return 0;
}
