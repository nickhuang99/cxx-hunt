// P0943R6 <stdatomic.h> in C++
#include <stdatomic.h>
#include <cstdio>
int main() {
    atomic_int x = 42;
    atomic_int y;
    atomic_init(&y, 7);
    atomic_fetch_add(&x, 1);
    std::printf("%d %d %d\n", atomic_load(&x), (int)y, ATOMIC_INT_LOCK_FREE);
    return 0;
}
