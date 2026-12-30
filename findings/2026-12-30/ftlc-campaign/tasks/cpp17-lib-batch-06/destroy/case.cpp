// std::destroy (C++17) — 对区间调用 destroy_at。
#include <memory>
#include <cstdio>

struct Trace {
    int id;
    Trace(int i) : id(i) {}
    ~Trace() { std::printf("~%d\n", id); }
};

int main() {
    alignas(Trace) unsigned char buf[sizeof(Trace)*4];
    Trace* t = reinterpret_cast<Trace*>(buf);
    for (int i = 0; i < 4; ++i) new (t + i) Trace(i);
    std::destroy(t, t + 4);      // 逆序? 标准按遍历顺序 (first..last)
    std::printf("done\n");
    // 空区间
    std::destroy(t, t);
    std::printf("empty-ok\n");
    return 0;
}
