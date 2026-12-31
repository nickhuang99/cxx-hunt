# 05-thread-condition-variable-any — thread/condition variable any

**判定：DIFF**

- **页面**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/thread/condition_variable_any.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **标准**：-std=c++11 -O0（pages.tsv std 列 = C++11）
- **实测**：gcc cc=0 / clang cc=TIMEOUT / ftlc cc=0 ; run_same=n/a
  - gcc run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1 ; clang run_rc=None md5=None ; ftlc run_rc=0 md5=b026324c6904b2a9cb4b88d6d61c81d1
  - clang err: ``
- **用例**：`case.cpp`（最小穿透用例）；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：-
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-i0ykk_e4
