#include <map>
#include <string>
#include <cstdio>
int main() {
    std::map<std::string, int> m;
    m["b"] = 2;
    m["a"] = 1;
    m.insert(std::make_pair("c", 3));
    std::map<std::string, int>::iterator f = m.find("a");
    int v = m.at("b");
    m.erase("b");
    std::printf("sz=%zu first=%s f=%d v=%d lb=%s\n", m.size(), m.begin()->first.c_str(), f->second, v,
                m.lower_bound("b")->first.c_str());
    return 0;
}
