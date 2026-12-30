#include <system_error>
#include <cerrno>
#include <cstdio>
int main() {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    std::printf("v=%d eq_einval=%d cat=%s\n", ec.value(), (int)(ec.value() == EINVAL),
                ec.category().name());
    return 0;
}
