#include <map>
#include <cstdio>
int main() {
    std::multimap<int, int> m;
    m.insert(std::make_pair(1, 0)); m.insert(std::make_pair(2, 0)); m.insert(std::make_pair(3, 0));
    int code = 0;
    for (std::multimap<int, int>::reverse_iterator it = m.rbegin(); it != m.rend(); ++it) code = code * 10 + it->first;
    std::printf("code=%%d\n", code);
    return 0;
}
