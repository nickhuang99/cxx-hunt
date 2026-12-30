#include <string_view>
#include <string>
#include <functional>
#include <iostream>
#include <unordered_set>
int main() {
    std::string s = "hash-me";
    std::string_view sv = s;
    std::hash<std::string_view> hv;
    std::hash<std::string> hs;
    std::cout << "eq=" << (hv(sv) == hs(s)) << " det=" << (hv(sv) == hv(std::string_view("hash-me"))) << "\n";
    std::wstring w = L"wide-hash";
    std::wstring_view wv = w;
    std::u16string u16 = u"u16h";
    std::u16string_view u16v = u16;
    std::u32string u32 = U"u32h";
    std::u32string_view u32v = u32;
    std::cout << "w=" << (std::hash<std::wstring_view>()(wv) == std::hash<std::wstring>()(w)) << "\n";
    std::cout << "u16=" << (std::hash<std::u16string_view>()(u16v) == std::hash<std::u16string>()(u16)) << "\n";
    std::cout << "u32=" << (std::hash<std::u32string_view>()(u32v) == std::hash<std::u32string>()(u32)) << "\n";
    std::cout << "empty=" << (hv(std::string_view()) == hv(std::string_view("", 0))) << "\n";
    std::unordered_set<std::string_view> set;
    set.insert(sv); set.insert("other"); set.insert(std::string_view("hash-me"));
    std::cout << "set=" << set.size() << set.count("hash-me") << set.count("nope") << "\n";
    std::cout << "diff=" << (hv(std::string_view("a")) != hv(std::string_view("b"))) << "\n";
    return 0;
}
