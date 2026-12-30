# pq-push-range — 判定: 支持

**特性**：priority_queue::push_range (P1206R7) | **page**：`container/priority queue/push range`
**为什么引入**：append a range into the heap and restore heap order (push_range = append + make_heap).
**引用**：cppreference 本地镜像 `en/cpp/container/priority_queue/push_range.html` ; ISO 草案 /tmp 本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P1206R7)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++ -lm`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 9a0c78291192e34b966c3c750e6fc32f | `sz=5 top=9: 9 4 2 1 0~g_top=1 g_sz=3~` |
| clang 23.1.7 | 0 | 0 | 9a0c78291192e34b966c3c750e6fc32f | `sz=5 top=9: 9 4 2 1 0~g_top=1 g_sz=3~` |
| ftlc 0.5.5 | 0 | 0 | 9a0c78291192e34b966c3c750e6fc32f | `sz=5 top=9: 9 4 2 1 0~g_top=1 g_sz=3~` |

## 判定依据（支持）
- 三方编译 rc=0、运行 rc=0、stdout md5 逐字节一致（9a0c78291192e34b966c3c750e6fc32f）。
- 穿透性用例覆盖典型用法 + 边界（空范围/重复键/自定义比较器/跨容器范围），详见 case.cpp。

