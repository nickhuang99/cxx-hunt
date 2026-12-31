# 01-types-is-within-lifetime — types/is within lifetime

**判定：支持**

- **页面**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/types/is_within_lifetime.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **标准**：-std=c++11 -O0（pages.tsv std 列 = C++11）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 ; clang run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 ; ftlc run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1
- **用例**：`case.cpp`（最小穿透用例）；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：std::is_within_lifetime is C++26 (P2641R4) under -std=c++11 -> 3-way reject expected
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-_h7cw64u
