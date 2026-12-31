# 03-string-erase2 — string/basic string/erase2

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/erase2.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20 P1208R6
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=6530074a2d9fa3e02fc1bc3a4ffc89c4 ; clang run=0 md5=6530074a2d9fa3e02fc1bc3a4ffc89c4 ; ftlc run=0 md5=6530074a2d9fa3e02fc1bc3a4ffc89c4
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：std::erase / std::erase_if on basic_string
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-ydps7iij
