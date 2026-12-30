// std::uninitialized_move (C++17) — 移动构造到未初始化内存。
#include <memory>
#include <vector>
#include <string>
#include <cstdio>

struct Item {
    int id; std::string s;
    Item(int i, std::string v) : id(i), s(std::move(v)) {}
    Item(const Item& o) : id(o.id), s(o.s) { std::printf("copy %d\n", id); }
    Item(Item&& o) noexcept : id(o.id), s(std::move(o.s)) { std::printf("move %d\n", id); }
    ~Item() { std::printf("dtor %d\n", id); }
};

int main() {
    const int N = 3;
    Item src[N] = { Item(1,"a"), Item(2,"b"), Item(3,"c") };
    alignas(Item) unsigned char buf[sizeof(Item)*N];
    Item* dst = reinterpret_cast<Item*>(buf);
    Item* end = std::uninitialized_move(src, src + N, dst);
    std::printf("count=%d\n", (int)(end - dst));
    for (int i = 0; i < N; ++i) std::printf("%d:%s ", dst[i].id, dst[i].s.c_str());
    std::printf("\n");
    // 移动后源 string 应为空 (标准允许但此处常见)
    std::printf("src0.s.empty=%d\n", (int)src[0].s.empty());
    std::destroy(dst, dst + N);
    std::printf("destroyed\n");
    // 空区间
    std::uninitialized_move(src, src, dst);
    std::printf("empty-ok\n");
    // par 重载 (ExecutionPolicy) 仅需编译; C++17 需要 <execution>，跳过运行。
    return 0;
}
