# bind-back — 判定: 支持

**特性**：std::bind_back (P2387R3) | **page**：`utility/functional`
**为什么引入**：partial function application binding trailing arguments, constexpr-callable; used for range adaptor closures
**引用**：cppreference 本地镜像 `en/cpp/utility/functional/bind_front.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2387R3)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | d1715aabb93aa3e6b459b189f8d04860 | `r=123 ce=123 mem=35~bf=123 bb=123~cat=za~` |
| clang 23.1.7 | 0 | 0 | d1715aabb93aa3e6b459b189f8d04860 | `r=123 ce=123 mem=35~bf=123 bb=123~cat=za~` |
| ftlc 0.5.5 | 0 | 0 | d1715aabb93aa3e6b459b189f8d04860 | `r=123 ce=123 mem=35~bf=123 bb=123~cat=za~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 d1715aabb93aa3e6b459b189f8d04860）；constexpr 求值 `constexpr int ce = bind_back(sub,2,3)(1)` 在编译期成立、绑定成员函数指针 + 对象、bind_front/bind_back 顺序对照、绑定参数按值拷贝语义。
