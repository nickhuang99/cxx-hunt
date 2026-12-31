#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v;
    std::string s("copy");
    v.reserve(1);
    v.push_back(s);
    std::printf("n=%zu v=%s src=%s\n", v.size(), v[0].c_str(), s.c_str());
    return 0;
}
