# forward-list-prepend-range — 判定: 支持

**特性**：forward_list::prepend_range (P1206R7) | **page**：`container/forward list/prepend range`
**为什么引入**：P1206R7 ranges support for containers: bulk prepend a range into forward_list without a loop.
**引用**：cppreference 本地镜像 `en/cpp/container/forward_list/prepend_range.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P1206R7)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 7fde9d38d1372b2482cd044187b72346 | `-1 0 1 2 3 4 \| front=-1~` |
| clang 23.1.7 | 0 | 0 | 7fde9d38d1372b2482cd044187b72346 | `-1 0 1 2 3 4 \| front=-1~` |
| ftlc 0.5.5 | 0 | 0 | 7fde9d38d1372b2482cd044187b72346 | `-1 0 1 2 3 4 \| front=-1~` |

## 判定依据（支持）
- 三方编译 rc=0、运行 rc=0、stdout md5 逐字节一致（7fde9d38d1372b2482cd044187b72346）。
- 穿透性用例覆盖典型用法 + 边界（空范围/重复键/自定义比较器/跨容器范围），详见 case.cpp。

