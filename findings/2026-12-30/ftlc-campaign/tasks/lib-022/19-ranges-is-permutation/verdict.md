# 19-ranges-is-permutation — algorithm/ranges/is_permutation

**判定：支持**

- **规范**：P0896R4；cppreference 本地镜像：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（页面由 feature 名对应当前 batch 页表）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`
- **标准**：-std=c++20 -O0
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=cf18b4c34de244b4ef5db80b5e81b974 ; clang run=0 md5=cf18b4c34de244b4ef5db80b5e81b974 ; ftlc run=0 md5=cf18b4c34de244b4ef5db80b5e81b974
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：ranges::is_permutation：range-range 与 range-iterator 两重载；ranges::is_permutation 两形式
- **环境**：ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang version 23.1.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-4lnegshs
