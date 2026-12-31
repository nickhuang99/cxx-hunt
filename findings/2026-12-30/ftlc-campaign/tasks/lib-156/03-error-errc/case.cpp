#include <system_error>
#include <cerrno>
#include <cstdio>
int main() {
    std::errc e1 = std::errc::invalid_argument, e2 = std::errc::operation_not_permitted;
    printf("%d %d %d\n", (int)(e1 != e2), (int)std::is_error_condition_enum<std::errc>::value,
           (int)(static_cast<int>(std::errc::resource_unavailable_try_again) == EAGAIN));
    return 0;
}
