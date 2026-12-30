# N1653 — C99 preprocessor（C++11）

## 判定
**支持** —— case.cpp 三方一致（cc=0 run=0，stdout md5 `a8352a08ee81`）。
补充实测（外围探针）：`_Pragma("…")`、变参宏空参调用、嵌套转发三方均一致。

## 为什么引入（[why]）
C++98 的预处理器只支持 C89 的固定形参宏，C 库风格的日志宏无法转发可变数量参数；C++11 采用 C99 的变参宏（`__VA_ARGS__`、`#__VA_ARGS__`、`##` 对 `__VA_ARGS__` 的处理，[cpp.replace]）。

## 用例
- `case.cpp`：`#define LOG(fmt, ...) printf(fmt, __VA_ARGS__)`、`STR(...) #__VA_ARGS__`、`CAT(a,b) a##b`、`NARG(a, ...) 1 + sizeof(#__VA_ARGS__)`、`CNT(...)`。
- 输出：`42 va 2.5` / `str=a, b, c len=7` / `cat=7 n=9` / `cnt=a, b, c, d`。

## 实测（-std=c++11 -O0）
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | a8352a08ee81 |
| clang 23.1.7 | 0 | 0 | a8352a08ee81（有 -Wformat 警告，与本 feature 无关） |
| ftlc 0.5.5 | 0 | 0 | a8352a08ee81 |

## 文献
- cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/preprocessor/replace.html`（variadic macros, since C++11）。
- cppreference `11.html`：C99 preprocessor — gcc 4.3 / clang Yes / msvc 19.0。
