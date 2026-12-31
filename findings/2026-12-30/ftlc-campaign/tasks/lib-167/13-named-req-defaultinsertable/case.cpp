#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<std::string> v;
    v.resize(3);
    std::printf("n=%zu empty0=%d\n", v.size(), (int)v[0].empty());
    return 0;
}
