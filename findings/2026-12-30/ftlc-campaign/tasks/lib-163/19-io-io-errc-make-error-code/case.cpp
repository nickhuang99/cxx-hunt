#include <ios>
#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::make_error_code(std::io_errc::stream);
    std::printf("val=%d cat=%s msg=%s\n", ec.value(), ec.category().name(), ec.message().c_str());
    return 0;
}
