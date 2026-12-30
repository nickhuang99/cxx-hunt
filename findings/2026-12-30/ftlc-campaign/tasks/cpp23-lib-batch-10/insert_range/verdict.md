# insert_range — 判定: 支持

**特性**：basic_string::insert_range / basic_string insert_range by range (P1206R7)
**为什么引入 / 文档**：cppreference `string/basic_string/insert_range`: inserts all chars of a container-compatible-range before pos and returns iterator to first inserted char.
**引用**：cppreference en/cpp/string/basic_string/insert_range.html ; ISO 21.3.3.3 ; P1206R7.

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: -std=c++23 -O0; ftlc FTLC_NOCACHE=1; clang linked with libstdc++ 16.2.0 headers (-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ... -L/mnt/sda1/gccdev/install/lib64 -lstdc++)

**case.cpp**（源码与三方实测见下，完整矩阵在 result.txt）：

```
compile: gcc_cc=0 clang_cc=0 ftlc_cc=0
run gcc   rc=0 md5=1586d2ffc904da36e2e8e9f18e6c795e out='ab12cd|1 pqrsab12cd|p|1 pqrsab12cd|1\n'
run clang rc=0 md5=1586d2ffc904da36e2e8e9f18e6c795e out='ab12cd|1 pqrsab12cd|p|1 pqrsab12cd|1\n'
run ftlc  rc=0 md5=1586d2ffc904da36e2e8e9f18e6c795e out='ab12cd|1 pqrsab12cd|p|1 pqrsab12cd|1\n'
```

## 判定：支持

case.cpp（vector subrange-free、iota view、空范围、返回值位置）三方 cc=0 run=0 md5 一致；`__cpp_lib_containers_ranges` undefined in ftlc (known #701).

