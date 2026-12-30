#include <string>
#include <functional>
#include <iostream>
#include <unordered_map>
int main() {
    std::string a = "hash-string", b = "hash-string", c = "hash-strinG";
    std::hash<std::string> h;
    std::cout << "eq=" << (h(a) == h(b)) << " diff=" << (h(a) != h(c)) << "\n";
    std::wstring w = L"wide-str";
    std::u16string u16 = u"u16-str";
    std::u32string u32 = U"u32-str";
    std::cout << "w=" << (std::hash<std::wstring>()(w) == std::hash<std::wstring>()(std::wstring(L"wide-str"))) << "\n";
    std::cout << "u16=" << (std::hash<std::u16string>()(u16) == std::hash<std::u16string>()(std::u16string(u"u16-str"))) << "\n";
    std::cout << "u32=" << (std::hash<std::u32string>()(u32) == std::hash<std::u32string>()(std::u32string(U"u32-str"))) << "\n";
    std::cout << "empty=" << (h(std::string()) == h(std::string(""))) << "\n";
    std::unordered_map<std::string, int> m;
    m[a] = 1; m["x"] = 2;
    std::cout << "map=" << m.size() << m["hash-string"] << m.count("x") << "\n";
    std::string withNul("a\0b", 3), withNul2("a\0c", 3);
    std::cout << "nul=" << (h(withNul) != h(withNul2)) << "\n";
    return 0;
}
