# move-only-function-operator-eq — 判定: 支持

**特性**：operator==(std::move_only_function, nullptr_t) (P0288R9) | **page**：`utility/functional/move only function/operator==`
**为什么引入**：hidden-friend comparison of move_only_function with nullptr to test emptiness
**引用**：cppreference 本地镜像 `en/cpp/utility/functional/move_only_function/operator==.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0288R9)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 6feff6e6572a32e9717f510f508ac073 | `empty_eq=1 full_eq=0 null_eq=1 ne=1 bool=1~after_null=1~` |
| clang 23.1.7 | 0 | 0 | 6feff6e6572a32e9717f510f508ac073 | `empty_eq=1 full_eq=0 null_eq=1 ne=1 bool=1~after_null=1~` |
| ftlc 0.5.5 | 0 | 0 | 6feff6e6572a32e9717f510f508ac073 | `empty_eq=1 full_eq=0 null_eq=1 ne=1 bool=1~after_null=1~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 6feff6e6572a32e9717f510f508ac073）；empty==nullptr 1、full==nullptr 0、nullptr==empty 1（对称）、!= 合成、bool 一致、`f = nullptr` 后为 empty。
