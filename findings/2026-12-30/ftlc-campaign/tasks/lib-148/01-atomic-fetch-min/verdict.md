# 01-atomic-fetch-min — atomic/atomic fetch min

**判定：拒绝**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic_fetch_min.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++26 P0493R5
- **标准命令**：`-std=c++11 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - ftlc err: `tasks/lib-148/01-atomic-fetch-min/case.cpp:5:11: error: use of undeclared identifier 'atomic_fetch_min'`
  - gcc err: `tasks/lib-148/01-atomic-fetch-min/case.cpp:5:16: error: 'atomic_fetch_min' is not a member of 'std'; did you mean 'atomic_fetch_xor'?`
  - clang err: `tasks/lib-148/01-atomic-fetch-min/case.cpp:5:11: error: no member named 'atomic_fetch_min' in namespace 'std'; did you mean '__atomic_fetch_min'?`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：free atomic_fetch_min (C++26) probed under C++11
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-g66ye6ac
