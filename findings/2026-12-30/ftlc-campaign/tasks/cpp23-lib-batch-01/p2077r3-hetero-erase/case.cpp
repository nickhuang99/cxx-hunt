// P2077R3 Heterogeneous erasure overloads for associative containers
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <cstdio>
struct Cmp {
    using is_transparent = void;
    bool operator()(const std::string& a, const std::string& b) const { return a < b; }
    bool operator()(const std::string& a, std::string_view b) const { return a < b; }
    bool operator()(std::string_view a, const std::string& b) const { return a < b; }
    bool operator()(std::string_view a, std::string_view b) const { return a < b; }
};
int main() {
    std::map<std::string, int, Cmp> m{{"a", 1}, {"bb", 2}, {"ccc", 3}};
    std::string_view k = "bb";
    std::printf("%d\n", (int)m.erase(k));
    std::set<std::string, Cmp> s{"x", "yy", "zzz"};
    std::printf("%d\n", (int)s.erase(std::string_view("yy")));
    std::printf("%d %d\n", (int)m.size(), (int)s.size());
    // ordinary key type still works
    std::printf("%d\n", (int)m.erase(std::string("a")));
}
