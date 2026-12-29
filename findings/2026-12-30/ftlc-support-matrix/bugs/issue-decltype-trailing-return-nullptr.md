# FTLC 新 bug：`auto (*p)(double) -> int = nullptr;` 时 p 被当成 std::nullptr_t

发现 2026-12-30（来自 study/2026-12-12/examples/declarations-0.cpp 29 号文件矩阵）。
最小复现（gcc16.2 / clang23.1.7 均接受）：

```cpp
#include <type_traits>
int f(double){ return 1; }
auto (*p)(double) -> int = nullptr;
static_assert(std::is_same_v<decltype(p), int(*)(double)>);   // ftlc: static assertion failed
int main(){ p = f; p(1.0); }                                   // ftlc: error: called object is not a function
```

实测（ftlc 0.5.5 -std=c++23 -fsyntax-only）：

| 变体 | gcc | clang | ftlc |
|---|---|---|---|
| `auto (*p)(double) -> int = nullptr;` (h2) | 0 | 0 | **1**（`is_same_v` false） |
| `auto (*p)() -> int = nullptr;` (h4) | 0 | 0 | **1** |
| `auto (*p)(double) -> int = 0;` (h5) | 0 | 0 | **1**（`unable to deduce 'int (*)(double)' from 'int'`） |
| `auto (*p)(double) -> int = &f;` (h3) | 0 | 0 | 0 |
| `int (*p)(double) = nullptr;` (h1) | 0 | 0 | 0 |
| `auto p = nullptr;` (h6) | 0 | 0 | 0 |

运行期实测（ftlc 编）：`decltype(p)` == std::nullptr_t 为 1、== int(*)(double) 为 0；gcc 相反。
→ 带 trailing return type 的 `auto (*p)(T) -> R` 变量声明，当初始化器是 `nullptr`/`0` 时，
ftlc 似乎用初始化器去推导 p 的类型（把 p 当作 `auto p = nullptr` 的 nullptr_t），而不是使用已显式给出的
函数指针类型；用 `=&f` 时正常。
同族线索：`auto (*p)(double) -> int = 0;` 报 unable to deduce（`0` 被当成 int）。
未提 issue（截至此笔记），待查重后提。
