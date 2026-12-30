// multiset::merge — P0083R3 (C++17), cppreference container/multiset/merge example verbatim + source-type boundary
#include <iostream>
#include <set>
template <class Os, class K>
Os& operator<<(Os& os, const std::multiset<K>& v) {
    os << '[' << v.size() << "] {";
    bool o{};
    for (const auto& e : v) os << (o ? ", " : (o = 1, " ")) << e;
    return os << " }\n";
}
int main() {
    std::multiset<char> p{'C', 'B', 'B', 'A'}, q{'E', 'D', 'E', 'C'};
    std::cout << "p: " << p << "q: " << q;
    p.merge(q);
    std::cout << "p.merge(q);\n" << "p: " << p << "q: " << q;
    // boundary: merge accepts std::set (1)(2) and std::multiset (3)(4) sources
    std::multiset<int> d{1, 2};
    std::set<int> s{2, 3};
    d.merge(s);
    std::cout << "d=" << d.size() << " s=" << s.size() << '\n';
    for (int x : d) std::cout << x;
    std::cout << '\n';
    d.merge(std::multiset<int>{9, 9});
    std::cout << "d_after_rvalue=" << d.size() << " last=" << *d.rbegin() << '\n';
    return 0;
}
