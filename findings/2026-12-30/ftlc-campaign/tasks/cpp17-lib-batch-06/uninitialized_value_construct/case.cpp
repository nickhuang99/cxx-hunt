// std::uninitialized_value_construct (C++17) — 值初始化 (value-init)。
#include <memory>
#include <cstdio>
#include <string>

struct D { int x; };  // 无用户构造函数: 值初始化为 0
struct User { int v; User() : v(9) { std::printf("User ctor\n"); } };

int main() {
    alignas(D) unsigned char bufD[sizeof(D)*3];
    D* d = reinterpret_cast<D*>(bufD);
    std::uninitialized_value_construct(d, d + 3);
    std::printf("%d %d %d\n", d[0].x, d[1].x, d[2].x);  // 全 0
    std::destroy(d, d + 3);

    alignas(User) unsigned char bufU[sizeof(User)];
    User* u = reinterpret_cast<User*>(bufU);
    std::uninitialized_value_construct(u, u + 1);
    std::printf("u.v=%d\n", u->v);
    std::destroy(u, u + 1);

    // 与 default-init 的差异: 一个 int 平凡类型缓冲区，值初始化后清零。
    alignas(int) unsigned char bufi[sizeof(int)];
    int* p = new (bufi) int(123);  // 先放一个非零值再析构后 value_construct
    std::destroy_at(p);
    std::uninitialized_value_construct(p, p + 1);
    std::printf("after-value-init=%d\n", *p);
    return 0;
}
