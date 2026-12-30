#include <system_error>
#include <functional>
#include <cstdio>
int main() {
    std::error_code a = std::make_error_code(std::errc::bad_address);
    std::error_code b = a;
    std::hash<std::error_code> h;
    std::printf("eq=%d same_hash=%d\n", (int)(a == b), (int)(h(a) == h(b)));
    return 0;
}
