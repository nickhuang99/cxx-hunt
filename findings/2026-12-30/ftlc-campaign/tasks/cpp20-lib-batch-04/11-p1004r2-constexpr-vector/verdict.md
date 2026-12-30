# 11-p1004r2-constexpr-vector — constexpr std::vector (FTM)*

**判定：支持**

- **规范**：P1004R2；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/vector.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：std::vector 可在常量求值中使用（配合 P0784R7 constexpr new/delete）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**constexpr 下 push_back 循环 / pop_back / erase / insert / resize / 范围构造 / 容量 ≥ 12 / 拷贝修改后 != / emplace_back / clear / 填充构造；三方 md5 078fb1af395d。n11neg（constexpr 下 v[3] 越界）：三方同拒 cc=1（vector 侧越界三方一致，区别于 10 的 string 侧）。**
- **FTM**：__cpp_lib_constexpr_vector=201907L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 078fb1af395d980e334162fd06291d4d (24331 1\n1 2 3\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
