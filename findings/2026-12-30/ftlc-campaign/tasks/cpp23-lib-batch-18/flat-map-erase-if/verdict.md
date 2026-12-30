# flat-map-erase-if — 判定: 支持

**特性**：std::erase_if(std::flat_map) | **page**：`flat_map/erase_if` | **paper**：P0429R9
**为什么引入**：为什么引入：P0429R9 统一擦除算法 erase_if，按谓词删除并返回删除个数。
**引用**：cppreference 本地镜像 `en/cpp/container/flat_map/erase_if.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang uses libstdc++ 16.2.0 headers (-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | a67cf9fad2059679b409b71569d5ee3e | `'orig sz=5: {1, a} {2, b} {3, c} {4, d} {5, e}\nodd sz=2: {2, b} {4, d}\nremoved=3\nn0=0 nall=2 left=0\n'` |
| clang 23.1.7 | 0 | 0 | a67cf9fad2059679b409b71569d5ee3e | `'orig sz=5: {1, a} {2, b} {3, c} {4, d} {5, e}\nodd sz=2: {2, b} {4, d}\nremoved=3\nn0=0 nall=2 left=0\n'` |
| ftlc 0.5.5 | 0 | 0 | a67cf9fad2059679b409b71569d5ee3e | `'orig sz=5: {1, a} {2, b} {3, c} {4, d} {5, e}\nodd sz=2: {2, b} {4, d}\nremoved=3\nn0=0 nall=2 left=0\n'` |

## 判定依据（支持）
- 三方 compile rc=0、run rc=0，stdout md5 逐字节一致（a67cf9fad2059679b409b71569d5ee3e）。
