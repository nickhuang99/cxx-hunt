#include <vector>
#include <functional>
#include <cstdio>
int main() {
    std::vector<bool> a, b;
    a.push_back(true); a.push_back(false);
    b = a;
    std::hash<std::vector<bool> > h;
    bool same = h(a) == h(b);
    std::printf("same=%d\n", (int)same);
    return 0;
}
