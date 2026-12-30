# deque-assign-range — 判定: 支持

**特性**：deque::assign_range | **page**：`deque/assign_range` | **paper**：P1206R7
**为什么引入**：为什么引入：P1206R7 给序列容器加 assign_range，整体替换内容。
**引用**：cppreference 本地镜像 `en/cpp/container/deque/assign_range.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 4efc555a0c7fbe6b03875239f8747f36 | `'eq=1 sz=3: 2 7 1\nafter_empty=0\n1234 sz=4\n'` |
| clang 23.1.7 | 0 | 0 | 4efc555a0c7fbe6b03875239f8747f36 | `'eq=1 sz=3: 2 7 1\nafter_empty=0\n1234 sz=4\n'` |
| ftlc 0.5.5 | 0 | 0 | 4efc555a0c7fbe6b03875239f8747f36 | `'eq=1 sz=3: 2 7 1\nafter_empty=0\n1234 sz=4\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（4efc555a0c7fbe6b03875239f8747f36）。
