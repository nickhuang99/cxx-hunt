# priority-queue — 判定: 支持

**特性**：priority_queue (N4950 [priority.queue]) | **page**：`container/priority queue`
**为什么引入**：C++23 container adaptor: destructor destroys elements, from_range ctor, swap, uses_allocator.
**引用**：cppreference 本地镜像 `en/cpp/container/priority_queue.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (N4950 [priority.queue])

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 3245b63769cb42d79b13cff13eca9daf | `top=3 sz=3 live=3~c_top=5 c_sz=2~swapped top=5 sz=2~after_scope_live=0~p_top=3 p_sz=3~ua=1~` |
| clang 23.1.7 | 0 | 0 | 3245b63769cb42d79b13cff13eca9daf | `top=3 sz=3 live=3~c_top=5 c_sz=2~swapped top=5 sz=2~after_scope_live=0~p_top=3 p_sz=3~ua=1~` |
| ftlc 0.5.5 | 0 | 0 | 3245b63769cb42d79b13cff13eca9daf | `top=3 sz=3 live=3~c_top=5 c_sz=2~swapped top=5 sz=2~after_scope_live=0~p_top=3 p_sz=3~ua=1~` |

## 判定依据（支持）
- 三方编译 rc=0、运行 rc=0、stdout md5 逐字节一致（3245b63769cb42d79b13cff13eca9daf）。
- 穿透性用例覆盖典型用法 + 边界（空范围/重复键/自定义比较器/跨容器范围），详见 case.cpp。

