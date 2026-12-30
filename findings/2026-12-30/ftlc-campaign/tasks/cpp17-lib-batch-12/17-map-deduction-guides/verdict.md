# 17-map-deduction-guides — DIFF

**Feature**: Deduction guides (container/map/deduction guides)
**Paper**: P0433R2

## 为什么引入（why）
P0433R2：map 的 (1)-(4) C++17 推导指南（guide (1) 的 Comp/Alloc 有默认值，故 4 参调用合法）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/deduction_guides.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：guides (1)-(4) + cppreference 示例 std::map m1 = {std::pair{"foo",2},{"bar",3}} + static_assert
边界/反例：neg1.cpp 三方全拒（见 result.txt）；probe_four_arg.cpp = map(It,It,Comp,Alloc) 4 参指南（guide (1) 默认参数全填）

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 f0360ef1ffb1 |
| neg1.cpp | 1 | 1 | 1 | same md5 - |
| probe_four_arg.cpp | 0 | 0 | 1 | DIFF |
| probe_from_range.cpp | 1 | 1 | 0 | same md5 - |
| repro_min.cpp | 0 | 0 | 1 | same md5 - |

**Verdict: DIFF** — case 三种 C++17 指南一致；repro_min（map(It,It,Comp,Alloc) 4 参形态，guide (1) 的 Comp/Alloc 默认参数全填）gcc/clang 接受（0，run 输出 2）、ftlc 推断错（pair* 进 Key）编译失败（1）→ 对照 #1369（set/multiset/multimap 同缺陷，未列 map）

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / dedup-search.txt / issue-draft.md。
