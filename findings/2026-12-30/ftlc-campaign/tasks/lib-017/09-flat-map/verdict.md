# 09-flat-map — flat_map::flat_map

**判定：支持**

- **规范**：C++23；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++23 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=fa63664e07bf4fe6308fb9b0a5de290b ; clang run=0 md5=fa63664e07bf4fe6308fb9b0a5de290b ; ftlc run=0 md5=fa63664e07bf4fe6308fb9b0a5de290b
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：flat_map operator[]/at/contains/erase + 有序键遍历（auto&& 取 pair<const int&,int&>）
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-5878mbxh
