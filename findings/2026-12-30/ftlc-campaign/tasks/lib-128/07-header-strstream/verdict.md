# 07-07-header-strstream — header/strstream

**判定：DIFF**

- **cppreference 页**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/strstream.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **规范**：cppref；C++20
- **标准命令**：`-std=c++20 -O0`（三方一律）
- **实测**：gcc cc=0 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - gcc run=0 md5=50a2fabfdd276f573ff97ace8b11c5f4 ; clang run=None md5=None ; ftlc run=None md5=None
  - ftlc err: `/home/nick/workspace/01a2cb71-9183-7dae-b442-cca9fc1b5c2d/findings/2026-12-30/ftlc-campaign/tasks/lib-128/07-header-strstream/case.cpp:5:3: error: use of undeclared identifier 'ostrstream'`
  - clang err: `/home/nick/workspace/01a2cb71-9183-7dae-b442-cca9fc1b5c2d/findings/2026-12-30/ftlc-campaign/tasks/lib-128/07-header-strstream/case.cpp:1:10: fatal error: 'strstream' file not found`
- **用例**：`case.cpp`；复现命令 `cmd.txt`；完整输出 `result.txt`
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; 沙盒 /tmp/ftlc-worker-bOnXil
