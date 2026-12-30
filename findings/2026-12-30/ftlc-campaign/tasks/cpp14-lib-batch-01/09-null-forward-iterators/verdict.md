# 09-null-forward-iterators — 支持

**Feature**: Null forward iterators (FTM)* — N3644
**Why introduced**: N3644 requires that a value-initialized forward iterator compares equal to another value-initialized iterator of the same type (null forward iterators), so empty ranges and default-constructed iterators are well-defined.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/iterator.html

## 穿透性用例 (case.cpp)
- default-constructed iterators of vector/string/list/forward_list/deque/set/map/array compare == and != equal; vector iterator == const_iterator (both null); empty container begin()==end(); copy of null stays equal; runtime print of 12 flags.

## 三方结果 (-std=c++14 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true, md5 `aa3caea5119d70d4a88645f424815c4a` |

Stdout (all three, case.cpp): `eq=1 ne=0 same_const=1 s=1 l=1 f=1 d=1 st=1 m=1 a=1 empty_beg_end=1 copy=1`

**Verdict: 支持** — case.cpp agrees on all three (cc=0, run=0, md5 aa3caea5): null forward iterators compare equal across all containers tested. FTM absence is #701, not re-filed.

FTM: `__cpp_lib_null_iterators`: gcc = 201304L, clang = 201304L, ftlc does NOT define it → known #701 class (missing FTM macro), feature works.
