# p2918r2-runtime-format — Runtime format strings (FTM)*

**判定：拒绝**

- **规范**：P2918R2；P2918R2 引入 std::runtime_format()（返回对象绕过 format_string 编译期检查，允许运行时格式串）。
- **文档**：cppreference utility/format/runtime_format.html；ISO [format.functions]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=1 clang_cc=1 ftlc_cc=1 run_same=None；详见 result.txt 与 cmd.txt
- **依据/备注**：三方均无 std::runtime_format：gcc "'runtime_format' is not a member of 'std'"；clang 同（建议 range_format）；ftlc 'use of undeclared identifier runtime_format'，cc=1 → 三方一致拒（三边都未实现该特性，非用例非法）；ftlc 无 __cpp_lib_runtime_format

