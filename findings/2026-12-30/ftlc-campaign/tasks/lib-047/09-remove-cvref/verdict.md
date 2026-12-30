# 09-remove-cvref — remove_cvref

**判定：DIFF**

- **规范**：C++17；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++17 -O0
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `tasks/lib-047/09-remove-cvref/case.cpp:4:51: error: 'remove_cvref_t' is not a member of 'std'`
  - clang err: `tasks/lib-047/09-remove-cvref/case.cpp:4:51: error: no template named 'remove_cvref_t' in namespace 'std'; did you mean '__remove_cvref_t'?`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：remove_cvref_t（C++20 特性）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-3iz_6xd9
