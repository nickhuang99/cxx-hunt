# flat-map-swap2 — 判定: 支持

**特性**：std::swap(std::flat_map) | **page**：`flat_map/swap2` | **paper**：P0429R9
**为什么引入**：为什么引入：为 flat_map 特化 std::swap，转发到成员 swap（交换下层容器）。
**引用**：cppreference 本地镜像 `en/cpp/container/flat_map/swap2.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | e62c9447ffd031f2e606efe234d18b71 | `'A0: 1:a 2:b 3:c\nB0: 7:Z 8:Y 9:X 10:W\nA1: 7:Z 8:Y 9:X 10:W\nB1: 1:a 2:b 3:c\nA2: 1:a 2:b 3:c\nB2: 7:Z 8:Y 9:X 10:W\nA3:\nE3=0 A3sz=0\n'` |
| clang 23.1.7 | 0 | 0 | e62c9447ffd031f2e606efe234d18b71 | `'A0: 1:a 2:b 3:c\nB0: 7:Z 8:Y 9:X 10:W\nA1: 7:Z 8:Y 9:X 10:W\nB1: 1:a 2:b 3:c\nA2: 1:a 2:b 3:c\nB2: 7:Z 8:Y 9:X 10:W\nA3:\nE3=0 A3sz=0\n'` |
| ftlc 0.5.5 | 0 | 0 | e62c9447ffd031f2e606efe234d18b71 | `'A0: 1:a 2:b 3:c\nB0: 7:Z 8:Y 9:X 10:W\nA1: 7:Z 8:Y 9:X 10:W\nB1: 1:a 2:b 3:c\nA2: 1:a 2:b 3:c\nB2: 7:Z 8:Y 9:X 10:W\nA3:\nE3=0 A3sz=0\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（e62c9447ffd031f2e606efe234d18b71）。
