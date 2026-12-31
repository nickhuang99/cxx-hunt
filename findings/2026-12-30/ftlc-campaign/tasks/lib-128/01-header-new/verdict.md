# 01-01-header-new — header/new

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/new.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=03c0cdc850e4e7152c44d0defab867ce ; clang run=0 md5=03c0cdc850e4e7152c44d0defab867ce ; ftlc run=0 md5=03c0cdc850e4e7152c44d0defab867ce
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-bOnXil
