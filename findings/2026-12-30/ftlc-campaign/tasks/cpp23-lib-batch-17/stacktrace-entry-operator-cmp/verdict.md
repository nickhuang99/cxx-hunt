# stacktrace-entry-operator-cmp — 判定: DIFF

**特性**：stacktrace_entry operator== / operator<=> (P0881R7) | **page**：`utility/stacktrace entry/operator cmp`
**为什么引入**：equality + strict total order for stacktrace_entry (needed for set/map keys, sorting)
**引用**：cppreference 本地镜像 `en/cpp/utility/stacktrace_entry/operator_cmp.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0881R7)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 91c8fe3c04d6131e0b7999b7700c98b3 | `empty_eq=1 empty_cmp0=1 self_eq=1 cur_empty_ne=1 cur_cmp0=1 lt_self=0~` |
| clang 23.1.7 | 0 | 0 | 91c8fe3c04d6131e0b7999b7700c98b3 | `empty_eq=1 empty_cmp0=1 self_eq=1 cur_empty_ne=1 cur_cmp0=1 lt_self=0~` |
| ftlc 0.5.5 | 0 | 0 | f41b4251b5fa28c640c5ece879aedc80 | `empty_eq=1 empty_cmp0=1 self_eq=1 cur_empty_ne=0 cur_cmp0=1 lt_self=0~` |


## 判定依据（DIFF — known #1239）
- 三方 cc=0 rc=0；空 stacktrace_entry 的 `==`/`<=>` 三方一致（empty_eq=1 empty_cmp0=1）。
- 唯一差异 `cur_empty_ne=1`（gcc/clang）vs `0`（ftlc）：ftlc `current()` 为空 → `*st.begin()` 是空 entry，`cur == e1` 成立。根因 known #1239，**no new issue**。
