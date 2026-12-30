// std::as_const (P0007R1) — C++17: 返回 const T& 引用视图，不拷贝、不改原对象、
// 触发 const 重载、阻止修改。
#include <utility>
#include <type_traits>
#include <string>
#include <cstdio>
#include <vector>

struct S {
    int v = 1;
    int get() const { return v * 10; }
    int get() { return v; }
};

void ov(int&) { std::printf("ov(non-const)\n"); }
void ov(const int&) { std::printf("ov(const)\n"); }
void byval(const std::string& s) { std::printf("byval:%s\n", s.c_str()); }

int main() {
    int x = 5;
    const int& cr = std::as_const(x);
    std::printf("same_addr=%d is_const_lvalue_ref=%d\n",
                (int)(&cr == &x),
                (int)std::is_same<decltype(std::as_const(x)), const int&>::value);
    // 触发 const 重载
    ov(x);
    ov(std::as_const(x));
    S s;
    std::printf("s.get=%d s.asconst.get=%d\n", s.get(), std::as_const(s).get());
    // 不拷贝: 大对象地址一致
    std::string big(1000, 'q');
    const std::string& rb = std::as_const(big);
    std::printf("addr_same=%d size=%zu\n", (int)(&rb == &big), rb.size());
    // 对 const 左值调用仍得到 const 左值
    const int cx = 7;
    static_assert(std::is_same<decltype(std::as_const(cx)), const int&>::value, "const lvalue");
    // 对右值调用 is_as_const 被删除 (见 repro_*.cpp，三方对照在 result.txt)
    byval(std::as_const(big));
    // 修改原对象后，视图看到新值 (同一对象)
    x = 9;
    std::printf("cr=%d\n", cr);
    // vector 元素
    std::vector<int> v{1,2,3};
    for (const int& e : std::as_const(v)) std::printf("%d", e);
    std::printf("\n");
    // 配合 std::move 的 const 拷贝语义
    std::string m = std::move(std::as_const(big));
    std::printf("big_still=%zu m=%zu\n", big.size(), m.size());
    return 0;
}
