# 10-begin-cbegin — 支持

**feature**：std::begin / std::cbegin · **std**：C++11 / cbegin C++14（[iterator.range]）· **page**：iterator/begin
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/begin.html`；begin/cbegin 让范围 for 与泛型算法统一访问 container/array/initializer_list，cbegin 返回 const_iterator（只读）。
- **用例**：`case.cpp`：vector/数组/initializer_list/const 容器的 begin 与 cbegin，const_iterator / const int* 类型断言。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `7b6ffb93dde7aab5d6ab00e1e7864f78` 三方一致 → **支持**。
- **探针**：`neg_no_begin.cpp`（无 begin 的类型）三方 cc=1；`neg_cbegin_write.cpp`（*cbegin 赋值）三方 cc=1。
- **备注**：FTM 无宏。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
