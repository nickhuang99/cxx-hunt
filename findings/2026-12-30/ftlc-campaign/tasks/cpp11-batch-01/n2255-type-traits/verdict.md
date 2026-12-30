# N2255 — Compiler support for type traits（N2255/N2984/N3142，C++11 <type_traits>）

## 判定
**DIFF** —— 主用例 case.cpp 三方一致（cc=0 run=0，md5 `a726731988df`）；但 `std::is_literal_type`（N2255 引入的 C++11 特征）gcc/clang 接受、ftlc 编译报错 → 见 min.cpp / issue-draft.md。

## 为什么引入（[why]）
C++11 把 Boost/TR1 的类型特征收编进 `<type_traits>`，提供编译期类型分类与变换（is_pod、is_standard_layout、is_trivially_copyable、alignment_of、aligned_storage、conditional、decay、common_type/is_constructible…）。

## 用例
- `case.cpp`：is_pod / is_standard_layout / is_trivially_copyable / is_empty / alignment_of / conditional / decay / common_type / is_constructible / aligned_storage 放置 new；输出 `3 4.5 1 16`，三方一致。
- `min.cpp`：`std::is_literal_type<int>::value` 与 `std::is_literal_type<L>::value` —— gcc/clang cc=0 run=0 输出 `1 1`（md5 4439a7a296ee）；ftlc cc=1 `error: use of undeclared identifier 'is_literal_type'`。
- 范围探测：87 个 C++11 type traits 逐一 ts-only 编译，gcc/clang 全 0，ftlc 仅 is_literal_type 一项 1；其余 86 个三方一致。
- 根因线索：ftlc 的 `__is_literal_type` 内建及 sema 分支存在（src/front/sema_templates.cpp:10980），但内嵌 `<type_traits>`（src/rt/prelude/type_traits.hpp）没有 `std::is_literal_type`。
- 备注：`std::is_final`（C++14 加入）ftlc `-std=c++11` 接受而 gcc/clang 拒，属 docs/differences.md「低于 c++26 都按 C++23 编译」的 by-design 差异，不计入本 DIFF。

## 实测（-std=c++11 -O0）
| 文件 | gcc | clang | ftlc |
|---|---|---|---|
| case.cpp | cc0 run0 md5 a726731988df | 同 | 同 |
| min.cpp | cc0 run0 `1 1` | cc0 run0 `1 1` | **cc1** undeclared identifier `is_literal_type` |

## 查重
GitHub search（repo:rysana-os/ftlc，2026-12-30）：`is_literal_type` total 0；`literal_type in:title,body` total 0；`type_traits` 59 条均不相关。记录见 issue-draft.md。

## 文献
- cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/type_traits.html`；`11.html` N2255/N2984/N3142；ISO [meta.unary.prop]。
