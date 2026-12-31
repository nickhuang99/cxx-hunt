#include <vector>
#include <functional>
#include <cstdio>
int main() {
    std::vector<bool> a(3, true), b(3, true), e;
    std::hash<std::vector<bool> > h;
    printf("%d %d\n", (int)(h(a) == h(b)), (int)(h(a) == h(e)));
    return 0;
}
