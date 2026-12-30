# pair-common-type — 判定: 支持

**特性**：common_type<std::pair> (P2165R4) | **page**：`utility/pair/common type`
**为什么引入**：gives std::pair a common_type (pair of per-element common types) — needed for pair<A,B> vs pair<C,D> interoperating templates
**引用**：cppreference 本地镜像 `en/cpp/utility/pair/common_type.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2165R4)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 7fc46742d642452396fb286e199762a3 | `ct1=1 ct2=1 ct3=1 mixed_self=1 value=7000000000~c=1,2~` |
| clang 23.1.7 | 0 | 0 | 7fc46742d642452396fb286e199762a3 | `ct1=1 ct2=1 ct3=1 mixed_self=1 value=7000000000~c=1,2~` |
| ftlc 0.5.5 | 0 | 0 | 7fc46742d642452396fb286e199762a3 | `ct1=1 ct2=1 ct3=1 mixed_self=1 value=7000000000~c=1,2~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 7fc46742d642452396fb286e199762a3）；断言 `common_type_t<pair<int,short>,pair<long,int>> == pair<long,int>`，
  `pair<int,const char*>` 与 `pair<int,string>` 的共同类型是 `pair<int,string>`，并实参转换求值。
