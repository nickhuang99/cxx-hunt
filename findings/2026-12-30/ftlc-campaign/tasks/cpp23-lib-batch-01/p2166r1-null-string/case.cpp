// P2166R1 Prohibiting std::basic_string and std::basic_string_view construction from nullptr
#include <string>
#include <string_view>
#include <type_traits>
#include <cstdio>
int main() {
    static_assert(!std::is_constructible_v<std::string, std::nullptr_t>);
    static_assert(!std::is_constructible_v<std::string_view, std::nullptr_t>);
    static_assert(!std::is_convertible_v<std::nullptr_t, std::string_view>);
    // and a null char* at runtime is UB; compile-time only check
    std::string s("ok");
    std::printf("%d\n", (int)s.size());
}
