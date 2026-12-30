#include <string_view>
#include <string>
#include <type_traits>
#include <iostream>
using namespace std::string_view_literals;
int main() {
    static_assert(std::is_same<std::string_view, std::basic_string_view<char>>::value, "alias");
    std::string_view sv = "hello world"sv;
    std::cout << "lit=" << sv.size() << sv.substr(0, 5) << "\n";
    std::cout << "f=" << sv.find("world") << " n=" << (sv.find("zz") == std::string_view::npos)
              << " r=" << sv.rfind('l') << " fo=" << sv.find_first_of("aeiou") << "\n";
    std::cout << "cmp=" << sv.compare(std::string_view("hello world")) << " sub=" << sv.substr(6) << "\n";
    std::string s = "abcdef";
    std::string_view v2 = s;
    v2.remove_prefix(2); v2.remove_suffix(1);
    std::cout << "mod=" << v2 << " " << v2.size() << "\n";
    std::string_view cp = "abcde";
    char out[6] = {0,0,0,0,0,0};
    std::cout << "copy=" << cp.copy(out, 3, 1) << " " << out << "\n";
    std::cout << "len=" << cp.length() << " max=" << (cp.max_size() >= cp.size()) << "\n";
    std::cout << "sub=" << (std::string_view("abcdef").substr(0, 3) == "abc") << "\n";
    std::cout << "range=" << (cp.front() == 'a') << (cp.back() == 'e') << "\n";
    std::cout << "eq=" << (sv == "hello world") << (sv != "hello") << (sv < "hello world!") << "\n";
    return 0;
}
