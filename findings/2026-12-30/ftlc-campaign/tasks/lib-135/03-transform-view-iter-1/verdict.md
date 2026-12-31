# 03-transform-view-iter-1 — ranges/transform view/iterator

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/transform_view/iterator.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；P0896R4
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=9c53d1aada2496f675a4a1db87e9263c ; clang run=0 md5=9c53d1aada2496f675a4a1db87e9263c ; ftlc run=0 md5=9c53d1aada2496f675a4a1db87e9263c
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：transform_view iterator dereference and ++
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-lmiqhsg6
