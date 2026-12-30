# 12-end-cend — 支持

**feature**：std::end / std::cend · **std**：C++11 / cend C++14（[iterator.range]）· **page**：iterator/end
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator/end.html`；end/cend 返回尾后迭代器（const_iterator），与 begin/cbegin 配套用于泛型代码与范围-for。
- **用例**：`case.cpp`：vector/数组/initializer_list/const 容器的 end 与 cend，distance、类型断言。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `ae98ec106800020ee29b88a481d67d6c` 三方一致 → **支持**。
- **探针**：`neg_no_end.cpp`（无 end 的类型）三方 cc=1。
- **备注**：FTM 无宏。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
