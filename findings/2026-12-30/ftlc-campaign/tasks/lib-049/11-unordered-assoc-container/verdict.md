# 11-unordered-assoc-container — UnorderedAssociativeContainer

**判定：支持**

- **规范**：C++14；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++14 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=b75cbbdbf7998c3ad56add7f3d19a0da ; clang run=0 md5=b75cbbdbf7998c3ad56add7f3d19a0da ; ftlc run=0 md5=b75cbbdbf7998c3ad56add7f3d19a0da
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：UnorderedAssociativeContainer：unordered_map 基本操作
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-c2zs7w6d
