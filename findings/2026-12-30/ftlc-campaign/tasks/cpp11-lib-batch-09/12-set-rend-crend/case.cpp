// std::set::rend / std::set::crend (C++11, container/set/rend)
#include <set>
#include <type_traits>
#include <cstdio>
int main() {
    std::set<int> s = {7, 2, 9};
    auto re = s.rend();
    auto cre = s.crend();
    printf("end_eq=%d rbegin_neq=%d\n", (int)(re == cre), (int)(s.rbegin() != s.rend()));
    static_assert(std::is_same<decltype(s.crend()), std::set<int>::const_reverse_iterator>::value, "crend type");
    int n = 0;
    for (auto i = s.rbegin(); i != s.rend(); ++i) ++n;
    printf("reverse_count=%d\n", n);
    std::set<int>::reverse_iterator last = s.rend(); --last;
    printf("last_in_reverse=%d\n", *last);
    std::set<int> empty;
    printf("empty_rbegin_eq_rend=%d\n", (int)(empty.rbegin() == empty.rend()));
    return 0;
}
