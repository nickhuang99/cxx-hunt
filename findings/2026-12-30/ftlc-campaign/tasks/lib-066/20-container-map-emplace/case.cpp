#include <map>
#include <string>
#include <cstdio>
int main() {
    std::map<std::string, int> m;
    std::pair<std::map<std::string, int>::iterator, bool> r1 = m.emplace("a", 1);
    std::pair<std::map<std::string, int>::iterator, bool> r2 = m.emplace("a", 2);
    std::pair<std::map<std::string, int>::iterator, bool> r3 = m.emplace(std::piecewise_construct,
        std::forward_as_tuple("b"), std::forward_as_tuple(3));
    std::printf("ins=%d dup=%d val=%d key=%s sz=%zu r3=%d\n", (int)r1.second, (int)r2.second,
                r2.first->second, r3.first->first.c_str(), m.size(), (int)r3.second);
    return 0;
}
