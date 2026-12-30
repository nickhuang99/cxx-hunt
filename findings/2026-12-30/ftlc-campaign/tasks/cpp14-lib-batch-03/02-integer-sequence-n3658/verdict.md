# 02-integer-sequence-n3658 — 支持（主用例三方一致）/ DIFF（探针 = known #1332）

**feature**：std::integer_sequence · **paper**：N3658（C++14）
- **规范/为什么引入**：/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/integer_sequence.html；N3658 引入 `std::integer_sequence<T, Ints...>` 及 `index_sequence / make_integer_sequence / make_index_sequence / index_sequence_for`，把编译期下标包生成出来（tuple 解包、参数包按位索引）。

**用例 case.cpp**：static_assert 类型恒等（`make_integer_sequence<int,3>` == `integer_sequence<int,0,1,2>`、`index_sequence<...>` 是 `integer_sequence<size_t,...>`、`index_sequence_for<int,char,double>`）、size()、N==0、constexpr 求和、运行时 pack 展开打印、value_type 检查。输出 `sum=15|seq=0,1,2,3,4|args=3|size=3`。

**三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `e7319d6c3bd230fa528ac07673c1986f` 三方一致 → 主用例 **支持**。

**探针（DIFF → known #1332，不新报）**：
- `probe_tuple_size.cpp` / `min/probe_tuple_size.cpp`：`std::tuple_size<std::make_index_sequence<3>>::value == 3` — gcc=clang cc=1（incomplete type / undefined template），ftlc cc=0。（`tuple_size<integer_sequence>` 是 C++26 [intseq.binding] P2590R2 才加的；属 std-mode leak 一类）—— 已在 cpp14-lib-batch-01 提为 **issue #1332**。
- 附带检查非 DIFF：`std::integer_sequence<double>` 三方都接受（cc=0），C++23 的禁止（#1548）在 -std=c++14 下 gcc/clang 同样不报。

**FTM**：`__cpp_lib_integer_sequence` = 201304L，三方一致。
**环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1（沙盒 /tmp/ftlc-b03-1634ge）。
