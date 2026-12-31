# 06-06-numeric-ratio-compile-time-rational-arithmetic — numeric/ratio / Compile time rational arithmetic

**判定：支持**

- **规范**：N3337；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++11 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=09ae5db0dd0e77c71eaccd79ef5781e4 ; clang run=0 md5=09ae5db0dd0e77c71eaccd79ef5781e4 ; ftlc run=0 md5=09ae5db0dd0e77c71eaccd79ef5781e4
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：lib-173..184 wave-2 seg7/8; page=numeric/ratio title=Compile time rational arithmetic
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-pr3561n4
