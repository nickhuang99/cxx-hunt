# 14-assoc-hetero-overloads — DIFF

**Feature**: Extending associative containers with the remaining heterogeneous overloads (FTM)* — P2363R5
**Why introduced**: P2363R5 adds the remaining heterogeneous (transparent) overloads to associative containers: try_emplace, insert_or_assign, insert, insert_or_assign(hint), operator[] for unique keys, plus insert/insert_range.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map • container/unordered_map (Member functions: try_emplace (C++26 hetero), insert_or_assign)

## 穿透性用例
- `case.cpp` (positive/penetrating) + `min_hetero_try_emplace.cpp` (minimal repro / negative probe).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 1/None | false |
| min_hetero_try_emplace.cpp | 0/0 | 1/None | 1/None | false |

**FTM**: __cpp_lib_associative_heterogeneous_insertion: ftlc=(undefined) gcc=202306L clang=(undefined)

**Verdict: DIFF** — case.cpp + min_hetero_try_emplace.cpp: gcc cc=0 run=0 "m=9 2 3 sz=4 found=1 m2=5" (std::map<std::string,int,std::less<>> try_emplace/insert_or_assign with string_view). ftlc cc=1 "no matching member function for call to try_emplace(std::string_view, int)". clang 23.1.7 cc=1 (libstdc++11 lacks the hetero overloads); control clang+gcc16 headers cc=0 same as gcc -> gcc==clang(control)!=ftlc.

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
