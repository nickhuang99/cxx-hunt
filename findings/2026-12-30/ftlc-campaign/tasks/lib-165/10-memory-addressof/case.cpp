#include <memory>
#include <cstdio>
struct S { S* operator&() { return 0; } };
int main() {
    S s;
    std::printf("addr_nonnull=%d\n", (int)(std::addressof(s) != 0));
    return 0;
}
