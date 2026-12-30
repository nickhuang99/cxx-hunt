# 06-p0631r8-mathematical-constants — Mathematical constants (FTM)*

**判定：支持**

- **规范**：P0631R8；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/constants.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：std::numbers 变量模板（pi/e/sqrt2/phi/ln2/...）按 float/double/long double 特化。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**static_assert 类型（decltype(pi)==const double、pi_v<float> sizeof）、值区间、phi 与 ln10 关系；运行时打印 10 个常量 pi/e/sqrt2/sqrt3/phi/ln2/ln10/log2e/log10e/inv_pi；三方 md5 52088a66c673。负向探针 n06neg `pi_v<int>` 实例化主模板：gcc/clang 实际接受（无法诊断），ftlc 拒 cc=1 —— ftlc 更严，判 supported 无 DIFF。**
- **FTM**：__cpp_lib_math_constants=201907L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 52088a66c6734b77c2fd97b37a9dce4d (pi=3.14159265358979 e=2.71828182845905 sqrt2=1.4142135623731 sqrt3=1.73205080756888 phi=1.61803398874989\nln2=0.69314718)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
