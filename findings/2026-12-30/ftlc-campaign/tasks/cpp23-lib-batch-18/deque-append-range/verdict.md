# deque-append-range — 判定: 支持

**特性**：deque::append_range | **page**：`deque/append_range` | **paper**：P1206R7
**为什么引入**：为什么引入：P1206R7 给 deque 加 append_range（尾部插入 range）。
**引用**：cppreference 本地镜像 `en/cpp/container/deque/append_range.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 86c202e2a9951f37630927094cc721f6 | `'eq=1: 1 2 3 4 -5 -6 -7\nback=12 size=10\nonlyfront=42 onlyback=42\n'` |
| clang 23.1.7 | 0 | 0 | 86c202e2a9951f37630927094cc721f6 | `'eq=1: 1 2 3 4 -5 -6 -7\nback=12 size=10\nonlyfront=42 onlyback=42\n'` |
| ftlc 0.5.5 | 0 | 0 | 86c202e2a9951f37630927094cc721f6 | `'eq=1: 1 2 3 4 -5 -6 -7\nback=12 size=10\nonlyfront=42 onlyback=42\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（86c202e2a9951f37630927094cc721f6）。
