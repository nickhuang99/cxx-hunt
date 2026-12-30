# stack-push-range — 判定: 支持

**特性**：stack::push_range | **page**：`stack/push_range` | **paper**：P1206R7
**为什么引入**：为什么引入：P1206R7 给 stack 适配器加 push_range，转发到容器 append_range 或 ranges::copy。
**引用**：cppreference 本地镜像 `en/cpp/container/stack/push_range.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 5044a4f2bbbc79cd8f7c9d49837ed8a4 | `'ilist: 1 3 2 4\ntop=4 size=4\nvec: 1 3 2 4 9 8\nvecstack: 5 6 10 20 30\nsvtop=30 svsize=5\n'` |
| clang 23.1.7 | 0 | 0 | 5044a4f2bbbc79cd8f7c9d49837ed8a4 | `'ilist: 1 3 2 4\ntop=4 size=4\nvec: 1 3 2 4 9 8\nvecstack: 5 6 10 20 30\nsvtop=30 svsize=5\n'` |
| ftlc 0.5.5 | 0 | 0 | 5044a4f2bbbc79cd8f7c9d49837ed8a4 | `'ilist: 1 3 2 4\ntop=4 size=4\nvec: 1 3 2 4 9 8\nvecstack: 5 6 10 20 30\nsvtop=30 svsize=5\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（5044a4f2bbbc79cd8f7c9d49837ed8a4）。
