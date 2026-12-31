#include <map>
#include <string>
#include <cstdio>
int main() {
    std::map<int, std::string> m{{1, "a"}, {3, "c"}};
    auto it = m.emplace_hint(m.end(), 4, "d");
    auto it2 = m.emplace_hint(m.find(3), 3, "dup");
    std::printf("ins=%d,%s dup=%s size=%d\n", it->first, it->second.c_str(), it2->second.c_str(), (int)m.size());
    return 0;
}
