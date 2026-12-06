// PR102728 对照丁（轴 B 的对照）：捕获仍然存在，但 lambda 不字面出现在 requires 里 → 不触发。
// 期望退出码：gcc16.2.0(c++20) = 0 / gcc16.2.0(c++23) = 0 / gcc11 = 0 / clang13 = 0
#include <concepts>
template<class A, class B> concept Any2 = true;
void probe() {
    int x = 0;
    auto l = [x]{ return x; };
    static_assert(requires(void (*t)()) { { t } -> Any2<decltype(l)>; });
}
