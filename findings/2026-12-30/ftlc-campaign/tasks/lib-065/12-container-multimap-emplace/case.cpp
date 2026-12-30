#include <map>
#include <string>
#include <cstdio>
int main() {
    std::multimap<int, std::string> m;
    m.emplace(1, "a");
    m.emplace(1, "b");
    std::map<int, std::string>::iterator it = m.emplace(1, "c");
    std::printf("sz=%zu eq=%d ret=%s\n", m.size(), (int)m.count(1), it->second.c_str());
    return 0;
}
