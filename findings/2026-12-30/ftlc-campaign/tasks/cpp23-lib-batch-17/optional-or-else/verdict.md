# optional-or-else — 判定: DIFF

**特性**：optional::or_else (P0798R8) | **page**：`utility/optional/or else`
**为什么引入**：monadic fallback on optional: if empty invoke f (must return same optional type after remove_cvref)
**引用**：cppreference 本地镜像 `en/cpp/utility/optional/or_else.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0798R8)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | e829aba82186dbed114c462b8ece4bf4 | `a=42 b=7 c=42 calls=0 d=9 moved_from=42 f_has=0~` |
| clang 23.1.7 | 0 | 0 | e829aba82186dbed114c462b8ece4bf4 | `a=42 b=7 c=42 calls=0 d=9 moved_from=42 f_has=0~` |
| ftlc 0.5.5 | 0 | 0 | e829aba82186dbed114c462b8ece4bf4 | `a=42 b=7 c=42 calls=0 d=9 moved_from=42 f_has=0~` |


## 判定依据（DIFF — known #1048 part 1）
- **case.cpp（正向）**：三方 cc=0 rc=0 同 md5（e829aba82186dbed114c462b8ece4bf4）——保持值（不调用 f）、空回落、移动、counts。
- **neg.cpp（负例，[optional.monadic]/14,17：remove_cvref 后同 optional<T> 即合法）**：`o.or_else([&]() -> std::optional<int>& { return fallback; })` — gcc/clang cc=0 打印 `42`；ftlc cc=1 `error: no matching member function for call to 'or_else'`。
- 即 **known #1048 第 1 条**，**no new issue**。
