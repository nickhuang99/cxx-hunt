#include <map>
#include <string>
#include <cstdio>
int main() {
    std::map<int, std::string> m;
    std::map<int, std::string>::iterator h = m.end();
    std::map<int, std::string>::iterator it = m.emplace_hint(h, 2, "two");
    it = m.emplace_hint(it, 3, "three");
    std::map<int, std::string>::iterator dup = m.emplace_hint(m.begin(), 3, "dup");
    std::printf("sz=%zu it=%d:%s dup=%s\n", m.size(), it->first, it->second.c_str(), dup->second.c_str());
    return 0;
}
