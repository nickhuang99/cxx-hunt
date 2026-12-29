# P0001R1 — Remove deprecated use of the register keyword

## 判定
**DIFF（gcc≠clang，非 ftlc 候选 bug）**：三方在 `register` 上宽严不一致。

## 为什么引入（[why]）
`register` 自 C++11 弃用（可由编译器忽略），且从未被认为有意义；P0001R1 在 C++17 删除该存储类说明符，使其成为不合法声明。
依据：cppreference language/storage_duration.html（"register (until C++17)"）；草案 /mnt/sda3/diabloforum/cxx-2026-12-02/diff.cpp14.dcl.dcl.html（[diff.cpp14.dcl.dcl] p1："Removal of register storage-class-specifier ... a declaration utilizing the register storage-class-specifier is ill-formed ... The specifier can simply be removed"）。

## 用例
- `case.cpp`：`int main(){ register int x = 1; return x - 1; }`（C++17 应 ill-formed）。
- `pos_no_register.cpp`：去掉 `register` 后三方都接受（正控）。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp | pos_no_register.cpp |
|---|---|---|
| gcc 16.2.0 | cc=0，**warning** `ISO C++17 does not allow 'register' storage class specifier [-Wregister]`；加 `-pedantic-errors` → error（rc=1） | cc=0 |
| clang 23.1.7 | **cc=1 error** `ISO C++17 does not allow 'register' storage class specifier [-Wregister]` | cc=0 |
| ftlc 0.5.5 | cc=0 run=0，**无任何诊断**（`-Wall`/`-Weverything`/`-pedantic-errors` 均无） | cc=0 |

## 结论
- 最小复现即 `case.cpp`（1 行）；正控 `pos_no_register.cpp`。
- 不属于 SANDBOX.md §5 的 DIFF（gcc=clang 而 ftlc 异）→ 不附 issue-draft，仅记 DIFF 备注。
- gcc 默认只是警告（可被 -pedantic-errors 升级），clang 默认 error，两者已不一致 → 按 SANDBOX.md §5 四态定义，不构成「gcc=clang 而 ftlc 异」的 ftlc 候选 bug；记 DIFF 备注。
- ftlc 既不报错也不报警告，在 `-std=c++17` 下静默接受 —— 与 `-std` 不切换语言版本、ftlc 整体按 C++23 处理的同源表现。
