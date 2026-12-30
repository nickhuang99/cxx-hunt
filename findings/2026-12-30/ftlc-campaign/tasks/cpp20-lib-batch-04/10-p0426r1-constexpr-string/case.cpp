// P0426R1/P1032R1/P0980R1 constexpr std::string (char_traits constexpr, string constexpr ops)
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string.html
// Why: std::string usable entirely in constant evaluation (compile-time string building/validation).
#include <string>
#include <string_view>
#include <cstdio>

constexpr std::string compose_str() {
    std::string s = "abc";
    s += "def";            // abcdef
    s.push_back('!');      // abcdef!
    s.append(3, 'x');      // abcdef!xxx
    s.insert(0, "Z");      // Zabcdef!xxx
    s.erase(1, 2);         // after erase(1,2): Zcdef!xxx; resize(6): Zcdef!; [0]=Q: Qcdef!xx
    s.resize(6);           // after erase(1,2): Zcdef!xxx; resize(6): Zcdef!; [0]=Q: Qcdef!
    s[0] = 'Q';            // Qcdef!
    return s;
}
static_assert(compose_str() == "Qcdef!");
static_assert(compose_str().size() == 6);

constexpr bool compare_and_find() {
    std::string a = "hello";
    std::string b = a;
    b[0] = 'j';
    bool ok = (a < b) && (a.compare("help") < 0) && (a.find("ll") == 2) && (a.rfind('l') == 3);
    a.append(b);
    ok = ok && a.substr(1, 3) == "ell";
    return ok;
}
static_assert(compare_and_find());

constexpr bool traits_test() {
    return std::char_traits<char>::length("abcd") == 4 && std::char_traits<char>::compare("a","b",1) < 0;
}
static_assert(traits_test());

int main() {
    printf("%s %zu %d %d\n", compose_str().c_str(), compose_str().size(), (int)compare_and_find(), (int)traits_test());
    std::string s; s.reserve(100); s.append(100, 'a');
    printf("%zu %d\n", s.size(), (int)(s.capacity() >= 100));
    return 0;
}
