#include <string_view>
#include <string_view>
#include <string>
#include <type_traits>
#include <iostream>
using namespace std::string_view_literals;
int main() {
    static_assert(std::is_same<std::u16string_view, std::basic_string_view<char16_t>>::value, "alias");
    std::u16string s = u"hello";
    std::u16string_view v = s;
    std::cout << "sz=" << v.size() << " sub=" << v.substr(1, 3).size() << " f=" << int(v[0]) << "\n";
    std::cout << "u16lit=" << u"lit"sv.size() << "\n";
    return 0;
}
