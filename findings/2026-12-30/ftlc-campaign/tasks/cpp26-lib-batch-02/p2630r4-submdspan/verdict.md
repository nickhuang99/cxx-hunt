# p2630r4-submdspan — std::submdspan() (FTM)*

**判定：支持**

- **规范**：P2630R4P3355R1；P2630R4（+P3355R1）给 mdspan 增加 submdspan()，按切片取子视图（full_extent / pair / 整数固定维度）。
- **文档**：cppreference container/mdspan；ISO [mdspan.sub]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：三方 cc=0 run=0 输出一致 md5 一致 's1 4 2 8 14 20|s2 2 3 8 9 14 15|s3 6 12 17'；FTM __cpp_lib_submdspan ftlc 未定义（gcc/clang 202603L）→ known #701 类，不另报

