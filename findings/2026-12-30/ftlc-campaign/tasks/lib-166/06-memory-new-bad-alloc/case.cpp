#include <new>
#include <cstdio>
int main() {
    try { throw std::bad_alloc(); }
    catch (const std::exception& e) { std::printf("caught=%d\n", (int)(e.what() != 0)); }
    return 0;
}
