# p2819r2-complex-tuple — Added tuple protocol to std::complex (FTM)*

**判定：DIFF**

- **规范**：P2819R2；P2819R2 给 std::complex 增加 tuple 协议（tuple_size=2、tuple_element、get<I>），使 structured binding 与 tuple 转换可用。
- **文档**：cppreference numeric/complex.html；ISO [complex.tuple]；草案 cxx-2026-12-02/complex.tuple.html
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=1 run_same=None；详见 result.txt 与 cmd.txt
- **依据/备注**：structured binding auto[r,i]=c 与 std::get<0>(c) 引用读写 ftlc 均支持（cc=0 输出 '1.5 -2.5|4.0 5.0 2'）；但 `std::tuple<double,double> t = c;` 转换 gcc/clang cc=0 run=0 '7.0 8.0'，ftlc cc=1 'cannot convert ... from std::complex<double> to std::tuple<double,double>' → DIFF，issue-draft.md

