#include <new>
#include <cstdio>
int main() {
    int* p = new (std::nothrow) int[4];
    int* q = new (std::nothrow) int(5);
    std::printf("ok=%d q=%d\n", (int)(p != nullptr), *q);
    delete[] p; delete q;
    const char* sc = "x";
    std::printf("sizeof=%d\n", (int)(sizeof(std::nothrow_t) >= 1 && sc[0] == 'x'));
    return 0;
}
