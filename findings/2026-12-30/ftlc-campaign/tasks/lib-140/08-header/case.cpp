#include <algorithm>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v{"b", "a"};
    std::sort(v.begin(), v.end());
    std::printf("%s%s\n", v[0].c_str(), v[1].c_str());
    return 0;
}
