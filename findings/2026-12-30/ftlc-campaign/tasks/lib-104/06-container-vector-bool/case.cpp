#include <vector>
#include <cstdio>
int main() {
    std::vector<bool> v(3, true);
    v[1] = false;
    printf("%d %d %d\n", (int)v.size(), (int)v[0], (int)v[1]);
    return 0;
}
