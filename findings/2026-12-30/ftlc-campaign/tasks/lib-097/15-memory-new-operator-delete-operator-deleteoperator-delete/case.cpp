#include <new>
#include <cstdio>
int main() {
    int* p = static_cast<int*>(::operator new(sizeof(int)));
    *p = 5;
    ::operator delete(p);
    int* a = new int[3];
    ::operator delete[](a);
    std::printf("ok=%d\n", 1);
    return 0;
}
