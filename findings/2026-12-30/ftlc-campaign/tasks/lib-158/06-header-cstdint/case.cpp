#include <cstdint>
#include <cstdio>
int main() {
    int32_t a = 5;
    uint64_t b = 7;
    printf("%d %d %d\n", (int)(sizeof(int32_t) == 4), (int)(sizeof(int64_t) == 8), (int)(a + (int)b));
    return 0;
}
