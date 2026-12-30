# 13-p1065r2-constexpr-invoke — constexpr std::invoke() and related utilities

**判定：支持**

- **规范**：P1065R2；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/invoke.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：std::invoke 及 is_invocable / invoke_result 可用于常量求值与未求值语境。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**static_assert constexpr invoke 成员函数指针 7 / 仿函数 10 / 成员对象指针 12；is_invocable / is_invocable_r / invoke_result / is_nothrow_invocable；运行时 printf 7 10 12 6 / 8 1 0；三方 md5 29153affa973。n13neg 三方一致。**
- **FTM**：__cpp_lib_invoke=201411L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 29153affa9730692a5ac13bac08ad398 (7 10 12 6\n8 1 0\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
