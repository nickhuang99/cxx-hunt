# issue-draft — P0881R7/P2301R1 std::stacktrace: ftlc compiles it but returns an empty stub

**状态：候选 DIFF（HP 复核后再提）** · feature: Stacktrace library (P0881R7 / P2301R1) · ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8

## 最小复现 `repro_min.cpp`

```cpp
#include <stacktrace>
#include <cstdio>
int main() { std::printf("%d\n", (int)(std::stacktrace::current().size() >= 1)); }
```

命令（-std=c++23 -O0，沙盒 mktemp）:

```
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++23 -O0 repro_min.cpp -o ftlc.out && ./ftlc.out
/mnt/sda1/gccdev/install/bin/g++ -std=c++23 -O0 repro_min.cpp -o gcc.out -lstdc++exp && ./gcc.out
clang-23 -std=c++23 -O0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu repro_min.cpp -o clang.out -L/mnt/sda1/gccdev/install/lib64 -L/mnt/sda1/gccdev/install/lib64/../lib/gcc/x86_64-pc-linux-gnu/16.2.0 -lstdc++ -lstdc++exp && ./clang.out
```

## 实测结果

| 编译器 | compile rc | run rc | stdout |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `1` (md5 b026324c6904b2a9cb4b88d6d61c81d1) |
| clang 23.1.7 | 0 | 0 | `1` (md5 b026324c6904b2a9cb4b88d6d61c81d1) |
| ftlc 0.5.5 | 0 | 0 | `0` (md5 897316929176464ebc9ad085f31e7284) |

完整 case.cpp 同理：gcc/clang 输出 `nonempty=1 has_inner=1 total_ge1=1`（md5 c222fa4fd35ad597e2ef35ae4e37f3bd），ftlc 输出
`nonempty=0 has_inner=0 total_ge1=0`（md5 cab002f253fefd0dfa0f4ee6c33fc01c），三方 compile rc 全 0。

## 源码定位（ftlc 源码树 /tmp/rysana-os-ftlc-04df8fc）

`src/rt/prelude/locale.hpp:1004-1055`：`basic_stacktrace` 是空壳——
`static basic_stacktrace current(...) { return basic_stacktrace(); }`、`size()` 恒 0、`empty()` 恒 true、
`begin()/end()` 恒 nullptr、`operator[](size_type)` 直接 `__builtin_trap()`。
即 `<stacktrace>` 通过了编译（无诊断、无 "FTLC does not support"），运行时静默给出空栈；访问 `st[0]` 会 SIGILL（退出码 132）。
`__cpp_lib_stacktrace` 宏在 ftlc 中也未定义（gcc/clang 为 202011L）——该宏缺失属 known #701。

## 期望

- 要么实现真实回溯（gcc/clang 输出 size>=1），要么像其它未支持特性那样在编译期报 `error: FTLC does not support ...`（docs/differences.md 的约定），而不是静默 0 结果。

## GitHub 查重记录（repo:rysana-os/ftlc, 2026-12-30）

`curl -4 -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+<kw>"`：

| 关键词 | total_count | 命中 |
|---|---|---|
| `stacktrace` | 1 | #701 (`<version>`: 43 feature-test macros are not defined and 15 have an older value) — 只覆盖宏缺失，不覆盖 stub 行为 |
| `basic_stacktrace` | 0 | — |
| `stacktrace+stub` | 0 | — |

结论：没有已报 issue 描述「stacktrace 编译通过但恒空 + operator[] trap」；#701 仅涵盖 `__cpp_lib_stacktrace` 缺失（不重报）。
