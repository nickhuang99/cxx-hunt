# basic-stacktrace-operator-cmp — 判定: DIFF

**特性**：basic_stacktrace operator== / operator<=> (P0881R7) | **page**：`utility/basic stacktrace/operator cmp`
**为什么引入**：value comparison for basic_stacktrace (size first, then lexicographical over stacktrace_entry)
**引用**：cppreference 本地镜像 `en/cpp/utility/basic_stacktrace/operator_cmp.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0881R7)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 964f116e2ef1f058f4ad902c6614dffe | `empty_eq=1 empty_cmp0=1 self_eq=1 cur_eq=0 cmp_eq=0 size_ge1=1~ne=0 le=1 ge=1~` |
| clang 23.1.7 | 0 | 0 | 964f116e2ef1f058f4ad902c6614dffe | `empty_eq=1 empty_cmp0=1 self_eq=1 cur_eq=0 cmp_eq=0 size_ge1=1~ne=0 le=1 ge=1~` |
| ftlc 0.5.5 | 0 | 0 | 507e85216205553f0498ee02f40aa582 | `empty_eq=1 empty_cmp0=1 self_eq=1 cur_eq=1 cmp_eq=1 size_ge1=0~ne=0 le=1 ge=1~` |


## 判定依据（DIFF — known #1239）
- 三方 cc=0，rc=0。差异来自 ftlc `<stacktrace>` 空壳（known #1239）：`std::stacktrace::current()` 返回空栈 →
  chained 结果 `cur_eq=1 cmp_eq=1 size_ge1=0`，而 gcc/clang `current()` 非空 → `cur_eq=0 cmp_eq=0 size_ge1=1`。
- 比较运算符本身语义正确（空 vs 空 eq=1、<=>==0；`a==a` 恒 1；`!=`/`<=`/`>=` 由 <=> 合成正确）。
- 根因属 known #1239（stacktrace empty stub），**no new issue**。
