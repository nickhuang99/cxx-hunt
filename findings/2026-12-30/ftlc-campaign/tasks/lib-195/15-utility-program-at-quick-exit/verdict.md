# 15-utility-program-at-quick-exit — utility/program/at quick exit

**判定：支持**

- **页面**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/utility/program/at_quick_exit.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **标准**：-std=c++11 -O0（pages.tsv std 列 = C++11）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=0 ; run_same=true
  - gcc run_rc=0 md5=33a5b622a7c30864c6d481b701ef8f49 ; clang run_rc=0 md5=33a5b622a7c30864c6d481b701ef8f49 ; ftlc run_rc=0 md5=33a5b622a7c30864c6d481b701ef8f49
- **用例**：`case.cpp`（最小穿透用例）；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：-
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-pyir277j
