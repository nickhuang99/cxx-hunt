# 08-memory-gc-undeclare-reachable — DIFF

- page: `memory/gc/undeclare reachable`  (local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/gc/undeclare_reachable.html`, no cppreference.org access)
- std: `-std=c++11 -O0`; ftlc 0.5.5 binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (src HEAD 04df8fc49ed8); gcc 16.2.0; clang 23.1.7 (+gcc16 headers)
- three-way compile rc (gcc/clang/ftlc): 0/0/1; run rc: 0/0/None; stdout md5: gcc=26ab0db90d72e28ad0ba1e22ee510510 clang=26ab0db90d72e28ad0ba1e22ee510510 ftlc=None

## Verdict: DIFF
gcc/clang 接受(0/0) ftlc 拒(1): /home/nick/workspace/01a2c69f-8bd5-7748-ae93-b9f15ae0e0e2/findings/2026-12-30/ftlc-campaign/tasks/lib-051/08-memory-gc-undeclare-reachable/case.cpp:5:3: error: use of undeclared id

DIFF：gcc/clang 接受(0/0) ftlc 拒(1): /home/nick/workspace/01a2c69f-8bd5-7748-ae93-b9f15ae0e0e2/findings/2026-12-30/ftlc-campaign/tasks/lib-051/08-memory-gc-undeclare-reachable/case.cpp:5:3: error: use of undeclared id

- gcc stderr: error: use of undeclared identifier 'declare_reachable'
- 详见 repro_min.cpp / dedup-search.txt / issue-draft.md

原始矩阵: result.txt；命令: cmd.txt；用例: case.cpp
