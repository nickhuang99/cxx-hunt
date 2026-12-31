#include <cstddef>
#include <cstdio>
int main() {
    std::size_t z = 0;
    printf("%d %d %d\n", (int)(sizeof(std::max_align_t) > 0), (int)(z == 0), (int)(offsetof(struct S { int a; int b; }, b) > 0));
    return 0;
}
