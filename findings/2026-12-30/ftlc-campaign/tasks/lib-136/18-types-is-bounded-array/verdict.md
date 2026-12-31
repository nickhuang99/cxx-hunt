# 18-types-is-bounded-array — types/is bounded array

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_bounded_array.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20 P1357R1
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=57b64312c71afebb9abcd14bf87e1217 ; clang run=0 md5=57b64312c71afebb9abcd14bf87e1217 ; ftlc run=0 md5=57b64312c71afebb9abcd14bf87e1217
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：is_bounded_array_v vs is_unbounded_array_v
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-ydps7iij
