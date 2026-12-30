# declval — 判定: 支持

**特性**：std::declval ((C++11; [declval] C++14 return type)) | **page**：`utility/declval`
**为什么引入**：helper that turns any type T (incl. incomplete / no-default-ctor) into an unevaluated xvalue expression for decltype / SFINAE
**引用**：cppreference 本地镜像 `en/cpp/utility/declval.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` ((C++11; [declval] C++14 return type))

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 86649c408ec177825ddf7b998eab60ac | `rref=1 lref=1 void=1 nodef=1 add=1 n=3~` |
| clang 23.1.7 | 0 | 0 | 86649c408ec177825ddf7b998eab60ac | `rref=1 lref=1 void=1 nodef=1 add=1 n=3~` |
| ftlc 0.5.5 | 0 | 0 | 86649c408ec177825ddf7b998eab60ac | `rref=1 lref=1 void=1 nodef=1 add=1 n=3~` |


## 判定依据（支持）
- 三方 cc=0 rc=0，输出 md5 逐字节一致（86649c408ec177825ddf7b998eab60ac）。
- 覆盖：[declval] 返回 T&&（引用折叠 int&→int&、int&&→int&&、const int&→const int&）、void→void、不完整类型（Incomplete*&& / Incomplete&）、noexcept、无默认构造类型成员调用、SFINAE 探针（void_t + decltype）。
