# 05-thread-packaged-task-uses-allocator — thread/packaged task/uses allocator

**判定：DIFF**

- **页面**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/thread/packaged_task/uses_allocator.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **标准**：-std=c++11 -O0（pages.tsv std 列 = C++11）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=false
  - gcc run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 ; clang run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 ; ftlc run_rc=0 md5=897316929176464ebc9ad085f31e7284
- **用例**：`case.cpp`（最小穿透用例）；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：uses_allocator<packaged_task<...>,Alloc> should be true_type; known #1617
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-5m44wkxw
