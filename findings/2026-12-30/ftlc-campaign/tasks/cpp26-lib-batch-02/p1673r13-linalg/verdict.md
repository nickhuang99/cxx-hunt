# p1673r13-linalg — <linalg>: A free function linear algebra interface based on the BLAS (FTM)*

**判定：拒绝**

- **规范**：P1673R13P3050R2P3222R0；P1673R13（+P3050R2、P3222R0）引入 <linalg> BLAS 风格线性代数接口（dot、matrix_vector_product 等）。
- **文档**：cppreference numeric/linalg.html；ISO [linalg]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=1 clang_cc=1 ftlc_cc=1 run_same=None；详见 result.txt 与 cmd.txt
- **依据/备注**：三方均无 <linalg> 头：gcc 'linalg: No such file or directory'、clang "'linalg' file not found"、ftlc "'linalg' file not found" cc=1 → 三方一致拒（三边都未实现该特性，非用例非法；非 ftlc 独有差异）；ftlc 亦无 __cpp_lib_linalg

