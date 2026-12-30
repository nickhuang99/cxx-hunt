# optional-and-then — 判定: DIFF

**特性**：optional::and_then (P0798R8) | **page**：`utility/optional/and then`
**为什么引入**：monadic chaining on optional: invoke f with the contained value, f must return an optional
**引用**：cppreference 本地镜像 `en/cpp/utility/optional/and_then.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0798R8)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 9252495cd306aea3013d0cfee6ee6f02 | `a=42 b_has=0 c=21 d=6 o_moved=1~chain=20~` |
| clang 23.1.7 | 0 | 0 | 9252495cd306aea3013d0cfee6ee6f02 | `a=42 b_has=0 c=21 d=6 o_moved=1~chain=20~` |
| ftlc 0.5.5 | 0 | 0 | 9252495cd306aea3013d0cfee6ee6f02 | `a=42 b_has=0 c=21 d=6 o_moved=1~chain=20~` |


## 判定依据（DIFF — known #1048 part 2）
- **case.cpp（正向）**：三方 cc=0 rc=0，md5 逐字节一致（9252495cd306aea3013d0cfee6ee6f02）——4 个重载（& / const& / && / const&&）+ 链式 + 移动到 optional<string> 全部正确。
- **neg.cpp（负例，[optional.monadic]/2,5：F 必须返回 optional 特化）**：gcc/clang cc=1（`static assertion failed: the function passed to std::optional<T>::and_then must return a std::optional`）；ftlc cc=0 且运行打印 `42`（收下 ill-formed 调用）。
- 即 **known #1048 第 2 条**（optional monadic ops accept invalid result type），**no new issue**。
