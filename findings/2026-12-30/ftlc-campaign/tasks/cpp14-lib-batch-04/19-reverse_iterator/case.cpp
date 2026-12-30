// 19 std::reverse_iterator (C++14: rbegin/rend/make_reverse_iterator/operator* constexpr changes via LWG 2353?):
// traversal, base(), operator[], comparison, iterator_traits, copy/move
#include <iterator>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <type_traits>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5};
    std::reverse_iterator<std::vector<int>::iterator> rb(v.end()), re(v.begin());
    long long n = re - rb;
    int d = 0;
    for (auto it = rb; it != re; ++it) d = d * 10 + *it;
    // operator[]
    bool idx = (rb[0] == 5) && (rb[4] == 1);
    // base()
    bool base = (rb.base() == v.end()) && (re.base() == v.begin());
    // iterator_traits
    bool tr = std::is_same<std::iterator_traits<decltype(rb)>::value_type, int>::value
            && std::is_same<std::iterator_traits<decltype(rb)>::iterator_category,
                            std::random_access_iterator_tag>::value;
    // std::copy from reverse_iterator range forward into a vector
    std::vector<int> out;
    std::copy(rb, re, std::back_inserter(out));
    // comparison: rb < rb+3 is true for random-access reverse_iterator
    bool lt = (rb < rb + 3) && (rb + 3 > rb) && ((rb + 4) == re);
    // construct from rbegin()
    std::reverse_iterator<std::vector<int>::iterator> from_r(v.rbegin());
    bool eq = (from_r == v.rbegin());
    std::printf("n=%lld d=%d idx=%d base=%d tr=%d out=%d%d%d%d%d lt=%d eq=%d\n",
                n, d, int(idx), int(base), int(tr), out[0], out[1], out[2], out[3], out[4],
                int(lt), int(eq));
    return 0;
}
