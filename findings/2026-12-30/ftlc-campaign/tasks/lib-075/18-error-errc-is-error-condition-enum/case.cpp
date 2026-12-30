#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::errc::permission_denied;
    std::printf("t=%d v=%d\n", (int)std::is_error_condition_enum<std::errc>::value, ec.value());
    return 0;
}
