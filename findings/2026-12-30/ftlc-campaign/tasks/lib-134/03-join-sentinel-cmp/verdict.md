# 03-join-sentinel-cmp — ranges/join view/sentinel/operator cmp

**判定：支持**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/ranges/join_view/sentinel/operator_cmp.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；P0896R4
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run=0 md5=1b36b27b6fab2644d5d9cf9f6a2e8670 ; clang run=0 md5=1b36b27b6fab2644d5d9cf9f6a2e8670 ; ftlc run=0 md5=1b36b27b6fab2644d5d9cf9f6a2e8670
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：join_view sentinel == iterator at end
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /home/nick/.gopi/sessions/01a2cbce-b043-7b79-89ee-2cd60401a3e4/sb-hnvenzeb
