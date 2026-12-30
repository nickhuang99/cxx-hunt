// 09 std::make_reverse_iterator (LWG 2285, C++14): reverse iterator from a forward iterator / pointer
#include <iterator>
#include <vector>
#include <algorithm>
#include <cstdio>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5};
    // pointer form
    int arr[3] = {10, 20, 30};
    auto rp = std::make_reverse_iterator(arr + 3);
    int sum = 0;
    for (auto it = rp; it != std::make_reverse_iterator(arr); ++it) sum = sum * 10 + *it;
    // vector: make_reverse_iterator(v.end()) .. make_reverse_iterator(v.begin())
    std::vector<int> rv;
    std::copy(std::make_reverse_iterator(v.end()), std::make_reverse_iterator(v.begin()),
              std::back_inserter(rv));
    // equivalence with rbegin/rend
    bool eq = std::equal(rv.begin(), rv.end(), v.rbegin());
    // base() points at the element after the one dereferenced
    auto rit = std::make_reverse_iterator(v.begin() + 3);
    bool base_ok = (*rit == 3) && (*(rit.base()) == 4);
    // type check: make_reverse_iterator returns reverse_iterator<Iter>
    bool ty = std::is_same<decltype(std::make_reverse_iterator(v.begin())),
                           std::reverse_iterator<std::vector<int>::iterator>>::value;
    // make_reverse_iterator(v.end()) must have the same type as v.rbegin()
    bool tvr = std::is_same<decltype(std::make_reverse_iterator(v.end())), decltype(v.rbegin())>::value;
    std::printf("sum=%d rv=%d%d%d%d%d eq=%d base=%d ty=%d tvr=%d\n", sum, rv[0], rv[1], rv[2], rv[3], rv[4],
                int(eq), int(base_ok), int(ty), int(tvr));
    return 0;
}
