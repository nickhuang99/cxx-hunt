#include <string>
#include <string_view>
#include <iostream>
int main() {
    std::string s = "explicit-op";
    std::string_view sv = s.operator std::string_view();
    std::cout << "m=" << sv << (sv.data() == s.data()) << sv.size() << "\n";
    std::string_view sv2 = static_cast<std::string_view>(s);
    std::cout << "c=" << (sv2 == sv) << "\n";
    std::wstring w = L"wop";
    std::wstring_view wsv = w.operator std::wstring_view();
    std::cout << "w=" << wsv.size() << wsv[0] << "\n";
    std::u16string u16 = u"u16";
    std::u16string_view u16sv = u16;
    std::u32string u32 = U"u32";
    std::u32string_view u32sv = u32;
    std::cout << "u=" << u16sv.size() << u32sv.size() << "\n";
    return 0;
}
