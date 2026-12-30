# 15-weak-ptr-as-key — 拒绝

**Feature**: Enabling the use of std::weak_ptr as keys in unordered associative containers (FTM)* — P1901R2
**Why introduced**: P1901R2 adds std::hash<std::weak_ptr<T>> (based on std::hash<shared_ptr<T>> of the owner) so weak_ptr can be used as a key in unordered containers.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/weak_ptr/hash.html (future page) ; /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/hash.html

## 穿透性用例
- `case.cpp` (positive/penetrating; boundary/negative probe where listed in result.txt).

## 三方结果 (-std=c++26 -O0)
| case | gcc cc/run | clang cc/run (libstdc++11) | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 1/None | 1/None | 1/None | false |

**FTM**: __cpp_lib_weak_ptr_as_key: ftlc/gcc/clang all undefined

**Verdict: 拒绝** — case.cpp: all three reject cc=1 — gcc cc=1 (static assertion failed: hash function must be copy constructible / std::hash<weak_ptr> deleted), clang 23.1.7 cc=1 (implicitly-deleted default ctor of unordered_map), ftlc cc=1 "std::hash has no specialization for 'std::weak_ptr<int>'". None implements P1901R2. -> 拒绝 (three-way consistent).

> clang 23.1.7 is pinned to the host libstdc++ 11 headers (batch brief). Each result.txt also carries a `CTL for <file>:` line: the same file built by clang-23 against the gcc 16.2.0 libstdc++ headers, to separate a clang-header limitation from a real three-way difference; it is a control, not part of the matrix.
