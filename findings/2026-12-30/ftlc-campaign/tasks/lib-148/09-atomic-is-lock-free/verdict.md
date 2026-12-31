# 09-atomic-is-lock-free — atomic/atomic is lock free

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic_is_lock_free.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++11
- **标准命令**：`-std=c++11 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; clang run=0 md5=4439a7a296ee24e78e402d0cd534fa27 ; ftlc run=0 md5=4439a7a296ee24e78e402d0cd534fa27
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：atomic<int>::is_always_lock_free / atomic_is_lock_free
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-g66ye6ac
