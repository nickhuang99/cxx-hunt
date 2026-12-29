# N4267 — u8 character literals

## 判定
**DIFF**（候选 bug；与 issue #16 的 by-design 声明部分重叠，见 issue-draft.md）

## 为什么引入（[why]）
C++17 需要一种字面量表达 UTF-8 单字符（`u8'x'`），其值等于对应的 UTF-8 编码单元、类型 `char`（C++17）。C++20 起才改为 `char8_t`。
依据：cppreference language/character_literal.html（(2) `u8'c-char'` since C++17；`u8` → char in C++17, char8_t in C++20）；草案 lex.ccon.html（当前草案是 char8_t，对应 C++20+）。

## 用例
- `case.cpp`：`static_assert(std::is_same<decltype(u8'a'), char>::value)` + 值/转义/大小（`sizeof(u8'A')==1`）+ printf。
- `min.cpp`：仅一条 static_assert 验证 `decltype(u8'a')` 是 `char`。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp / min.cpp |
|---|---|
| gcc 16.2.0 | cc=0 run=0 `Z 127 1` |
| clang 23.1.7 | cc=0 run=0 `Z 127 1` |
| ftlc 0.5.5 | **cc=1** `error: static assertion failed: u8 char literal has type char in C++17` |

## 根因
ftlc 的 `decltype(u8'a')` 是 `char8_t`（用 `Show<decltype(u8'a')>` 模板诊断得到 `Show<char8_t>`；`u8'a' + 1` == 98）。它把所有 `-std=` 当同一语言版本（`__cplusplus` 恒为 202302L），按 C++23 语义处理 u8 字面量。issue #16（已 closed，jrysana：By design: FTLC compiles C++ as C++23 today）就是同一问题对 u8 **字符串**字面量的表述 —— 但对 **字符**字面量 N4267 的 C++17 语义同样被破坏。
期望输出（gcc=clang）：`Z 127 1`（md5 6e107ec39c55）。
