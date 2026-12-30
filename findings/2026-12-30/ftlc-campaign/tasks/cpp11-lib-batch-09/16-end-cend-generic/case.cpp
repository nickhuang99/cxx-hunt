// end / cend on C++11 containers (unordered_map, container/set/end family)
#include <unordered_map>
#include <map>
#include <type_traits>
#include <cstdio>
int main() {
    std::unordered_map<int,int> m = {{1,10},{2,20}};
    std::unordered_map<int,int>::iterator e = m.end();
    std::unordered_map<int,int>::const_iterator ce = m.cend();
    printf("end_eq=%d count=%d\n", (int)(e == ce), (int)(m.count(3)));
    static_assert(std::is_same<decltype(m.cend()), std::unordered_map<int,int>::const_iterator>::value, "cend type");
    int sum = 0;
    for (auto i = m.begin(); i != m.end(); ++i) sum += i->second;
    printf("sum=%d\n", sum);
    std::multimap<int,int> mm = {{1,1},{1,2}};
    for (auto i = mm.begin(); i != mm.end(); ) i = mm.erase(i);
    printf("mm_empty=%d\n", (int)mm.empty());
    return 0;
}
