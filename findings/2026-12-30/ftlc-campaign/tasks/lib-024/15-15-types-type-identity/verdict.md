# 15-15-types-type-identity — std::type_identity

**判定：支持**

- **规范**：P0887R1；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; clang run=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; ftlc run=0 md5=4439a7a296ee24e78e402d0cd534fa27
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：[page types/type_identity] type trait type_identity / type_identity_t：透传类型
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-dy4p_cxl
