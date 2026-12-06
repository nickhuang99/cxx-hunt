// PR102728 触发轴 D（lambda 只出现在参数声明里）：不触发本缺陷。
// lambda 字面量出现在函数参数类型（且该声明带 noexcept，其操作数里也有 lambda），
// 但**没有**任何约束/requires 参与 ⇒ 与本 bug 的约束求值路径无关。
// 期望退出码：gcc16.2.0(c++20) = 0 / gcc16.2.0(c++23) = 0 / gcc11 = 0 / clang13 = 0
// 说明：参数声明里出现 lambda 的**另一种**形态（显式特化成员签名匹配，PR102721）在 gcc16 上
//       rc=1，那是另一个 bug，不在本用例、不在本报告结论内。
void h(decltype(+[]{}) p) noexcept(noexcept([]{ }())) { p(); }
int main() { h(+[]{}); }
