// std::set::end / std::set::cend (C++11, container/set/end)
#include <set>
#include <type_traits>
#include <cstdio>
int main() {
    std::set<int> s = {10, 20, 30};
    std::set<int>::iterator e = s.end();
    std::set<int>::const_iterator ce = s.cend();
    printf("end_is_const=%d found_end=%d\n", (int)(e == ce), (int)(s.find(99) == s.end()));
    static_assert(std::is_same<decltype(s.cend()), std::set<int>::const_iterator>::value, "cend type");
    auto last = s.end(); --last;
    printf("last=%d\n", *last);
    s.insert(5);
    int count = 0;
    for (auto i = s.begin(); i != s.end(); ++i) ++count;
    printf("count=%d\n", count);
    std::set<int>::difference_type d = std::distance(s.begin(), s.end());
    printf("dist=%ld\n", (long)d);
    return 0;
}
