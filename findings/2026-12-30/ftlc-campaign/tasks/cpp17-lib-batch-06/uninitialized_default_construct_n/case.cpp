// std::uninitialized_default_construct_n (C++17)。
#include <memory>
#include <cstdio>

struct N { int v; N() { v = 3; std::printf("N ctor\n"); } };

int main() {
    alignas(N) unsigned char buf[sizeof(N)*3];
    N* n = reinterpret_cast<N*>(buf);
    N* end = std::uninitialized_default_construct_n(n, 3);
    std::printf("count=%d v=%d\n", (int)(end - n), n[0].v);
    std::destroy(n, end);
    N* e0 = std::uninitialized_default_construct_n(n, 0);
    std::printf("zero=%d\n", (int)(e0 - n));
    return 0;
}
