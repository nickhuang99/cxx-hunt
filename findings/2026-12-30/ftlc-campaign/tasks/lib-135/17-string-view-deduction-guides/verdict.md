# 17-string-view-deduction-guides — string/basic string view/deduction guides

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/string/basic_string_view/deduction_guides.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++17
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=8c48c7b4e3c5bb5b43bffe5fc5f04221 ; clang run=0 md5=8c48c7b4e3c5bb5b43bffe5fc5f04221 ; ftlc run=0 md5=8c48c7b4e3c5bb5b43bffe5fc5f04221
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：string_view CTAD from char array and string
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-lmiqhsg6
