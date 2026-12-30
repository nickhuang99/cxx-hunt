# map-insert-range — 判定: 支持

**特性**：map::insert_range | **page**：`map/insert_range` | **paper**：P1206R7
**为什么引入**：为什么引入：P1206R7 给关联容器加 insert_range，已存在键保留旧值。
**引用**：cppreference 本地镜像 `en/cpp/container/map/insert_range.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 1ea6f7d12a23b62b7aedf6fdf1fd117e | `'after sz=6: {-2,-22} {-1,-11} {1,11} {2,22} {3,33} {4,44}\nall sz=9: {-2,-22} {-1,-11} {0,0} {1,11} {2,22} {3,33} {4,44} {7,7} {8,8}\nat3=33 at1=11\n'` |
| clang 23.1.7 | 0 | 0 | 1ea6f7d12a23b62b7aedf6fdf1fd117e | `'after sz=6: {-2,-22} {-1,-11} {1,11} {2,22} {3,33} {4,44}\nall sz=9: {-2,-22} {-1,-11} {0,0} {1,11} {2,22} {3,33} {4,44} {7,7} {8,8}\nat3=33 at1=11\n'` |
| ftlc 0.5.5 | 0 | 0 | 1ea6f7d12a23b62b7aedf6fdf1fd117e | `'after sz=6: {-2,-22} {-1,-11} {1,11} {2,22} {3,33} {4,44}\nall sz=9: {-2,-22} {-1,-11} {0,0} {1,11} {2,22} {3,33} {4,44} {7,7} {8,8}\nat3=33 at1=11\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（1ea6f7d12a23b62b7aedf6fdf1fd117e）。
