// rend / crend on std::map and std::multiset (container/set/rend family)
#include <map>
#include <set>
#include <type_traits>
#include <cstdio>
int main() {
    std::map<int,int> m = {{1,1},{2,4},{3,9}};
    auto re = m.rend();
    auto cre = m.crend();
    printf("end_eq=%d rneq=%d\n", (int)(re == cre), (int)(m.rbegin() != m.rend()));
    static_assert(std::is_same<decltype(m.crend()), std::map<int,int>::const_reverse_iterator>::value, "type");
    int acc = 0;
    for (auto i = m.rbegin(); i != m.rend(); ++i) acc = acc * 10 + i->second;
    printf("acc=%d\n", acc);
    std::multiset<int> ms = {5,5,1};
    int n = 0;
    for (auto i = ms.rbegin(); i != ms.crend(); ++i) ++n;
    printf("ms_n=%d ms_first=%d\n", n, *ms.rbegin());
    return 0;
}
