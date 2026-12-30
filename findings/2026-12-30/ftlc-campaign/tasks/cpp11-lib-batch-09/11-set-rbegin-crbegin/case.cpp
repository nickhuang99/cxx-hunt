// std::set::rbegin / std::set::crbegin (C++11, container/set/rbegin)
#include <set>
#include <iterator>
#include <type_traits>
#include <cstdio>
int main() {
    std::set<int> s = {3, 1, 4, 1, 5};
    std::set<int>::reverse_iterator r = s.rbegin();
    std::set<int>::const_reverse_iterator cr = s.crbegin();
    printf("rbegin=%d crbegin=%d same=%d\n", *r, *cr, (int)(r == cr));
    static_assert(std::is_same<decltype(s.rbegin()), std::set<int>::reverse_iterator>::value, "rbegin type");
    static_assert(std::is_same<decltype(s.crbegin()), std::set<int>::const_reverse_iterator>::value, "crbegin type");
    int acc = 0;
    for (auto i = s.rbegin(); i != s.rend(); ++i) acc = acc * 10 + *i;
    printf("desc=%d\n", acc);
    const std::set<int>& cs = s;
    printf("const_rbegin=%d\n", *cs.rbegin());
    printf("rbegin_next=%d\n", *std::next(s.rbegin()));
    return 0;
}
