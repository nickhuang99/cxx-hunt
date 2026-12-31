# 13-numeric-popcount — numeric/popcount

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/popcount.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；cppref C++20
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=48a24b70a0b376535542b996af517398 ; clang run=0 md5=48a24b70a0b376535542b996af517398 ; ftlc run=0 md5=48a24b70a0b376535542b996af517398
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：from existing case
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-emwmvdx9
