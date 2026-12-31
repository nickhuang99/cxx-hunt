#include <new>
#include <cstdio>
int main() {
    void* p = operator new(16);
    operator delete(p);
    void* q = operator new[](8);
    operator delete[](q);
    std::printf("ok=%d\n", (int)(p != 0 && q != 0));
    return 0;
}
