#include <map>
#include <type_traits>
#include <cstdio>
int main() {
    std::multimap<int, int> m;
    m.insert(std::make_pair(3, 30)); m.insert(std::make_pair(1, 10)); m.insert(std::make_pair(2, 20));
    const std::multimap<int, int>& cm = m;
    std::multimap<int, int>::const_iterator cb = cm.begin();
    bool same = std::is_same<decltype(cm.begin()), std::multimap<int, int>::const_iterator>::value;
    int first = m.begin()->first;
    m.begin()->second = 11;
    std::printf("first=%%d cfirst=%%d cval=%%d same=%%d\n", first, cb->first, cb->second, (int)same);
    return 0;
}
