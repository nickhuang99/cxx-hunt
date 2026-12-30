# issue-draft — N2255: `std::is_literal_type` 缺失（C++11 `<type_traits>` 特征），gcc/clang 接受而 ftlc 报未声明

状态：**草案**（HP 复核后才提 issue）

## Version
ftlc 0.5.5 (x64-linux) — binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7（源码 HEAD 04df8fc49ed8）

## Command
```
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++11 -O0 min.cpp -o a.out
```

## Source (min.cpp)
```cpp
#include <type_traits>
#include <cstdio>
struct L { int v; };
int main(){ std::printf("%d %d\n", (int)std::is_literal_type<int>::value, (int)std::is_literal_type<L>::value); return 0; }
```

## Expected
`std::is_literal_type` 是 N2255（C++11 类型特征）引入的标准库特征（[meta.unary.prop]；C++17 deprecated，C++20 移除——但 ftlc 对 `-std=c++11` 按 C++23 编译，故对 `-std=c++17` 也应存在）。gcc 16.2.0 与 clang 23.1.7 在 `-std=c++11` 下均接受并输出 `1 1`（cc=0 run=0，md5 4439a7a296ee）。

## Got
```
min.cpp:6:41: error: use of undeclared identifier 'is_literal_type'
```
ftlc cc=1。同一 TU 中 `__is_literal_type(L)` 内建是支持的（`__is_literal_type` 与 `is_literal_type` 的语义分支都在 src/front/sema_templates.cpp:10980 —— 说明后端计算已有，只是 `<type_traits>` 内嵌库里没有 `std::is_literal_type` 这个别名模板；src/rt/prelude/type_traits.hpp 里 grep 不到 `is_literal_type`）。

## Scope probe (实测)
- 87 个 C++11 `<type_traits>` 特征逐一探测（每个 `-fsyntax-only` 单独编译）：gcc/clang 全 0，ftlc 仅 `is_literal_type` 一项 cc=1；其余 86 个三方一致（87 探测中 gcc/clang/ftlc 三方同 rc 的 86 个）。
- 另一个 ftlc 行为差异：`std::is_final`（C++14 加入，不属 N2255 C++11 清单）在 ftlc `-std=c++11` 下被接受（cc=0 run=0 输出 `0`），gcc/clang 拒（`'is_final' is not a member of 'std'`）—— 这与 docs/differences.md「Every -std=c++ value below c++26 compiles C++23」一致，属 known by-design 差异，**不**随本 issue 报。
- 主用例 case.cpp（is_pod/is_standard_layout/is_trivially_copyable/alignment_of/aligned_storage/conditional/decay/common_type/is_constructible）三方完全一致（md5 a726731988df）。

## 查重记录（GitHub Search API, repo:rysana-os/ftlc，2026-12-30 本机实测）
| 关键词 | total | 命中 |
|---|---|---|
| `is_literal_type` | 0 | 无 |
| `literal_type in:title,body` | 0 | 无 |
| `type_traits` | 59 | 15 条命中均不相关（#647 is_same_v 取地址、#1119 nothrow conversion、#343 nothrow_move_constructible 等） |

## 标准引用
- cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/type_traits.html`（is_literal_type，since C++11，deprecated C++17，removed C++20）；`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/11.html`（N2255 "Compiler support for type traits"）。
- ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（[meta.unary.prop]）。
- N2255 "Type Traits"（ C++11 库特性）。
