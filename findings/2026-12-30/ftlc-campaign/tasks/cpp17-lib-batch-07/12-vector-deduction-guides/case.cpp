// deduction guides for std::vector — P0433R2 (C++17), cppreference container/vector/deduction_guides
// guide (1) vector(InputIt, InputIt, Alloc = Alloc()) plus the class's own initializer_list
// constructor-deduction candidate.  The braced-list element type is the common type of the whole
// list (inferred from the initializer_list<value_type> constructor), not the first element.
#include <iostream>
#include <list>
#include <type_traits>
#include <vector>
int main() {
    std::vector<int> v{1, 2, 3};
    std::vector d(v.begin(), v.end());                        // (1) iterator range
    static_assert(std::is_same_v<decltype(d), std::vector<int>>);
    std::list<double> l{1.5, 2.5, 3.5};
    std::vector e(l.begin(), l.end());
    static_assert(std::is_same_v<decltype(e), std::vector<double>>);
    // initializer_list deduction via the class's own constructor
    std::vector f{1, 2, 3};
    static_assert(std::is_same_v<decltype(f), std::vector<int>>);
    // explicit allocator
    std::allocator<int> al;
    std::vector g(v.begin(), v.end(), al);
    static_assert(std::is_same_v<decltype(g), std::vector<int, std::allocator<int>>>);
    // homogeneous floating-point list
    std::vector h{1.0, 2.5};
    static_assert(std::is_same_v<decltype(h), std::vector<double>>);
    // HETEROGENEOUS braced list: value_type is the common type of the list (double)
    std::vector k{1, 2.0};
    static_assert(std::is_same_v<decltype(k), std::vector<double>>);
    int s = 0; for (int y : d) s += y;
    std::cout << "d=" << d.size() << " sum=" << s << " e=" << e.size()
              << " f=" << f.size() << " g=" << g.size()
              << " h=" << h.size() << " h1=" << h[1]
              << " k=" << k.size() << " k1=" << k[1] << '\n';
    return 0;
}
