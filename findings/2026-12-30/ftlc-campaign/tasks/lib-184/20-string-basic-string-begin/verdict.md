# 20-string-basic-string-begin — string/basic string/begin

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string/begin.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++11
- **标准命令**：`-std=c++11 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=50f98101cb1f572db69421ee6521cf5b ; clang run=0 md5=50f98101cb1f572db69421ee6521cf5b ; ftlc run=0 md5=50f98101cb1f572db69421ee6521cf5b
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：basic_string::begin / end iteration
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-8wmj147w
