# 04-unordered-multimap — unordered_multimap::unordered_multimap

**判定：支持**

- **规范**：C++23；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++23 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=7ac413c17dc78e4bfdf5942396bb0814 ; clang run=0 md5=7ac413c17dc78e4bfdf5942396bb0814 ; ftlc run=0 md5=7ac413c17dc78e4bfdf5942396bb0814
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：unordered_multimap（头文件 <unordered_map>）重复键 equal_range 与 erase(key) 返回数
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-5878mbxh
