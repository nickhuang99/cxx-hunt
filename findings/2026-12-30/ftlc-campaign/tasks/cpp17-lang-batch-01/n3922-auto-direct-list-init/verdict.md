# N3922 — DR11: New auto rules for direct-list-initialization

## 判定
**DIFF** —— 正例 case.cpp 三方一致（支持）；负例 min.cpp 仅 ftlc 接受（C++17 应 ill-formed）→ 见 issue-draft.md

## 为什么引入（[why]）
C++11 起 `auto x{1}` 推成 `std::initializer_list<int>`，与 `auto x = 1` 不一致、反直觉；N3922（DR，C++17 起回填）规定直接列表初始化 `auto x{1}` 推出 `int`，`auto x{1,2}` 变为 ill-formed；`auto x = {1,2}` 保持 initializer_list。
依据：/mnt/sda3/diabloforum/cxx-2026-12-02/diff.cpp14.dcl.dcl.html（[diff.cpp14.dcl.dcl] p2 示例：`auto x1 {1}; // was std::initializer_list<int>, now int` / `auto x2 {1,2}; // ... now ill-formed`）；cppreference language/auto.html、language/direct_initialization.html。

## 用例
- `case.cpp`：`auto i{42}; auto l{7L}; auto d{2.5}; auto l2 = {1,2,3};` + `static_assert(is_same<...>)`（穿透：验证类型、不只验证值）。
- `min.cpp`（负例）：`int main(){ auto x{1,2}; return (int)x.size() - 2; }` —— C++17 下必须被拒。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp | min.cpp |
|---|---|---|
| gcc 16.2.0 | cc=0 run=0 `42 7 2.5 3` | cc=1 `error: direct-list-initialization of 'auto' requires exactly one element [-fpermissive]` |
| clang 23.1.7 | cc=0 run=0 `42 7 2.5 3` | cc=1 `error: initializer for variable 'x' with type 'auto' contains multiple expressions` |
| ftlc 0.5.5 | cc=0 run=0 `42 7 2.5 3` | **cc=0 run=0**（静默接受） |

## 补充实测（根因）
`-std` 在 ftlc 中不改变语言版本：`auto x{1,2}` 在 ftlc `-std=c++17` 与 `-std=c++23` 都接受，且推断类型为 `std::initializer_list<int>`（static_assert 验证）；gcc/clang 在 C++17/C++23 都拒绝。ftlc `-dM -E` 显示 `__cplusplus=202302L` 对所有 -std 都是同一个值。与 issue #16（jrysana 回复：By design: FTLC compiles C++ as C++23 today）一致 —— 但 C++23 也禁止 `auto x{1,2}`，故这是真实缺陷而非纯标准版本差异。

## 诊断依据
- [diff.cpp14.dcl.dcl] p2；[dcl.type.auto.deduct]（草案 `dcl.spec.auto.html` / `dcl.type.auto.deduct.html`）：initializer 为 braced-init-list 时须为单个 brace-enclosed assignment-expression。
- 输出 md5：gcc=clang=ftlc=e114dd1e4930。
