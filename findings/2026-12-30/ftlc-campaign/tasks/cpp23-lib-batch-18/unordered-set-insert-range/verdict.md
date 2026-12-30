# unordered-set-insert-range — 判定: 支持

**特性**：unordered_set::insert_range | **page**：`unordered_set/insert_range` | **paper**：P1206R7
**为什么引入**：为什么引入：P1206R7 给无序容器加 insert_range，重复键忽略。
**引用**：cppreference 本地镜像 `en/cpp/container/unordered_set/insert_range.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 984dbfd73dfedff658b83dfc6ba2bac3 | `'size=6 has3=1 hasm2=1\nsize2=8 has10=1 has11=1 has1=1\n-2 -1 1 2 3 4 10 11 \nfresh=3\n'` |
| clang 23.1.7 | 0 | 0 | 984dbfd73dfedff658b83dfc6ba2bac3 | `'size=6 has3=1 hasm2=1\nsize2=8 has10=1 has11=1 has1=1\n-2 -1 1 2 3 4 10 11 \nfresh=3\n'` |
| ftlc 0.5.5 | 0 | 0 | 984dbfd73dfedff658b83dfc6ba2bac3 | `'size=6 has3=1 hasm2=1\nsize2=8 has10=1 has11=1 has1=1\n-2 -1 1 2 3 4 10 11 \nfresh=3\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（984dbfd73dfedff658b83dfc6ba2bac3）。
