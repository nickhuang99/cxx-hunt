#include <cinttypes>
#include <cstdio>
int main() {
    int64_t v = 42;
    printf("%" PRId64 " %d\n", v, (int)(INT64_MAX > 0));
    return 0;
}
