# deque-prepend-range — 判定: 支持

**特性**：deque::prepend_range | **page**：`deque/prepend_range` | **paper**：P1206R7
**为什么引入**：为什么引入：P1206R7 给 deque 加 prepend_range（头部插入 range）。
**引用**：cppreference 本地镜像 `en/cpp/container/deque/prepend_range.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | c2a52d5c6f209c6fac85b6319caac5a6 | `'ok=1: -3 -2 -1 0 1 2 3\n567-3-2-1 sz=6\nfront=7 size=7\n'` |
| clang 23.1.7 | 0 | 0 | c2a52d5c6f209c6fac85b6319caac5a6 | `'ok=1: -3 -2 -1 0 1 2 3\n567-3-2-1 sz=6\nfront=7 size=7\n'` |
| ftlc 0.5.5 | 0 | 0 | c2a52d5c6f209c6fac85b6319caac5a6 | `'ok=1: -3 -2 -1 0 1 2 3\n567-3-2-1 sz=6\nfront=7 size=7\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（c2a52d5c6f209c6fac85b6319caac5a6）。
