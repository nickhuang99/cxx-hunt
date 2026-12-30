// multimap::merge — second table row on the same page: duplicate boundary, pointer stability, empty source
#include <iostream>
#include <map>
#include <string>
int main() {
    std::multimap<int, std::string> a{{1, "a"}};
    std::multimap<int, std::string> b{{1, "b"}, {2, "c"}};
    const std::pair<const int, std::string>* p = &*b.find(2);
    a.merge(b);                                    // multimap never collides: everything moves
    std::cout << "a=" << a.size() << " b=" << b.size() << " ptr_stable=" << (p == &*a.find(2)) << '\n';
    for (auto const& kv : a) std::cout << kv.first << kv.second << ' ';
    std::cout << '\n';
    // boundary: empty source
    a.merge(std::multimap<int, std::string>{});
    std::cout << "a_after_empty=" << a.size() << '\n';
    // boundary: rvalue source, type must match exactly
    a.merge(std::multimap<int, std::string>{{3, "d"}});
    std::cout << "a_final=" << a.size() << " last=" << a.rbegin()->first << a.rbegin()->second << '\n';
    return 0;
}
