# N4268 — Allow constant evaluation for all non-type template arguments

## 判定
**DIFF** —— 正例 case.cpp 三方一致（支持）；负例 neg_subobject.cpp 仅 ftlc 接受（C++17 应 ill-formed）→ 见 issue-draft.md

## 为什么引入（[why]）
C++14 起非类型模板实参只允许某些形式（如 &Var、&Class::member）；N4268 改为「任何 constant expression 且（必要时）经数组-指针/限定转换的 converted constant expression」，从而 `X<ai>`, `Z<y>`, `W<b>` 等 cppreference 例子在 C++17 合法。同时 C++17 仍禁止实参指到子对象（`&arr[2]` 这种直到 C++20 才放宽，[temp.arg.nontype]/6 只禁更窄的一批）。
依据：cppreference language/template_parameters.html（"since C++17: template <const int * pci> ... X<ai> xi; ..." 例子块）；草案 /mnt/sda3/diabloforum/cxx-2026-12-02/temp.arg.nontype.html（[temp.arg.nontype] 例 2）；旧 C++14 规则见同一 cppreference 页 "(until C++17) In particular, this implies that ... addresses of array elements ... cannot be used"。

## 用例
- `case.cpp`：cppreference C++17 例子的完整集合（数组退化为 const int*、const Y&、int (&)[5]、成员指针 `PM<&Y::v>`）。
- `neg_subobject.cpp`：`X<&arr[2]>` —— C++17 非法（gcc/clang 都拒），ftlc 接受。
- `neg_string_literal.cpp`：`S<"hi">` —— 三方都拒。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp | neg_subobject.cpp | neg_string_literal.cpp |
|---|---|---|---|
| gcc 16.2.0 | cc=0 run=0 `0 42 5 42` | **cc=1** `'& arr[2]' is not a valid template argument ...` | cc=1 |
| clang 23.1.7 | cc=0 run=0 `0 42 5 42` | **cc=1** `non-type template argument refers to subobject '&arr[2]'` | cc=1 |
| ftlc 0.5.5 | cc=0 run=0 `0 42 5 42` | **cc=0 run=0**（接受） | cc=1 `expression is not an integer constant` |

## 补充实测
- `neg_subobject.cpp` 在 `-std=c++20` 下 gcc/clang 改为接受（cc=0）—— 说明 gcc/clang 的拒绝是 C++17 语义，ftlc 的接受是 C++20 语义；ftlc 对 `-std=c++17` 与 `-std=c++23` 行为完全相同（`-std` 不切换语言版本）。

## 诊断依据
- C++17 的 [temp.arg.nontype] 禁止 "subobject" 类实参：cppreference template_parameters.html 的 "until C++17 ... In particular ... addresses of array elements ... cannot be used as template arguments"；gcc 报错文本即引用此条。
- 正例输出 md5 三方一致：ef43cece700d。
