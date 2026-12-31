# 06-lazy-split-inner-iterator — ranges/lazy split view/inner iterator

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/lazy_split_view/inner_iterator.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；P2210R2
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=eee9f509dce85883c34be71481fc48fe ; clang run=0 md5=eee9f509dce85883c34be71481fc48fe ; ftlc run=0 md5=eee9f509dce85883c34be71481fc48fe
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：inner iterator dereference and ++
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-hnvenzeb
