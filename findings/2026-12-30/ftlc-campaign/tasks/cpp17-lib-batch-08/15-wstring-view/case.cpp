#include <string_view>
#include <string_view>
#include <string>
#include <type_traits>
#include <iostream>
using namespace std::string_view_literals;
int main() {
    static_assert(std::is_same<std::wstring_view, std::basic_string_view<wchar_t>>::value, "alias");
    std::wstring s = L"hello";
    std::wstring_view v = s;
    std::cout << "sz=" << v.size() << " sub=" << v.substr(1, 3).size() << " f=" << int(v[0]) << "\n";
    std::cout << "wlit=" << L"lit"sv.size() << "\n";
    return 0;
}
