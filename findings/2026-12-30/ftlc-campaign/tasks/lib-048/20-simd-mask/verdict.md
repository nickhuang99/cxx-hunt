# 20-simd-mask — simd_mask

**判定：拒绝**

- **规范**：C++14；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++14 -O0
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - ftlc err: `tasks/lib-048/20-simd-mask/case.cpp:4:13: error: use of undeclared identifier 'experimental'`
  - gcc err: `tasks/lib-048/20-simd-mask/case.cpp:4:18: error: 'std::experimental' has not been declared`
  - clang err: `tasks/lib-048/20-simd-mask/case.cpp:4:18: error: no member named 'experimental' in namespace 'std'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：std::experimental::simd_mask（TS 头 <experimental/simd>）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-cj5v5v1g
