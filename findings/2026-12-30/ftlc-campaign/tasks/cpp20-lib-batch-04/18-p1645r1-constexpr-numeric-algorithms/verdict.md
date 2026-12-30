# 18-p1645r1-constexpr-numeric-algorithms — constexpr for numeric algorithms (FTM)*

**判定：支持**

- **规范**：P1645R1；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/accumulate.html ; numeric/iota.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：numeric 算法（iota/accumulate/inner_product/partial_sum/adjacent_difference）支持 constexpr。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**static_assert 五个 numeric 算法（iota 10..14→24、accumulate=10、inner_product=32、partial_sum=20、adjacent_difference=16）；三方 md5 34cabfb13431。n18neg 三方一致。**
- **FTM**：__cpp_lib_constexpr_numeric=201911L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 34cabfb1343102aeb9721f08f3c2004f (24 10 32 20 16\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
