# p2548r6-copyable-function — std::copyable_function (FTM)*

**判定：DIFF**

- **规范**：P2548R6；P2548R6 引入独立类型 std::copyable_function（可复制多态函数包装器，补充 move_only_function），要求它有自己的类型/接口，不能是 std::function 的别名。
- **文档**：cppreference utility/functional/copyable_function.html；ISO [functional.copyable_function]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=False；详见 result.txt 与 cmd.txt
- **依据/备注**：正例 case.cpp 三方 cc=0 run=0 输出一致部分 'called=10 empty=1 val=40 mc=42'；但 ftlc 上 std::copyable_function<R(Args)> 与 std::function<R(Args)> 是同一个类型（std::is_same_v == 1），gcc/clang 为 0（独立类型）。ftlc 源码 parser_impl.h:3614 / parse_decls.cpp:282 把 copyable_function 当 function 处理 → DIFF，issue-draft.md

