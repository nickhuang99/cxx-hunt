# 15-atomic-kill-dependency — atomic/kill dependency

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/kill_dependency.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++26 P0690R1
- **标准命令**：`-std=c++11 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=1dcca23355272056f04fe8bf20edfce0 ; clang run=0 md5=1dcca23355272056f04fe8bf20edfce0 ; ftlc run=0 md5=1dcca23355272056f04fe8bf20edfce0
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：std::kill_dependency (C++26 deprecated/removed) probed
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-g66ye6ac
