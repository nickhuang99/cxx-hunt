import os
HERE = os.path.dirname(os.path.abspath(__file__))
F = {}

F['01-deque-deduction-guides'] = {
'case.cpp': r'''// std::deque deduction guides (C++17, P0433R2). cppreference container/deque/deduction_guides: guide (1)
// (InputIt, InputIt, Alloc = Alloc()) -> deque<iter-value-type, Alloc>; guide (2) from_range is C++23.
#include <deque>
#include <vector>
#include <list>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::deque g1(v.begin(), v.end());
    static_assert(std::is_same_v<decltype(g1), std::deque<int>>);
    std::deque g2(v.begin(), v.end(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(g2), std::deque<int>>);
    std::list<int> l{4, 5};
    std::deque g3(l.begin(), l.end());
    static_assert(std::is_same_v<decltype(g3), std::deque<int>>);
    // cppreference note: list-initialization phase 1 picks initializer_list ctor -> deque<iterator>
    std::deque y{v.begin(), v.end()};
    static_assert(std::is_same_v<decltype(y), std::deque<std::vector<int>::iterator>>);
    printf("sz=%zu %zu %zu %zu\n", g1.size(), g2.size(), g3.size(), y.size());
    return 0;
}
''',
'probe_from_range.cpp': r'''// C++23 P1206R7: deque(std::from_range, R&&, Alloc = Alloc()) deduction guide (since C++23)
#include <deque>
#include <vector>
int main() { std::vector<int> v{1, 2}; std::deque d(std::from_range, v); return (int)d.size(); }
''',
'probe_size_ctor.cpp': r'''// guide-less CTAD: std::deque d(3) must not deduce (no guide with a single size argument)
#include <deque>
#include <type_traits>
int main() { std::deque d(3); return (int)std::is_same_v<decltype(d), std::deque<int>>; }
''',
'repro_min.cpp': r'''// C++23 from_range guide visible under -std=c++17 (same __FTL_SEQ_GUIDES macro as list/forward_list)
#include <deque>
#include <vector>
int main() { std::vector<int> v{1, 2}; std::deque d(std::from_range, v); return (int)d.size(); }
''',
}

F['02-unordered-set-extract'] = {
'case.cpp': r'''// std::unordered_set::extract (C++17, P0083R3). cppreference unordered_set/extract: (1) extract(const_iterator)
// (2) extract(const key_type&) (since C++17); (3) template<class K> extract(K&&) is C++23 (P2077R3).
#include <unordered_set>
#include <string>
#include <memory>
#include <cstdio>
int main() {
    std::unordered_set<std::string> s{"alpha", "beta", "gamma"};
    auto nh = s.extract("beta");                       // (2) key overload
    nh.value() = "beta2";                              // node key is mutable
    auto r = s.insert(std::move(nh));
    printf("re=%d sz=%zu has=%d\n", (int)r.inserted, s.size(), (int)s.count("beta2"));
    auto none = s.extract("zzz");                      // missing key -> empty node
    printf("none=%d sz=%zu\n", (int)none.empty(), s.size());
    auto it = s.find("alpha");
    auto nh2 = s.extract(it);                          // (1) const_iterator overload
    printf("nh2=%d empty=%d sz=%zu\n", (int)nh2.empty(), (int)nh2.empty(), s.size());
    // move-only node_type and reinsertion into another set
    std::unordered_set<int> a{1, 2}, b{9};
    auto n = a.extract(2);
    b.insert(std::move(n));
    printf("a=%zu b=%zu b2=%d\n", a.size(), b.size(), (int)b.count(2));
    return 0;
}
''',
'probe_het_extract.cpp': r'''// C++23 P2077R3 heterogeneous extract(K&&) (since C++23): transparent hash/eq
#include <unordered_set>
#include <string>
#include <string_view>
struct H { std::size_t operator()(const std::string& s) const { return s.size(); }
           std::size_t operator()(std::string_view s) const { return s.size(); }
           using is_transparent = void; };
struct E { bool operator()(const std::string& a, const std::string& b) const { return a == b; }
           bool operator()(const std::string& a, std::string_view b) const { return a == b; }
           bool operator()(std::string_view a, const std::string& b) const { return a == b; }
           using is_transparent = void; };
int main() { std::unordered_set<std::string, H, E> s{"a"}; auto nh = s.extract(std::string_view("a")); return (int)nh.empty(); }
''',
'neg1.cpp': r'''// erase(key) is NOT a member; erase(iterator) returns iterator. extract() of a wrong overload: extract(1,2) must fail.
#include <unordered_set>
int main() { std::unordered_set<int> s{1}; auto n = s.extract(1, 2); (void)n; return 0; }
''',
'repro_min.cpp': r'''#include <unordered_set>
#include <string>
#include <string_view>
struct H { std::size_t operator()(const std::string& s) const { return s.size(); }
           std::size_t operator()(std::string_view s) const { return s.size(); }
           using is_transparent = void; };
struct E { bool operator()(const std::string& a, const std::string& b) const { return a == b; }
           bool operator()(const std::string& a, std::string_view b) const { return a == b; }
           bool operator()(std::string_view a, const std::string& b) const { return a == b; }
           using is_transparent = void; };
int main() { std::unordered_set<std::string, H, E> s{"a"}; auto nh = s.extract(std::string_view("a")); return (int)nh.empty(); }
''',
}

F['03-unordered-set-merge'] = {
'case.cpp': r'''// std::unordered_set::merge (C++17, P0083R3). cppreference unordered_set/merge: (1),(2) same key_type only.
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_set<int> a{1, 2, 3}, b{3, 4, 5};
    a.merge(b);                                        // duplicates stay in source
    printf("a=%zu b=%zu has=%d,%d,%d\n", a.size(), b.size(), (int)a.count(1), (int)a.count(4), (int)b.count(3));
    a.merge(std::move(b));                             // rvalue source
    printf("a2=%zu b2=%zu\n", a.size(), b.size());
    a.merge(a);                                        // self-merge is a no-op
    printf("self=%zu\n", a.size());
    // node handle moved between sets, contents really transfer
    std::unordered_set<int> c{7}, d;
    d.merge(c);
    printf("c=%zu d=%zu d7=%d\n", c.size(), d.size(), (int)d.count(7));
    return 0;
}
''',
'neg1.cpp': r'''// merge() with an incompatible source container (different key_type) must not be callable (C++17 [unord.req])
#include <unordered_set>
int main() { std::unordered_set<int> a{1}; std::unordered_set<long> b{2L}; a.merge(b); return (int)a.size(); }
''',
'repro_min.cpp': r'''#include <unordered_set>
int main() { std::unordered_set<int> a{1}; std::unordered_set<long> b{2L}; a.merge(b); return (int)a.size(); }
''',
}

F['04-unordered-set-deduction-guides'] = {
'case.cpp': r'''// std::unordered_set deduction guides (C++17, P0433R2). cppreference unordered_set/deduction_guides (1)-(6) since C++17.
#include <unordered_set>
#include <vector>
#include <functional>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::unordered_set g1(v.begin(), v.end());
    static_assert(std::is_same_v<decltype(g1), std::unordered_set<int>>);
    std::unordered_set g2{4, 5};
    static_assert(std::is_same_v<decltype(g2), std::unordered_set<int>>);
    std::unordered_set g3(v.begin(), v.end(), 16u, std::hash<int>(), std::equal_to<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(g3), std::unordered_set<int>>);
    std::unordered_set g4(v.begin(), v.end(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(g4), std::unordered_set<int>>);
    std::unordered_set g5({1, 2, 3}, 8u, std::hash<int>(), std::equal_to<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(g5), std::unordered_set<int>>);
    printf("sz=%zu %zu %zu %zu %zu\n", g1.size(), g2.size(), g3.size(), g4.size(), g5.size());
    return 0;
}
''',
'probe_from_range.cpp': r'''// C++23 P1206R7 from_range guides (7)-(10) (since C++23)
#include <unordered_set>
#include <vector>
int main() { std::vector<int> v{1, 2}; std::unordered_set s(std::from_range, v); return (int)s.size(); }
''',
'repro_min.cpp': r'''#include <unordered_set>
#include <vector>
int main() { std::vector<int> v{1, 2}; std::unordered_set s(std::from_range, v); return (int)s.size(); }
''',
}

F['05-unordered-map-extract'] = {
'case.cpp': r'''// std::unordered_map::extract (C++17, P0083R3). cppreference unordered_map/extract (1)(2) C++17; (3) het is C++23.
#include <unordered_map>
#include <string>
#include <memory>
#include <cstdio>
int main() {
    std::unordered_map<int, std::string> m{{1, "one"}, {2, "two"}, {3, "three"}};
    auto nh = m.extract(2);                             // (2) key overload
    printf("nh=%d k=%d v=%s sz=%zu\n", (int)nh.empty(), nh.key(), nh.mapped().c_str(), m.size());
    nh.key() = 20;                                      // key is mutable through the node handle
    auto r = m.insert(std::move(nh));
    printf("ins=%d pos_k=%d sz=%zu has20=%d\n", (int)r.inserted, r.position->first, m.size(), (int)m.count(20));
    auto none = m.extract(99);                          // missing key -> empty handle
    printf("none=%d\n", (int)none.empty());
    auto it = m.find(1);
    auto nh2 = m.extract(it);                           // (1) const_iterator overload
    printf("nh2_k=%d sz=%zu\n", nh2.key(), m.size());
    // duplicate reinsertion: insert(node) fails, node keeps the element
    std::unordered_map<int, int> d{{5, 50}};
    auto dn = d.extract(5);
    d.emplace(5, 51);
    auto dr = d.insert(std::move(dn));
    printf("dup=%d val=%d node_empty=%d\n", (int)dr.inserted, d.at(5), (int)dr.node.empty());
    return 0;
}
''',
'probe_het_extract.cpp': r'''// C++23 P2077R3 heterogeneous extract(K&&) (since C++23)
#include <unordered_map>
#include <string>
#include <string_view>
struct H { std::size_t operator()(const std::string& s) const { return s.size(); }
           std::size_t operator()(std::string_view s) const { return s.size(); }
           using is_transparent = void; };
struct E { bool operator()(const std::string& a, const std::string& b) const { return a == b; }
           bool operator()(const std::string& a, std::string_view b) const { return a == b; }
           bool operator()(std::string_view a, const std::string& b) const { return a == b; }
           using is_transparent = void; };
int main() { std::unordered_map<std::string, int, H, E> m{{"a", 1}}; auto nh = m.extract(std::string_view("a")); return (int)nh.empty(); }
''',
'neg1.cpp': r'''#include <unordered_map>
int main() { std::unordered_map<int, int> m{{1, 1}}; auto h = m.extract(1, 2); (void)h; return 0; }
''',
'repro_min.cpp': r'''#include <unordered_map>
#include <string>
#include <string_view>
struct H { std::size_t operator()(const std::string& s) const { return s.size(); }
           std::size_t operator()(std::string_view s) const { return s.size(); }
           using is_transparent = void; };
struct E { bool operator()(const std::string& a, const std::string& b) const { return a == b; }
           bool operator()(const std::string& a, std::string_view b) const { return a == b; }
           bool operator()(std::string_view a, const std::string& b) const { return a == b; }
           using is_transparent = void; };
int main() { std::unordered_map<std::string, int, H, E> m{{"a", 1}}; auto nh = m.extract(std::string_view("a")); return (int)nh.empty(); }
''',
}

F['06-unordered-map-merge'] = {
'case.cpp': r'''// std::unordered_map::merge (C++17, P0083R3). cppreference unordered_map/merge (1)(2).
#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_map<int, int> a{{1, 10}, {2, 20}}, b{{2, 200}, {3, 30}};
    a.merge(b);                                        // key 2 stays in b
    printf("a=%zu b=%zu a2=%d a3=%d b2=%d\n", a.size(), b.size(), a.at(2), a.at(3), b.at(2));
    a.merge(std::move(b));                             // rvalue source
    printf("a2=%zu b2=%zu\n", a.size(), b.size());
    a.merge(a);                                        // self-merge no-op
    printf("self=%zu\n", a.size());
    // source map with a different value_type alias but same key works via same-type container
    std::unordered_map<int, int> c{{4, 40}}, d;
    d.merge(c);
    printf("c=%zu d=%zu d4=%d\n", c.size(), d.size(), d.at(4));
    return 0;
}
''',
'neg1.cpp': r'''// merge() from a container with a different key_type must be ill-formed (C++17 [unord.req] merge)
#include <unordered_map>
int main() { std::unordered_map<int, int> a{{1, 1}}; std::unordered_map<long, int> b{{2L, 2}}; a.merge(b); return (int)a.size(); }
''',
'repro_min.cpp': r'''#include <unordered_map>
int main() { std::unordered_map<int, int> a{{1, 1}}; std::unordered_map<long, int> b{{2L, 2}}; a.merge(b); return (int)a.size(); }
''',
}

F['07-unordered-map-insert-or-assign'] = {
'case.cpp': r'''// std::unordered_map::insert_or_assign (C++17, P0458R2/N4279). cppreference unordered_map/insert_or_assign (1),(2) C++17,
// (3),(4) hint overloads, (5)+(6) heterogeneous key are C++26 (P2836R1/P2363). Returns pair<iterator,bool> / iterator.
#include <unordered_map>
#include <string>
#include <cstdio>
int main() {
    std::unordered_map<std::string, int> m{{"a", 1}};
    auto r1 = m.insert_or_assign("a", 10);              // assigns (false)
    auto r2 = m.insert_or_assign("b", 20);              // inserts (true)
    printf("r1=%d,%d r2=%d,%d sz=%zu\n", (int)r1.second, r1.first->second, (int)r2.second, r2.first->second, m.size());
    std::string k = "c";
    auto r3 = m.insert_or_assign(std::move(k), 30);     // rvalue key overload
    printf("r3=%d,%d kmoved=%d\n", (int)r3.second, r3.first->second, (int)k.empty());
    auto r4 = m.insert_or_assign(m.begin(), "a", 11);   // hint overload (3)
    printf("r4=%d,%d sz=%zu\n", r4->first == "a", r4->second, m.size());
    // mapped_type not default-constructible / move-only
    std::unordered_map<int, std::unique_ptr<int>> mo;
    mo.insert_or_assign(1, std::make_unique<int>(5));
    mo.insert_or_assign(1, std::make_unique<int>(6));
    printf("mo=%d\n", *mo.at(1));
    return 0;
}
''',
'neg1.cpp': r'''// insert_or_assign requires mapped_type assignable from the argument; const int is not ([unord.map.modifiers])
#include <unordered_map>
int main() { std::unordered_map<int, const int> m{{1, 1}}; m.insert_or_assign(1, 5); return (int)m.size(); }
''',
'probe_het_key.cpp': r'''// C++26 P2363R5 / P2836R1 heterogeneous key overloads of insert_or_assign (since C++26)
#include <unordered_map>
#include <string>
#include <string_view>
struct H { std::size_t operator()(const std::string& s) const { return s.size(); }
           std::size_t operator()(std::string_view s) const { return s.size(); }
           using is_transparent = void; };
struct E { bool operator()(const std::string& a, const std::string& b) const { return a == b; }
           bool operator()(const std::string& a, std::string_view b) const { return a == b; }
           bool operator()(std::string_view a, const std::string& b) const { return a == b; }
           using is_transparent = void; };
int main() { std::unordered_map<std::string, int, H, E> m{{"a", 1}}; m.insert_or_assign(std::string_view("a"), 3); return (int)m.size(); }
''',
'repro_min.cpp': r'''#include <unordered_map>
int main() { std::unordered_map<int, const int> m{{1, 1}}; m.insert_or_assign(1, 5); return (int)m.size(); }
''',
}

F['08-unordered-map-try-emplace'] = {
'case.cpp': r'''// std::unordered_map::try_emplace (C++17, P0134R0/N4279). cppreference unordered_map/try_emplace (1),(2) C++17, (3),(4) hint.
#include <unordered_map>
#include <string>
#include <memory>
#include <cstdio>
static int ctor = 0;
struct C { int v; C(int a, int b) : v(a + b) { ctor++; } };
int main() {
    std::unordered_map<int, C> cm;
    auto c1 = cm.try_emplace(1, 2, 3);                 // multi-arg ctor
    auto c2 = cm.try_emplace(1, 4, 5);                 // key exists: value NOT constructed
    auto c3 = cm.try_emplace(cm.begin(), 2, 7, 8);     // hint overload
    printf("ctor=%d c1=%d c2=%d c3=%d,%d sz=%zu\n", ctor, c1.first->second.v, c2.first->second.v, c3->first, c3->second.v, cm.size());
    // move-only mapped, key not moved when the key already exists
    std::unordered_map<std::string, std::unique_ptr<int>> m;
    auto r1 = m.try_emplace("a", std::make_unique<int>(5));
    std::string k = "a";
    auto r2 = m.try_emplace(std::move(k), std::make_unique<int>(9));
    printf("r1=%d,%d r2=%d,%d sz=%zu kmoved=%d\n", (int)r1.second, *r1.first->second, (int)r2.second, *r2.first->second, m.size(), (int)k.empty());
    // mapped_type default-constructible path: try_emplace(k) with no args
    std::unordered_map<int, std::string> sm;
    sm.try_emplace(7);
    printf("sm=%zu empty=%d\n", sm.size(), (int)sm.at(7).empty());
    return 0;
}
''',
'neg1.cpp': r'''// try_emplace forwards args to the mapped_type ctor; (1,2,3) has no matching pair<const int,int> ctor
#include <unordered_map>
int main() { std::unordered_map<int, int> m; m.try_emplace(1, 2, 3); return 0; }
''',
'probe_het_key.cpp': r'''// C++26 P2363R5 heterogeneous key try_emplace (since C++26)
#include <unordered_map>
#include <string>
#include <string_view>
struct H { std::size_t operator()(const std::string& s) const { return s.size(); }
           std::size_t operator()(std::string_view s) const { return s.size(); }
           using is_transparent = void; };
struct E { bool operator()(const std::string& a, const std::string& b) const { return a == b; }
           bool operator()(const std::string& a, std::string_view b) const { return a == b; }
           bool operator()(std::string_view a, const std::string& b) const { return a == b; }
           using is_transparent = void; };
int main() { std::unordered_map<std::string, int, H, E> m; m.try_emplace(std::string_view("b"), 2); return (int)m.size(); }
''',
}

F['09-unordered-map-deduction-guides'] = {
'case.cpp': r'''// std::unordered_map deduction guides (C++17, P0433R2). cppreference unordered_map/deduction_guides (1)-(8) since C++17.
#include <unordered_map>
#include <vector>
#include <string>
#include <functional>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector<std::pair<int, std::string>> v{{1, "a"}, {2, "b"}};
    std::unordered_map g1(v.begin(), v.end());
    static_assert(std::is_same_v<decltype(g1), std::unordered_map<int, std::string>>);
    std::unordered_map g2{{1, "a"}, {2, "b"}};
    static_assert(std::is_same_v<decltype(g2), std::unordered_map<int, std::string>>);
    std::unordered_map g3(v.begin(), v.end(), 16u, std::hash<int>(), std::equal_to<int>(), std::allocator<std::pair<const int, std::string>>());
    static_assert(std::is_same_v<decltype(g3), std::unordered_map<int, std::string>>);
    std::unordered_map g4(v.begin(), v.end(), std::allocator<std::pair<const int, std::string>>());
    static_assert(std::is_same_v<decltype(g4), std::unordered_map<int, std::string>>);
    std::unordered_map g5(v.begin(), v.end(), 8u, std::hash<int>(), std::allocator<std::pair<const int, std::string>>());
    static_assert(std::is_same_v<decltype(g5), std::unordered_map<int, std::string>>);
    printf("sz=%zu %zu %zu %zu %zu\n", g1.size(), g2.size(), g3.size(), g4.size(), g5.size());
    return 0;
}
''',
'probe_from_range.cpp': r'''// C++23 P1206R7 from_range guides (9)-(12) for unordered_map (since C++23)
#include <unordered_map>
#include <vector>
#include <string>
int main() { std::vector<std::pair<int, std::string>> v{{1, "a"}}; std::unordered_map m(std::from_range, v); return (int)m.size(); }
''',
'repro_min.cpp': r'''#include <unordered_map>
#include <vector>
#include <string>
int main() { std::vector<std::pair<int, std::string>> v{{1, "a"}}; std::unordered_map m(std::from_range, v); return (int)m.size(); }
''',
}

F['10-multimap-operator-cmp'] = {
'case.cpp': r'''// multimap relational operators (C++17: (1)-(6) ==,!=,<,<=,>,>=; (7) <=> is C++20). cppreference multimap/operator_cmp.
#include <map>
#include <string>
#include <cstdio>
int main() {
    std::multimap<int, std::string> a{{1, "x"}, {1, "y"}, {2, "z"}}, b{{1, "x"}, {1, "y"}}, c = a;
    printf("eq=%d %d ne=%d %d lt=%d gt=%d le=%d ge=%d\n",
           (int)(a == c), (int)(a == b), (int)(a != c), (int)(a != b),
           (int)(a < b), (int)(a > b), (int)(a <= c), (int)(a >= c));
    // comparison ignores Compare ordering: lexicographic over element sequence
    std::multimap<int, int, std::greater<int>> g1{{1, 1}, {2, 2}}, g2{{2, 2}, {1, 1}};
    printf("g=%d %d %d\n", (int)(g1 == g2), (int)(g1 < g2), (int)(g1 > g2));
    return 0;
}
''',
'probe_spaceship.cpp': r'''// (7) operator<=>(multimap) is C++20 ([container.ops]); under -std=c++17 the <=> token itself is not C++17 syntax
#include <map>
#include <cstdio>
int main() { std::multimap<int, int> m1{{1, 1}}, m2{{1, 2}}; auto d = (m1 <=> m2); std::printf("%d\n", (int)(d < 0)); return 0; }
''',
'repro_min.cpp': r'''// minimal: <=> accepted under -std=c++17 (token is C++20, [lex.operators]/[over.binary])
int main() { int a = 1, b = 2; auto c = a <=> b; return (int)c; }
''',
}

F['11-multimap-emplace_hint'] = {
'case.cpp': r'''// std::multimap::emplace_hint (C++11, page row C++17). cppreference multimap/emplace_hint:
// constructs value_type(pair<const Key,T>) in place before hint; returns iterator; strong exception guarantee.
#include <map>
#include <string>
#include <memory>
#include <cstdio>
struct Stop {};
struct T { int x; explicit T(int v) : x(v) { if (v < 0) throw Stop(); } };
int main() {
    std::multimap<int, std::string> m{{1, "a"}, {3, "c"}};
    auto i0 = m.emplace_hint(m.begin(), 0, "z");
    auto i2 = m.emplace_hint(m.end(), 2, "b");
    auto i1 = m.emplace_hint(i2, 1, "y");              // duplicate key allowed in multimap
    printf("k=%d,%d,%d sz=%zu v=%s,%s\n", i0->first, i2->first, i1->first, m.size(), i0->second.c_str(), i2->second.c_str());
    std::multimap<int, T> tm;
    tm.emplace_hint(tm.end(), 1, T(1));
    try { tm.emplace_hint(tm.begin(), -1, T(-1)); } catch (Stop&) {}
    printf("after_throw=%zu\n", tm.size());
    std::multimap<int, std::unique_ptr<int>> mm;
    mm.emplace_hint(mm.end(), 5, std::make_unique<int>(7));
    printf("mo=%d\n", *mm.begin()->second);
    return 0;
}
''',
'neg1.cpp': r'''// emplace_hint forwards to pair<const int,int> ctor: one int argument has no matching ctor
#include <map>
int main() { std::multimap<int, int> m; m.emplace_hint(m.begin(), 1); return 0; }
''',
}

F['12-multimap-swap'] = {
'case.cpp': r'''// std::multimap::swap (since C++11; noexcept since C++17). cppreference multimap/swap:
// iterators/references remain valid (now refer into the other container), Compare is swapped, O(1).
#include <map>
#include <cstdio>
struct Cmp { int id; bool operator()(int a, int b) const { return a < b; } };
int main() {
    std::multimap<int, int> a{{1, 10}, {2, 20}}, b{{3, 30}};
    auto ia = a.find(1);
    a.swap(b);                                         // member swap
    printf("a=%zu b=%zu a3=%d b1=%d ia=%d\n", a.size(), b.size(), a.at(3), b.at(1), ia->second);
    static_assert(noexcept(a.swap(b)));
    std::multimap<int, int, Cmp> m1(Cmp{1}), m2(Cmp{2});
    m1.emplace(1, 1); m2.emplace(2, 2);
    m1.swap(m2);
    printf("cmp=%d,%d sz=%zu,%zu\n", m1.key_comp().id, m2.key_comp().id, m1.size(), m2.size());
    using std::swap; swap(a, b);                       // std::swap specialization
    printf("after=%zu,%zu\n", a.size(), b.size());
    return 0;
}
''',
'neg1.cpp': r'''// swap between multimap with different Compare type is ill-formed
#include <map>
#include <functional>
int main() { std::multimap<int, int> a; std::multimap<int, int, std::greater<int>> b; a.swap(b); return 0; }
''',
}

F['13-stack-formatter'] = {
'case.cpp': r'''// std::formatter<std::stack> (C++23, P2286R8). cppreference stack/formatter: "(since C++23)".
// Under -std=c++17 neither <format> nor the specialization exists; probe_format_tu tests the <format> leak separately.
#include <stack>
#include <vector>
#include <cstdio>
int main() {
    std::stack<int, std::vector<int>> s;
    s.push(1); s.push(2);
    printf("top=%d sz=%zu\n", s.top(), s.size());
    return 0;
}
''',
'probe_format17.cpp': r'''// std::format is C++20 ([format]); under -std=c++17 <format> / std::format must not be usable
#include <format>
#include <string>
#include <cstdio>
int main() { std::string x = std::format("{}", 42); std::printf("[%s]\n", x.c_str()); return 0; }
''',
'probe_stack_format.cpp': r'''// C++23 std::format("{}", std::stack) — the feature itself (needs C++23; ftlc lacks formatter<stack>, known #1400)
#include <format>
#include <stack>
#include <string>
#include <cstdio>
int main() { std::stack<int> s; s.push(1); s.push(2); std::string x = std::format("{}", s); std::printf("[%s]\n", x.c_str()); return 0; }
''',
'repro_min.cpp': r'''#include <format>
#include <stack>
#include <string>
#include <cstdio>
int main() { std::stack<int> s; s.push(1); std::string x = std::format("{}", s); std::printf("[%s]\n", x.c_str()); return 0; }
''',
}

F['14-unordered-map-erase-if'] = {
'case.cpp': r'''// std::erase_if(std::unordered_map) (C++20, P0458R2). cppreference unordered_map/erase_if: "(since C++20)".
// Under -std=c++17 the function template must not exist; probe_erase_if tests it.
#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m{{1, 10}, {2, 20}, {3, 30}};
    // C++17 equivalent of erase_if written by hand (erase(iterator) returns the next iterator since C++11)
    for (auto it = m.begin(); it != m.end();) it = (it->first % 2 == 1) ? m.erase(it) : std::next(it);
    printf("sz=%zu has2=%d\n", m.size(), (int)m.count(2));
    return 0;
}
''',
'probe_erase_if.cpp': r'''// C++20 P0458R2 std::erase_if(unordered_map&, Pred) — since C++20, must be absent under -std=c++17
#include <unordered_map>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m{{1, 1}, {2, 2}, {3, 3}};
    auto n = std::erase_if(m, [](const std::pair<const int, int>& p) { return p.first % 2 == 1; });
    std::printf("n=%d sz=%zu\n", (int)n, m.size());
    return 0;
}
''',
'repro_min.cpp': r'''#include <unordered_map>
int main() { std::unordered_map<int, int> m{{1, 1}}; return (int)std::erase_if(m, [](const std::pair<const int, int>&) { return true; }); }
''',
}

F['15-unordered-map-swap'] = {
'case.cpp': r'''// std::unordered_map::swap (since C++11; noexcept since C++17). cppreference unordered_map/swap:
// all iterators and references remain valid (they follow the element into the other container), Hash/KeyEqual swapped, O(1).
#include <unordered_map>
#include <cstdio>
struct H { int id; std::size_t operator()(int x) const { return (std::size_t)x; } };
int main() {
    std::unordered_map<int, int, H> a(0, H{1}), b(0, H{2});
    a.emplace(1, 10); b.emplace(2, 20);
    auto it = a.find(1);
    a.swap(b);
    printf("a=%zu b=%zu a2=%d b1=%d it=%d\n", a.size(), b.size(), a.at(2), b.at(1), it->second);
    printf("hash=%d,%d\n", a.hash_function().id, b.hash_function().id);
    std::unordered_map<int, int> x{{1, 1}}, y{{2, 2}};
    static_assert(noexcept(x.swap(y)));
    using std::swap; swap(x, y);
    printf("x=%zu y=%zu\n", x.size(), y.size());
    return 0;
}
''',
'neg1.cpp': r'''// swap between unordered_map with different Hash type is ill-formed
#include <unordered_map>
struct H2 { std::size_t operator()(int x) const { return (std::size_t)x * 7; } };
int main() { std::unordered_map<int, int> a; std::unordered_map<int, int, H2> b; a.swap(b); return 0; }
''',
}

F['16-unordered-map-emplace_hint'] = {
'case.cpp': r'''// std::unordered_map::emplace_hint (C++11, page row C++17). cppreference unordered_map/emplace_hint:
// forwards args to pair<const Key,T> ctor; returns iterator to inserted or to the element preventing insertion.
#include <unordered_map>
#include <string>
#include <utility>
#include <cstdio>
struct Stop {};
struct T { int x; explicit T(int v) : x(v) { if (v < 0) throw Stop(); } };
int main() {
    std::unordered_map<int, std::string> m{{1, "a"}};
    auto it = m.emplace_hint(m.begin(), 2, "b");
    auto dup = m.emplace_hint(m.end(), 2, "dup");      // duplicate: returns existing element
    printf("k=%d same=%d sz=%zu v=%s\n", it->first, (int)(it == dup), m.size(), dup->second.c_str());
    std::unordered_map<int, T> tm;
    tm.emplace_hint(tm.begin(), 1, T(1));
    try { tm.emplace_hint(tm.begin(), 2, T(-1)); } catch (Stop&) {}
    printf("after_throw=%zu\n", tm.size());
    std::unordered_map<int, std::pair<int, int>> pm;
    auto p = pm.emplace_hint(pm.begin(), std::piecewise_construct, std::forward_as_tuple(9), std::forward_as_tuple(1, 2));
    printf("pw=%d %d,%d\n", p->first, p->second.first, p->second.second);
    return 0;
}
''',
'neg1.cpp': r'''// emplace_hint(args...) must construct pair<const int,int>: a single int has no matching ctor
#include <unordered_map>
int main() { std::unordered_map<int, int> m; m.emplace_hint(m.begin(), 1); return 0; }
''',
}

F['17-unordered-map-insert_range'] = {
'case.cpp': r'''// std::unordered_map::insert_range (C++23, P1206R7). cppreference unordered_map/insert_range: "(since C++23)".
// Under -std=c++17 the member must not exist; case.cpp is the C++17 legal subset (insert(It,It) / emplace).
#include <unordered_map>
#include <vector>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m{{1, 1}};
    std::vector<std::pair<int, int>> v{{1, 9}, {2, 2}, {3, 3}};
    m.insert(v.begin(), v.end());                      // C++17 iterator-range insert (no overwrite of existing key)
    printf("sz=%zu m1=%d m2=%d\n", m.size(), m.at(1), m.at(2));
    return 0;
}
''',
'probe_insert_range.cpp': r'''// C++23 P1206R7 unordered_map::insert_range(R&&) — since C++23, must be absent under -std=c++17
#include <unordered_map>
#include <vector>
#include <utility>
#include <cstdio>
int main() {
    std::unordered_map<int, int> m{{1, 1}};
    std::vector<std::pair<int, int>> v{{1, 9}, {2, 2}};
    m.insert_range(v);
    std::printf("sz=%zu\n", m.size());
    return 0;
}
''',
'repro_min.cpp': r'''#include <unordered_map>
#include <vector>
int main() { std::unordered_map<int, int> m; std::vector<std::pair<int, int>> v{{1, 1}, {2, 2}}; m.insert_range(v); return (int)m.size(); }
''',
}

F['18-unordered-set-erase-if'] = {
'case.cpp': r'''// std::erase_if(std::unordered_set) (C++20, P0458R2). cppreference unordered_set/erase_if: "(since C++20)".
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_set<int> s{1, 2, 3, 4};
    for (auto it = s.begin(); it != s.end();) it = (*it % 2 == 0) ? s.erase(it) : std::next(it);
    printf("sz=%zu has1=%d has2=%d\n", s.size(), (int)s.count(1), (int)s.count(2));
    return 0;
}
''',
'probe_erase_if.cpp': r'''// C++20 P0458R2 std::erase_if(unordered_set&, Pred) — since C++20, must be absent under -std=c++17
#include <unordered_set>
#include <cstdio>
int main() {
    std::unordered_set<int> s{1, 2, 3};
    auto n = std::erase_if(s, [](int x) { return x % 2 == 1; });
    std::printf("n=%d sz=%zu\n", (int)n, s.size());
    return 0;
}
''',
'repro_min.cpp': r'''#include <unordered_set>
int main() { std::unordered_set<int> s{1, 2}; return (int)std::erase_if(s, [](int x) { return x % 2 == 1; }); }
''',
}

F['19-unordered-set-swap'] = {
'case.cpp': r'''// std::unordered_set::swap (since C++11; noexcept since C++17). cppreference unordered_set/swap.
#include <unordered_set>
#include <cstdio>
struct H { int id; std::size_t operator()(int x) const { return (std::size_t)x; } };
int main() {
    std::unordered_set<int, H> a(0, H{1}), b(0, H{2});
    a.insert(1); b.insert(2);
    auto it = a.find(1);
    a.swap(b);
    printf("a=%zu b=%zu a2=%d b1=%d it=%d\n", a.size(), b.size(), (int)a.count(2), (int)b.count(1), *it);
    printf("hash=%d,%d\n", a.hash_function().id, b.hash_function().id);
    static_assert(noexcept(a.swap(b)));
    using std::swap; swap(a, b);
    printf("after=%zu,%zu\n", a.size(), b.size());
    return 0;
}
''',
'neg1.cpp': r'''// swap between unordered_set with different Hash types is ill-formed
#include <unordered_set>
struct H2 { std::size_t operator()(int x) const { return (std::size_t)x * 7; } };
int main() { std::unordered_set<int> a; std::unordered_set<int, H2> b; a.swap(b); return 0; }
''',
}

F['20-deque-operator-cmp'] = {
'case.cpp': r'''// deque relational operators (C++17 (1)-(6); (7) <=> is C++20). cppreference deque/operator_cmp.
#include <deque>
#include <cstdio>
int main() {
    std::deque<int> e, d1{1, 2, 3}, d2{1, 2}, d3{1, 2, 3, 4}, d4{2};
    const std::deque<int> cd{1, 2};
    printf("eq=%d ne=%d lt=%d gt=%d le=%d ge=%d cross=%d %d %d %d\n",
           (int)(d1 == d3), (int)(d1 != d2), (int)(d2 < d1), (int)(d1 > d2), (int)(d2 <= d1), (int)(d1 >= d4),
           (int)(e < d1), (int)(d1 < d3), (int)(d3 > d1), (int)(cd == d2));
    return 0;
}
''',
'probe_spaceship.cpp': r'''// (7) operator<=>(deque) is C++20; under -std=c++17 the <=> token itself is not C++17
#include <deque>
#include <cstdio>
int main() { std::deque<int> a{1, 2}, b{1, 3}; auto c = (a <=> b); std::printf("%d %d\n", (int)(c < 0), (int)(a < b)); return 0; }
''',
'repro_min.cpp': r'''// minimal: <=> accepted under -std=c++17
int main() { int a = 1, b = 2; auto c = a <=> b; return (int)c; }
''',
}

for slug, files in F.items():
    d = os.path.join(HERE, slug)
    os.makedirs(d, exist_ok=True)
    for name, body in files.items():
        open(os.path.join(d, name), 'w').write(body)
print('wrote', len(F), 'dirs')
