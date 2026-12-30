// std::uninitialized_default_construct (C++17) — 默认初始化 (default-init)。
#include <memory>
#include <cstdio>
#include <string>

struct D {
    int x;      // 默认初始化不初始化 (有默认成员初始化器则为该值)
    D() = default;
};
struct N { int v; N() { v = 7; std::printf("N ctor\n"); } };
struct P { int arr[3]; };  // trivial, 默认初始化不初始化

int main() {
    alignas(N) unsigned char bufN[sizeof(N)];
    N* n = reinterpret_cast<N*>(bufN);
    std::uninitialized_default_construct(n, n + 1);
    std::printf("n.v=%d\n", n->v);
    std::destroy(n, n + 1);

    alignas(D) unsigned char bufD[sizeof(D)];
    D* d = reinterpret_cast<D*>(bufD);
    std::uninitialized_default_construct(d, d + 1);
    std::printf("d constructed\n");
    std::destroy(d, d + 1);

    // trivial 默认初始化: 内容不初始化，这里只验证地址区间与返回值语义
    alignas(P) unsigned char bufP[sizeof(P)];
    P* p = reinterpret_cast<P*>(bufP);
    std::uninitialized_default_construct(p, p + 1);
    std::printf("p constructed\n");
    // 空区间不构造
    std::uninitialized_default_construct(p, p);
    std::printf("empty-ok\n");
    return 0;
}
