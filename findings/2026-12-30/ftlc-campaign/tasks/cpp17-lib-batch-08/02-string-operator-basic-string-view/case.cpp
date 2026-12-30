#include <string>
#include <string_view>
#include <iostream>
static std::size_t take(std::string_view sv) { return sv.size(); }
static std::string_view pick(std::string_view sv) { return sv; }
int main() {
    std::string s = "converted";
    std::string_view sv = s;                     // implicit
    std::cout << "sz=" << take(s) << (sv.data() == s.data()) << (sv.size() == s.size()) << "\n";
    std::cout << "pick=" << pick(s) << "\n";
    const std::string cs = "const";
    std::cout << "c=" << take(cs) << (cs == std::string_view(cs)) << "\n";
    std::wstring w = L"wide!";
    std::wstring_view wsv = w;
    std::cout << "w=" << wsv.size() << (wsv.data() == w.data()) << "\n";
    std::string empty;
    std::string_view esv = empty;
    std::cout << "e=" << esv.empty() << (esv.data() == empty.data()) << "\n";
    s += "-tail";                                 // view sees mutation
    std::cout << "after=" << sv << "\n";
    return 0;
}
