#include <memory>
#include <cstdio>
int main() {
    int src[3] = {4, 5, 6};
    void* raw = operator new(sizeof(int) * 3);
    int* p = (int*)raw;
    std::uninitialized_copy_n(src, 3, p);
    std::printf("v=%d %d %d\n", p[0], p[1], p[2]);
    typedef int I;
    for (int i = 0; i < 3; ++i) p[i].~I();
    operator delete(raw);
    return 0;
}
