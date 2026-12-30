# 12-heterogeneous-lookup — 支持

**Feature**: Heterogeneous associative lookup (FTM)* — N3657
**Why introduced**: N3657 lets associative containers with a transparent comparator (std::less<>) do find/count/lower_bound/upper_bound/equal_range with a key of a different type, avoiding a temporary key object (used with const char* against std::set<std::string>).
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/set.html, .../container/unordered_set.html; /mnt/sda3/diabloforum/cxx-2026-12-02/associative.reqmts.html

## 穿透性用例 (case.cpp)
- std::set<std::string, std::less<>> and std::map<std::string,int,std::less<>>: find/count/lower_bound/upper_bound/equal_range with const char* keys (no temporary), hit and miss, boundary lower/upper_bound ("b" -> beta, "o" -> one, upper_bound("one") -> three), std::string key too; runtime print.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `5967d754bccbfc828b9ee35e741ea389` |

Stdout (all three, case.cpp): `f1=1 f2=0 c1=1 lb=beta ub=beta mf=1 m=1/3 eq=1 mc=1 sf=1`

**Verdict: 支持** — case.cpp agrees on all three (cc=0, run=0, md5 5967d754): heterogeneous find/count/lower_bound/upper_bound/equal_range on set and map with std::less<> work identically.

FTM: `__cpp_lib_associative_heterogeneous_lookup` is NOT defined by any of the three under -std=c++14 (gcc/clang/201304L appears only via <version> in newer libs) — no value difference to report.
