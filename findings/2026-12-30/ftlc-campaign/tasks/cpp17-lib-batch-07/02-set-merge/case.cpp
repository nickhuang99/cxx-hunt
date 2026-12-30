// set::merge — P0083R3 (C++17), cppreference container/set/merge (example verbatim + boundaries)
#include <iostream>
#include <set>
template <class Os, class K>
Os& operator<<(Os& os, const std::set<K>& v) {
    os << '[' << v.size() << "] {";
    bool o{};
    for (const auto& e : v) os << (o ? ", " : (o = 1, " ")) << e;
    return os << " }\n";
}
int main() {
    std::set<char> p{'C', 'B', 'B', 'A'}, q{'E', 'D', 'E', 'C'};
    std::cout << "p: " << p << "q: " << q;
    p.merge(q);
    std::cout << "p.merge(q);\n" << "p: " << p << "q: " << q;
    // boundary: multiset source into set — colliding keys stay in the source
    std::set<int> a{1, 2};
    std::multiset<int> b{1, 2, 2, 3};
    a.merge(b);
    std::cout << "a_size=" << a.size() << " b_size=" << b.size() << '\n';
    for (int x : a) std::cout << x << ' ';
    std::cout << "| ";
    for (int x : b) std::cout << x << ' ';
    std::cout << '\n';
    // rvalue source overload (2)/(4)
    std::set<int> c{7};
    c.merge(std::set<int>{4, 7, 5});
    std::cout << "c_size=" << c.size() << '\n';
    for (int x : c) std::cout << x << ' ';
    std::cout << '\n';
    return 0;
}
