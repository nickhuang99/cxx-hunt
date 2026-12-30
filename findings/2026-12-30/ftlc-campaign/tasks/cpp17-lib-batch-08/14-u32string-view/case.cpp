#include <string_view>
#include <string>
#include <type_traits>
#include <iostream>
using namespace std::string_view_literals;
int main() {
    static_assert(std::is_same<std::u32string_view, std::basic_string_view<char32_t>>::value, "alias");
    std::u32string s = U"hello";
    std::u32string_view v = s;
    std::cout << "sz=" << v.size() << " sub=" << v.substr(1, 3).size() << " f=" << unsigned(v[0]) << "\n";
    std::cout << "u32lit=" << U"lit"sv.size() << "\n";
    return 0;
}
