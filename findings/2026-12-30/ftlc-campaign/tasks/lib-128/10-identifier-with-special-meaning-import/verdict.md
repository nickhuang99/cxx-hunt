# 10-10-identifier-with-special-meaning-import — identifier with special meaning/import

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/identifier with special meaning/import.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=6d7fce9fee471194aa8b5b6e47267f03 ; clang run=0 md5=6d7fce9fee471194aa8b5b6e47267f03 ; ftlc run=0 md5=6d7fce9fee471194aa8b5b6e47267f03
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-bOnXil
