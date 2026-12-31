# 19-types-is-virtual-base-of — types/is virtual base of

**判定：拒绝**

- **页面**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/types/is_virtual_base_of.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **标准**：-std=c++11 -O0（pages.tsv std 列 = C++11）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=1 ; run_same=n/a
  - gcc err: `/home/nick/workspace/01a2cb71-995f-7ecf-9ba1-57011b978015/findings/2026-12-30/ftlc-campaign/tasks/lib-191/19-types-is-virtual-base-of/case.cpp:7:17: error: 'is_virtual_base_of' is not a member of 'std`
  - clang err: `/home/nick/workspace/01a2cb71-995f-7ecf-9ba1-57011b978015/findings/2026-12-30/ftlc-campaign/tasks/lib-191/19-types-is-virtual-base-of/case.cpp:7:17: error: no member named 'is_virtual_base_of' in name`
  - ftlc err: `/home/nick/workspace/01a2cb71-995f-7ecf-9ba1-57011b978015/findings/2026-12-30/ftlc-campaign/tasks/lib-191/19-types-is-virtual-base-of/case.cpp:7:12: error: use of undeclared identifier 'is_virtual_bas`
- **用例**：`case.cpp`（最小穿透用例）；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：std::is_virtual_base_of is C++26 (P2985R0) under -std=c++11 -> 3-way reject expected
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-brjbwq3m
