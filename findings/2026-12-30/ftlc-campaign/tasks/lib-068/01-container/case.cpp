#include <vector>
#include <list>
#include <map>
#include <deque>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector<int> v(3, 1);
    std::list<int> l;
    l.push_back(2);
    std::map<int, int> m;
    m[1] = 1;
    std::deque<int> d;
    d.push_back(3);
    bool ok = std::is_same<std::vector<int>::value_type, int>::value &&
              !v.empty() && l.size() == 1 && m.count(1) == 1 && d.back() == 3;
    std::printf("ok=%d sz=%zu\n", (int)ok, v.size());
    return 0;
}
