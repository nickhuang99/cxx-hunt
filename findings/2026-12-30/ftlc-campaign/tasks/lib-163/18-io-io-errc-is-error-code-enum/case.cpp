#include <ios>
#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::io_errc::stream;   // implicit via is_error_code_enum
    std::printf("t=%d ec=%d\n", (int)std::is_error_code_enum<std::io_errc>::value, ec.value());
    return 0;
}
