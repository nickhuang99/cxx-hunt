// set::merge — second table row on the same page: comparator of *this, pointer stability, all-collide boundary
#include <functional>
#include <iostream>
#include <set>
int main() {
    // merge uses the comparison object of *this, not of source
    std::set<int, std::greater<int>> src{1, 2, 3};
    std::set<int, std::less<int>> dst{2};
    const int* p = &*src.find(3);
    dst.merge(src);
    std::cout << "dst_size=" << dst.size() << " src_size=" << src.size()
              << " ptr_stable=" << (p == &*dst.find(3)) << " order=";
    for (int x : dst) std::cout << x << ' ';
    std::cout << "src_left=" << *src.begin() << '\n';
    // boundary: every key collides -> source untouched
    std::set<int> x{1, 2}, y{2, 1};
    x.merge(y);
    std::cout << "x=" << x.size() << " y=" << y.size() << '\n';
    // boundary: empty source
    std::set<int> z{5};
    z.merge(std::set<int>{});
    std::cout << "z=" << z.size() << '\n';
    return 0;
}
