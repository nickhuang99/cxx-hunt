# deque-insert-range — 判定: 支持

**特性**：deque::insert_range | **page**：`deque/insert_range` | **paper**：P1206R7
**为什么引入**：为什么引入：P1206R7 给 deque 加 insert_range，返回指向首个插入元素的迭代器。
**引用**：cppreference 本地镜像 `en/cpp/container/deque/insert_range.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | b58d5ddbefb6b91459da47a869910dbe | `'ret_is_first=1 sz=7: 1 2 -1 -2 -3 3 4\nempty_ret_pos=1 sz=7\nat_end=1 last=8 sz=9\nfront=100 sz=12\n'` |
| clang 23.1.7 | 0 | 0 | b58d5ddbefb6b91459da47a869910dbe | `'ret_is_first=1 sz=7: 1 2 -1 -2 -3 3 4\nempty_ret_pos=1 sz=7\nat_end=1 last=8 sz=9\nfront=100 sz=12\n'` |
| ftlc 0.5.5 | 0 | 0 | b58d5ddbefb6b91459da47a869910dbe | `'ret_is_first=1 sz=7: 1 2 -1 -2 -3 3 4\nempty_ret_pos=1 sz=7\nat_end=1 last=8 sz=9\nfront=100 sz=12\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（b58d5ddbefb6b91459da47a869910dbe）。
