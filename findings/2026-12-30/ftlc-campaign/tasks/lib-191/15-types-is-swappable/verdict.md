# 15-types-is-swappable — types/is swappable

**判定：DIFF**

- **页面**：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/cpp/types/is_swappable.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）
- **标准**：-std=c++11 -O0（pages.tsv std 列 = C++11）
- **实测**：gcc cc=1 / clang cc=1 / ftlc cc=0 ; run_same=n/a
  - gcc err: `/home/nick/workspace/01a2cb71-995f-7ecf-9ba1-57011b978015/findings/2026-12-30/ftlc-campaign/tasks/lib-191/15-types-is-swappable/case.cpp:4:17: error: 'is_swappable' is not a member of 'std'`
  - clang err: `/home/nick/workspace/01a2cb71-995f-7ecf-9ba1-57011b978015/findings/2026-12-30/ftlc-campaign/tasks/lib-191/15-types-is-swappable/case.cpp:4:17: error: no template named 'is_swappable' in namespace 'std`
- **用例**：`case.cpp`（最小穿透用例）；复现命令 `cmd.txt`；完整输出 `result.txt`
- **备注**：std::is_swappable is C++17 (P0185R1) under -std=c++11 -> version-gate family; known #1610 (remove_cvref family)
- **环境**：ftlc 0.5.9 (x64-linux) / g++ (GCC) 16.2.0 / clang version 22.1.8 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-brjbwq3m
