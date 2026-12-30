#include <new>
#include <cstdio>
int main() {
    bool caught = false;
    try { throw std::bad_alloc(); } catch (const std::exception& e) { caught = true; std::printf("what_nonempty=%d\n", (int)(e.what()[0] != '\0')); }
    std::printf("caught=%d\n", (int)caught);
    return 0;
}
