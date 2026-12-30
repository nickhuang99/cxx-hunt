# move-only-function-swap — 判定: 支持

**特性**：swap(std::move_only_function) (P0288R9) | **page**：`utility/functional/move only function/swap2`
**为什么引入**：hidden-friend ADL swap for move_only_function so std::ranges::swap finds it
**引用**：cppreference 本地镜像 `en/cpp/utility/functional/move_only_function/swap2.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P0288R9)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | e4d06af1babf26c20745f4a628b468cb | `200 3 3 200 empty=0 f_empty=1~` |
| clang 23.1.7 | 0 | 0 | e4d06af1babf26c20745f4a628b468cb | `200 3 3 200 empty=0 f_empty=1~` |
| ftlc 0.5.5 | 0 | 0 | e4d06af1babf26c20745f4a628b468cb | `200 3 3 200 empty=0 f_empty=1~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 e4d06af1babf26c20745f4a628b468cb）；`static_assert(noexcept(swap(f,g)))`、`is_nothrow_swappable_v<F>`、ADL swap、`std::ranges::swap`（hidden friend 可被找到）、与空函数对象交换。
