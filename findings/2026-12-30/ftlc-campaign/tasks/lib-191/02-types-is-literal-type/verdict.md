# 02-types-is-literal-type — types/is literal type

**判定：ftlc-unsupported**

- **页面**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/types/is_literal_type.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **标准**：-std=c++11 -O0（pages.tsv std 列 = C++11）
- **实测**：gcc cc=0 / clang cc=0 / ftlc cc=1 ; run_same=n/a
  - gcc run_rc=0 md5=166d77ac1b46a1ec38aa35ab7e628ab5 ; clang run_rc=0 md5=166d77ac1b46a1ec38aa35ab7e628ab5 ; ftlc run_rc=None md5=None
  - ftlc err: `/home/nick/workspace/01a2cb71-995f-7ecf-9ba1-57011b978015/findings/2026-12-30/ftlc-campaign/tasks/lib-191/02-types-is-literal-type/case.cpp:5:12: error: use of undeclared identifier 'is_literal_type'`
- **用例**：`case.cpp`（最小穿透用例）；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：-
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-brjbwq3m
