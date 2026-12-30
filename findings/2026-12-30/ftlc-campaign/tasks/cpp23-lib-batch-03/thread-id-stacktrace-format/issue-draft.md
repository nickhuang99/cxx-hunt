# Issue draft — P2693R1 Formatting std::thread::id and std::stacktrace: ftlc cannot std::format a std::basic_stacktrace / stacktrace_entry

**状态**：草稿（HP 复核后才提）。**查重**：2026-12-30 已查 GitHub（rysana-os/ftlc）：
#1239（`<stacktrace>` compiles but returns empty stub, `current().size()==0`）是不同的缺陷（运行期空 stub），
#701 是 feature-test 宏清单；本条是编译期 formatter 缺失/失败。未见重复。
**版本**：ftlc 0.5.5 (x64-linux)，源码 HEAD 04df8fc49ed8。gcc 16.2.0 / clang 23.1.7 对照。
**类别**：std library / <format> + <stacktrace>（P2693R1 formatter 特化）。

## 最小复现

`repro_stacktrace_format.cpp`：

```cpp
#include <format>
#include <stacktrace>
#include <cstdio>
int main(){ std::stacktrace st = std::stacktrace::current(); std::string s = std::format("{}", st); std::printf("%zu\n", s.size()); }
```

`repro_stacktrace_format_entry.cpp`（stacktrace_entry 也失败）：

```cpp
#include <format>
#include <stacktrace>
#include <cstdio>
int main(){ std::stacktrace st = std::stacktrace::current(); std::string s = std::format("{}", *st.begin()); std::printf("%s\n", s.c_str()); }
```

## 实测（-std=c++23 -O0）

| 编译器 | compile rc | 运行 |
|---|---|---|
| gcc 16.2.0 | 0（需 `-lstdc++exp`；只用 `-c` 也 cc=0） | 打印栈帧（非空） |
| clang 23.1.7（gcc16 头） | 0（`-lstdc++exp`；`-c` 也 cc=0） | 打印栈帧（非空） |
| ftlc 0.5.5 | **1**：`error: incomplete type 'std::tuple_size<std::stacktrace_entry>'`（instantiated from here: `formatter<stacktrace_entry>::format`） | — |

对照：`case.cpp` 的 thread::id 部分 3 方一致（cc=0，md5 `67ae6451c7920372d455bf0d86ea76fa`，`format==ostream`）。
入口 `std::format("{}", st)` 一旦实例化 formatter<stacktrace_entry> 就失败，连 `-c` 编译都过不了。

## 规范依据

- P2693R1 (C++23) 为 `std::basic_stacktrace<Alloc>` 与 `std::stacktrace_entry` 增加 `formatter` 特化；
  本地 cppreference `cpp/utility/basic_stacktrace.html` 的 Helper classes 列有 `formatter<std::basic_stacktrace>`；
  `cpp/utility/format/formatter.html` 的特化表含 std::thread::id（C++23）。
- ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/format.formatter.spec.html`（[format.formatter.spec]）列 `formatter<basic_stacktrace<Alloc>>` / `formatter<stacktrace_entry>`。
- 同文件 helper 已存在（ftlc 的 formatter 在 stdlib 镜像里），但 `std::tuple_size<std::stacktrace_entry>` 不完整 → formatter 报错。

## 期望

ftlc 与 gcc/clang 一样接受并编译出可运行程序（stacktrace 内容本身可以是已知 #1239 的空 stub，但必须能过编译）。
