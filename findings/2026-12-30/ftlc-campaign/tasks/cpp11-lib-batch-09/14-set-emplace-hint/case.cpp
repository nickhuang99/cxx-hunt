// std::set::emplace_hint (C++11, container/set/emplace_hint)
#include <set>
#include <iterator>
#include <cstdio>
int main() {
    std::set<int> s = {1, 3, 5};
    // good hint: right before the successor
    auto it = s.emplace_hint(s.lower_bound(2), 2);
    printf("hint_good=%d size=%zu\n", *it, s.size());
    // good hint: at end
    auto it2 = s.emplace_hint(s.end(), 9);
    printf("hint_end=%d size=%zu\n", *it2, s.size());
    // bad hint still inserts at the right place
    auto it3 = s.emplace_hint(s.begin(), 4);
    printf("hint_bad=%d size=%zu next=%d\n", *it3, s.size(), *std::next(it3));
    // duplicate: hint overload returns the existing element, no growth
    auto it4 = s.emplace_hint(s.begin(), 3);
    printf("dup=%d size=%zu\n", *it4, s.size());
    int acc = 0;
    for (auto i = s.begin(); i != s.end(); ++i) acc = acc * 10 + *i;
    printf("all=%d\n", acc);
    return 0;
}
