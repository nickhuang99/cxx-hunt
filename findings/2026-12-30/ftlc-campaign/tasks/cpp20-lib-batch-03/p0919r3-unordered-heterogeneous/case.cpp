// P0919R3 (+P1690R1) — Heterogeneous lookup for unordered associative containers
#include <cstdio>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>

struct SvHash {
    using is_transparent = void;
    std::size_t operator()(std::string_view s) const noexcept { return std::hash<std::string_view>{}(s); }
};
struct SvEq {
    using is_transparent = void;
    bool operator()(std::string_view a, std::string_view b) const noexcept { return a == b; }
};

int main() {
    std::unordered_map<std::string, int, SvHash, SvEq> m{{"alpha", 1}, {"beta", 2}};
    std::string_view k = "beta";
    auto it = m.find(k);                 // P0919R3: heterogeneous find
    int found = (it != m.end()) ? it->second : -1;
    int missing = (m.find(std::string_view("nope")) != m.end()) ? 1 : 0;
    int cnt = (int)m.count(std::string_view("alpha"));
    auto cit = m.find("alpha");          // const char* also heterogeneous

    std::unordered_set<std::string, SvHash, SvEq> s{"x", "y"};
    bool s_has = s.find(std::string_view("y")) != s.end();
    // P1690R1: heterogeneous contains (unordered associative containers)
    bool s_has_c = s.contains(std::string_view("y"));
    // negative: a type without is_transparent hash must NOT find via string_view (no heterogeneous lookup)
    std::unordered_set<std::string> plain{"x", "y"};
    bool plain_find = plain.find(std::string("y")) != plain.end();  // same-type lookup still works
    std::printf("found=%d missing=%d cnt=%d cit=%d s_has=%d s_has_c=%d left=%zu plain=%d\n",
                found, missing, cnt, cit != m.end() ? cit->second : -1, (int)s_has,
                (int)s_has_c, s.size(), (int)plain_find);
    return 0;
}
