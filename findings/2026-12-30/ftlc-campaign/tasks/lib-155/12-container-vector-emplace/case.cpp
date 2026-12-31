#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v; v.push_back(1); v.push_back(3);
    std::vector<int>::iterator it = v.emplace(v.begin() + 1, 2);
    printf("%d %d %d %d %d\n", v[0], v[1], v[2], *it, (int)v.size());
    return 0;
}
