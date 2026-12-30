// insert_or_assign (map, page row 2): insert-or-overwrite semantics, hint overloads,
// no default construction of mapped_type, mapped_type must be copy/move-assignable.
#include <cstdio>
#include <map>
#include <string>
#include <type_traits>
struct NoDef { int v; NoDef(int x) : v(x) {} };
int main() {
    std::map<int, NoDef> m;
    auto r = m.insert_or_assign(1, NoDef(5));           // insert path: value_type(k, obj)
    static_assert(std::is_same_v<decltype(r.second), bool>);
    auto r2 = m.insert_or_assign(1, NoDef(6));          // assign path: mapped = obj
    auto h = m.insert_or_assign(m.begin(), 2, NoDef(7));
    printf("r=%d r2=%d v=%d h=%d hv=%d size=%zu\n", (int)r.second, (int)r2.second, m.find(1)->second.v, (int)h->first, h->second.v, m.size());
    const NoDef* before = &m.find(1)->second;
    m.insert_or_assign(1, NoDef(8));
    printf("same_addr=%d v=%d\n", (int)(before == &m.find(1)->second), m.find(1)->second.v);
    // assignable mapped_type with a non-trivial assignment is really assigned
    std::map<int, std::string> s;
    s.insert_or_assign(1, std::string(100, 'a'));
    s.insert_or_assign(1, "short");
    printf("s=%s size=%zu\n", s[1].c_str(), s.size());
    return 0;
}
