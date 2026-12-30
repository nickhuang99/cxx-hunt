# p2714r1-bind-nttp — std::bind_front, std::bind_back, and std::not_fn to NTTP callables (FTM)*

**判定：DIFF**

- **规范**：P2714R1；P2714R1 允许把可调用对象作为非类型模板参数传给 std::bind_front/bind_back/not_fn（零开销，无函数指针间接调用）。
- **文档**：cppreference utility/functional/bind_front.html；ISO [func.bind_front]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=1 run_same=None；详见 result.txt 与 cmd.txt
- **依据/备注**：gcc=clang cc=0 run=0 输出 '15 15 1 0'；ftlc cc=1 'expected a type'（bind_front<&add> 模板参数解析不接受非类型指针模板实参）→ DIFF，issue-draft.md

