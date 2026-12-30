// begin / cbegin on C++11 containers (unordered_set, container/set/begin family)
#include <unordered_set>
#include <set>
#include <type_traits>
#include <cstdio>
int main() {
    std::unordered_set<int> u;
    u.insert(7);
    std::unordered_set<int>::iterator it = u.begin();
    std::unordered_set<int>::const_iterator cit = u.cbegin();
    printf("u=%d same=%d size=%zu\n", *it, (int)(cit == u.begin()), u.size());
    static_assert(std::is_same<decltype(u.cbegin()), std::unordered_set<int>::const_iterator>::value, "cbegin type");
    std::multiset<int> ms = {2, 2, 3};
    printf("ms_begin=%d ms_cbegin=%d\n", *ms.begin(), *ms.cbegin());
    std::set<int> s = {1, 2};
    const auto& cs = s;
    printf("const_set_begin=%d\n", *cs.begin());
    return 0;
}
