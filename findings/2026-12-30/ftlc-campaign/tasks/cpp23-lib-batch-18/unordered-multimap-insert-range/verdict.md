# unordered-multimap-insert-range — 判定: 支持

**特性**：unordered_multimap::insert_range | **page**：`unordered_multimap/insert_range` | **paper**：P1206R7
**为什么引入**：为什么引入：P1206R7 让容器直接接受 range 插入，免 begin/end 对。
**引用**：cppreference 本地镜像 `en/cpp/container/unordered_multimap/insert_range.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 05ae48be787a21e8d10204a04af0dd27 | `'size=7 count3=2 count1=1\nsize2=9 count5=1 count1_2=2\n-2 -1 1 1 2 3 3 4 5 \n-33 -22 -11 11 12 22 33 44 55 \n'` |
| clang 23.1.7 | 0 | 0 | 05ae48be787a21e8d10204a04af0dd27 | `'size=7 count3=2 count1=1\nsize2=9 count5=1 count1_2=2\n-2 -1 1 1 2 3 3 4 5 \n-33 -22 -11 11 12 22 33 44 55 \n'` |
| ftlc 0.5.5 | 0 | 0 | 05ae48be787a21e8d10204a04af0dd27 | `'size=7 count3=2 count1=1\nsize2=9 count5=1 count1_2=2\n-2 -1 1 1 2 3 3 4 5 \n-33 -22 -11 11 12 22 33 44 55 \n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（05ae48be787a21e8d10204a04af0dd27）。
