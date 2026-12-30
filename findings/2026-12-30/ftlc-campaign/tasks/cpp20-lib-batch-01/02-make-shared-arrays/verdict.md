# 02-make-shared-arrays — 支持

**Feature**: Extending std::make_shared() to support arrays (FTM)* — P0674R1
**Why introduced**: P0674R1 adds std::make_shared<T[]> / make_shared<T[N]> so arrays can be created with one allocation and the pointer survives aliasing/shared ownership.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/shared_ptr/make_shared.html

## 穿透性用例
- `case.cpp`: make_shared<int[]>(4) (value-initialised owned array), make_shared<double[3]>(2.5) (each element == 2.5), make_shared<std::string[2]>() default-initialised array with shared_ptr semantics (`use_count==1`, `get()!=nullptr`).
- `neg_value_init.cpp`: make_shared<int[4]>() yields four zero-initialised elements (identical output to gcc).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 1/None | 0/0 | false |
| neg_value_init.cpp | 0/0 | 1/None | 0/0 | false |

Stdout (case.cpp, all three): `a=1,2,3,4 sizeof=16 | b=2.5,2.5,2.5 | s=hi,yo use=1 ptr=1`

**Verdict: 支持** — see result.txt for exact per-compiler stderr first line + md5s.
