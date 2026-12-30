# unordered-map-insert — 判定: 支持

**特性**：unordered_map::insert | **page**：`unordered_map/insert` | **paper**：C++11 [unord.map.modifiers]
**为什么引入**：为什么引入：unordered_map 插入重载集（value/hint/range/ilist/node handle）。
**引用**：cppreference 本地镜像 `en/cpp/container/unordered_map/insert.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 73aa6b70982ac1fa326a54cd7fdd9857 | `'ok1=0 val1=11 ok2=1 val2=33\nhint1=44 hint_dup=44\nsize=7 val2=22 val6=66 val7=77\nr1_ins=1 r1_ret=1 r2_ins=1 nh2_empty=1 val50=55\n1:11 2:22 3:33 4:44 6:66 7:77 50'` |
| clang 23.1.7 | 0 | 0 | 73aa6b70982ac1fa326a54cd7fdd9857 | `'ok1=0 val1=11 ok2=1 val2=33\nhint1=44 hint_dup=44\nsize=7 val2=22 val6=66 val7=77\nr1_ins=1 r1_ret=1 r2_ins=1 nh2_empty=1 val50=55\n1:11 2:22 3:33 4:44 6:66 7:77 50'` |
| ftlc 0.5.5 | 0 | 0 | 73aa6b70982ac1fa326a54cd7fdd9857 | `'ok1=0 val1=11 ok2=1 val2=33\nhint1=44 hint_dup=44\nsize=7 val2=22 val6=66 val7=77\nr1_ins=1 r1_ret=1 r2_ins=1 nh2_empty=1 val50=55\n1:11 2:22 3:33 4:44 6:66 7:77 50'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（73aa6b70982ac1fa326a54cd7fdd9857）。
