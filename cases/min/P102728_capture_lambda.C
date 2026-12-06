// PR102728 触发轴 B（带捕获 lambda）：[x]{ return x; } 字面量出现在 return-type-requirement 里，
// 目标概念 Any2 恒真 ⇒ 该要求按标准恒为 TRUE（与闭包类型是什么无关）。
// 期望退出码：gcc16.2.0(c++20) = 1 / gcc11.4.0 = 1 / clang13.0.1 = 0
// ⚠ 归因（诚实边界）：GCC 的这条诊断是 "no matching function for call to
//    <lambda()>::._anon_0(<brace-enclosed initializer list>)"，即**闭包对象构造**失败，
//    与 PR 99546 comment #24 记录的 r15-9212 回归逐字相同；它不是 102728 的
//    「约束求值把伪诊断当 false」路径。故本用例是**同族不同根因**的触发，见报告 §8 轴 B。
// 对照 P102728_capture_hoisted.C：捕获存在但 lambda 不字面出现在 requires 里 → rc=0。
#include <concepts>
template<class A, class B> concept Any2 = true;   // 2 个参数位：第 1 个由 decltype((t)) 隐式填入
void probe() {
    int x = 0;
    static_assert(requires(void (*t)()) { { t } -> Any2<decltype([x]{ return x; })>; });
}
