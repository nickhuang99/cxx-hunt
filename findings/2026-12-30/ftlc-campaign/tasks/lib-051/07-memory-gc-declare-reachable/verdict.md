# 07-memory-gc-declare-reachable — DIFF

- page: `memory/gc/declare reachable`  (local mirror `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/gc/declare_reachable.html`, no cppreference.org access)
- std: `-std=c++11 -O0`; ftlc 0.5.5 binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7 (src HEAD 04df8fc49ed8); gcc 16.2.0; clang 23.1.7 (+gcc16 headers)
- three-way compile rc (gcc/clang/ftlc): 0/0/1; run rc: 0/0/None; stdout md5: gcc=80998367da6779fbf05ce22f03166fbe clang=80998367da6779fbf05ce22f03166fbe ftlc=None

## Verdict: DIFF
gcc=0 clang=0 ftlc=1 error: use of undeclared identifier 'declare_reachable'

DIFF：gcc=0 clang=0 ftlc=1 error: use of undeclared identifier 'declare_reachable'

- gcc stderr: error: use of undeclared identifier 'declare_reachable'
- 详见 repro_min.cpp / dedup-search.txt / issue-draft.md

原始矩阵: result.txt；命令: cmd.txt；用例: case.cpp
