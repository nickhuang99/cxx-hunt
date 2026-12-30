# unordered-set-insert — 判定: 支持

**特性**：unordered_set::insert | **page**：`unordered_set/insert` | **paper**：C++11 [unord.set.modifiers]
**为什么引入**：为什么引入：unordered_set 插入重载集（value/hint/range/ilist/node handle）。
**引用**：cppreference 本地镜像 `en/cpp/container/unordered_set/insert.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 9eb455daac843e7be9c81e86284fe661 | `'ok1=0 v1=1 ok2=1 v2=3\nhint=4,4\nsize=8 has5=1 has6=1 has7=1 has8=1\nr1_ins=1 nh1_empty=1 r2_ins=0 other_size=1 r2_has5=5\n1 2 3 4 6 7 8 \n'` |
| clang 23.1.7 | 0 | 0 | 9eb455daac843e7be9c81e86284fe661 | `'ok1=0 v1=1 ok2=1 v2=3\nhint=4,4\nsize=8 has5=1 has6=1 has7=1 has8=1\nr1_ins=1 nh1_empty=1 r2_ins=0 other_size=1 r2_has5=5\n1 2 3 4 6 7 8 \n'` |
| ftlc 0.5.5 | 0 | 0 | 9eb455daac843e7be9c81e86284fe661 | `'ok1=0 v1=1 ok2=1 v2=3\nhint=4,4\nsize=8 has5=1 has6=1 has7=1 has8=1\nr1_ins=1 nh1_empty=1 r2_ins=0 other_size=1 r2_has5=5\n1 2 3 4 6 7 8 \n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（9eb455daac843e7be9c81e86284fe661）。
