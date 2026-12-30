# p2447r6-span-initializer-list — std::span over an initializer list (FTM)*

**判定：支持**

- **规范**：P2447R6；P2447R6 给 std::span 增加从 std::initializer_list 构造（explicit(extent != dynamic_extent)），让 span({1,2,3}) 合法。
- **文档**：cppreference container/span.html；ISO [span.cons]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：正例 case.cpp 三方 cc=0 run=0 输出一致 '3 1 2 3|2 4 5'（注：paren 形式 span<const int>({1,2,3}) 在 gcc/clang 走数组/range 构造，不等价于 initializer_list 构造）；区分性探针：`std::span<const int> s = {1,2,3}` ftlc cc=0 run 输出 3，gcc/clang cc=1（libstdc++16 span 无 initializer_list 构造，只有 range 构造且 copy-list-init 无法推导）→ ftlc 已实现 P2447R6，gcc16.2/clang23.1.7 未实现（不是 ftlc bug）；ftlc __cpp_lib_span=202002L 且无 __cpp_lib_span_initializer_list（known #701 类）

