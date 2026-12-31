#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<int> v; v.emplace_back(5);
    std::vector<std::string> s; s.emplace_back(3, 'a');
    printf("%d %d %s\n", v.back(), (int)v.size(), s.back().c_str());
    return 0;
}
