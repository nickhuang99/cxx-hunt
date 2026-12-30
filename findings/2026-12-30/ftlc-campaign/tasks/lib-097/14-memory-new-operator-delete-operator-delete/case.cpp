#include <new>
#include <cstdio>
int main() {
    void* raw = ::operator new(sizeof(int));
    int* p = static_cast<int*>(raw);
    *p = 9;
    int v = *p;
    ::operator delete(raw);
    int* a = new int[4];
    a[0] = 1; a[3] = 2;
    int s = a[0] + a[3];
    ::operator delete[](a);
    std::printf("v=%d sum=%d\n", v, s);
    return 0;
}
