// std::destroy_at (C++17) — 就地调用析构函数。
#include <memory>
#include <cstdio>
#include <new>

struct A {
    int v;
    A(int x) : v(x) { std::printf("A(%d)\n", v); }
    ~A() { std::printf("~A(%d)\n", v); }
};

int main() {
    alignas(A) unsigned char buf[sizeof(A)];
    A* a = new (buf) A(5);
    std::destroy_at(a);
    // 再构造到同一块内存，验证 destroy_at 后内存可复用
    A* b = new (buf) A(6);
    std::printf("b=%d\n", b->v);
    std::destroy_at(b);
    // 对平凡类型也合法
    alignas(int) unsigned char bi[sizeof(int)];
    int* p = new (bi) int(42);
    std::destroy_at(p);
    std::printf("trivial-ok\n");
    return 0;
}
