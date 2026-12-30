#include <map>
#include <type_traits>
#include <cstdio>
int main() {
    std::map<int, int> m;
    m.insert(std::make_pair(3, 30)); m.insert(std::make_pair(1, 10)); m.insert(std::make_pair(2, 20));
    const std::map<int, int>& cm = m;
    std::map<int, int>::const_iterator cb = cm.begin();
    bool same = std::is_same<decltype(cm.begin()), std::map<int, int>::const_iterator>::value;
    int first = m.begin()->first;
    m.begin()->second = 11;
    std::printf("first=%%d cfirst=%%d cval=%%d same=%%d\n", first, cb->first, cb->second, (int)same);
    return 0;
}
