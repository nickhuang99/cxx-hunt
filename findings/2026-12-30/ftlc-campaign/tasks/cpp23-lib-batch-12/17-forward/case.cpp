// feature: std::forward (C++11; C++23 相关: 对 tuple-like 的 forward_like? 这里是 utility/forward 页)
// page: utility/forward (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/forward.html)
// ISO: [forward] — template<class T> constexpr T&& forward(remove_reference_t<T>& t) noexcept;
//                 template<class T> constexpr T&& forward(remove_reference_t<T>&& t) noexcept;
// why: 完美转发：把 T&& 形参原样（保留值类别）传给下一层显式指定的模板实参 T，
//      令构造函数代理、make_unique 等能区分左值/右值重载。
// case: 典型用法（lvalue/rvalue 重载分派、可变参数包转发、const 传播）
//       + 边界（forward 是 constexpr + noexcept；std::move 对比）
// NOTE: ftlc 的 std::forward<const int&>(ci) 类型变成 const int（丢引用）→ DIFF，见 repro_min.cpp
#include <utility>
#include <memory>
#include <string>
#include <cstdio>
#include <type_traits>

struct A {
    int kind;
    explicit A(int&) : kind(0) {}
    explicit A(int&&) : kind(1) {}
};

template <class T, class... Args>
std::unique_ptr<T> my_make_unique(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

template <class T> constexpr bool is_nothrow_fwd =
    noexcept(std::forward<T>(std::declval<std::remove_reference_t<T>&>()));

struct Getter {
    int i = 1;
    int get() & { return i; }
    int get() && { return i * 10; }
};

int main() {
    // (1) 左值 → 走 int& 重载 (kind 0)；右值 → 走 int&& 重载 (kind 1)
    int x = 1;
    auto p1 = my_make_unique<A>(x);
    auto p2 = my_make_unique<A>(2);
    auto p3 = my_make_unique<A>(std::move(x));

    // (2) 边界: const 传播 —— const 左值转发后仍是 const&
    const int ci = 5;
    static_assert(std::is_same_v<decltype(std::forward<int&>(x)), int&>);
    static_assert(std::is_same_v<decltype(std::forward<int>(1)), int&&>);

    // (3) 边界: constexpr + noexcept
    static_assert(is_nothrow_fwd<int&> && is_nothrow_fwd<int>);
    constexpr int cfw = [] {
        int v = 3;
        return std::forward<int&>(v);
    }();

    // (4) 典型: 多参数包转发到 string 构造（3 参数）
    auto ps = std::make_unique<std::string>(3, 'z');
    // (5) 典型的 && 限定成员经 forward 选右值版本
    Getter g;
    int gv = std::forward<Getter>(g).get();      // rvalue → 10
    int gl = std::forward<Getter&>(g).get();     // lvalue → 1

    std::printf("k=%d,%d,%d cfw=%d ps=%s g=%d,%d\n",
                p1->kind, p2->kind, p3->kind, cfw, ps->c_str(), gv, gl);
    return 0;
}
