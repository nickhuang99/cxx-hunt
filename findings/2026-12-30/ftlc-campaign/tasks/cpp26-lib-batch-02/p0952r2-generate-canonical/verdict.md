# p0952r2-generate-canonical — A new specification for std::generate_canonical

**判定：支持**

- **规范**：P0952R2；P0952R2 重写 std::generate_canonical 规范（实现更均匀的 [0,1) 映射，减少偏差）。
- **文档**：cppreference numeric/random/generate_canonical.html；ISO [rand.util.canonical]
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）
- **实测**（-std=c++26 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=True；详见 result.txt 与 cmd.txt
- **依据/备注**：mt19937(42) 1000 次 generate_canonical<double,53> 均值 0.505739 inrange=1，mt19937(7) generate_canonical<long double,64> 0.227339075 —— 三方 md5/输出逐字节一致

