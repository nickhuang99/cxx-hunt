// multiset::merge — second table row on the same page: empty source, all-duplicate source, pointer stability
#include <iostream>
#include <set>
int main() {
    std::multiset<int> a{1, 2, 2};
    std::multiset<int> b{2, 2, 3};
    const int* p = &*b.find(3);
    a.merge(b);                                   // multiset->multiset: nothing collides
    std::cout << "a=" << a.size() << " b=" << b.size() << " ptr_stable=" << (p == &*a.find(3)) << '\n';
    // boundary: source is a set — its unique keys transfer, all of them collide-free here
    std::set<int> s{4};
    a.merge(s);
    std::cout << "a_after_set=" << a.size() << " s=" << s.size() << '\n';
    // boundary: empty source leaves target untouched
    a.merge(std::multiset<int>{});
    std::cout << "a_final=" << a.size() << '\n';
    for (int x : a) std::cout << x;
    std::cout << '\n';
    return 0;
}
