// emplace_hint on std::map / std::multiset (container/set/emplace hint family)
#include <map>
#include <set>
#include <iterator>
#include <cstdio>
int main() {
    std::map<int,std::pair<int,int>> m;
    auto it = m.emplace_hint(m.begin(), 2, std::make_pair(20, 21));
    printf("first=%d v=%d,%d size=%zu\n", it->first, it->second.first, it->second.second, m.size());
    auto it2 = m.emplace_hint(m.end(), 1, std::make_pair(10, 11));
    printf("second=%d v=%d\n", it2->first, it2->second.first);
    auto it3 = m.emplace_hint(m.begin(), 2, std::make_pair(0, 0));  // duplicate key
    printf("dup_first=%d dup_v=%d size=%zu\n", it3->first, it3->second.first, m.size());
    std::multiset<int> ms = {1, 3};
    auto i4 = ms.emplace_hint(ms.end(), 2);   // multiset keeps duplicates
    auto i5 = ms.emplace_hint(ms.end(), 2);
    printf("ms=%d,%d,%d,%d size=%zu\n", *ms.begin(), *std::next(ms.begin()), *i4, *i5, ms.size());
    return 0;
}
