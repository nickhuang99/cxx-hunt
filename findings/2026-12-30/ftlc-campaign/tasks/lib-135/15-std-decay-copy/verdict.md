# 15-std-decay-copy — standard library/decay-copy

**判定：拒绝**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/standard_library/decay-copy.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；P0849R8
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - ftlc err: `tasks/lib-135/15-std-decay-copy/case.cpp:8:17: error: use of undeclared identifier 'ranges'`
  - gcc err: `tasks/lib-135/15-std-decay-copy/case.cpp:8:25: error: 'decay_copy' is not a member of 'std::ranges'`
  - clang err: `tasks/lib-135/15-std-decay-copy/case.cpp:8:25: error: no member named 'decay_copy' in namespace 'std::ranges'`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：ranges::decay_copy returns decayed copy
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-lmiqhsg6
