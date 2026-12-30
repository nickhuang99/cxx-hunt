# 15-std-span — DIFF

**Feature**: std::span (FTM)* — P0122R7
**Why introduced**: P0122R7 introduces std::span<T, Extent> — a non-owning view over a contiguous range with an optional compile-time extent — as the vocabulary type for contiguous buffers.
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/span.html

## 穿透性用例
- `case.cpp`: dynamic span from a C array, fixed-extent span span<int,3>, subspan / subspan(1,2), const span from vector, as_bytes — all sizes/elements verified.
- `min_span_extent.cpp` (DIFF minimal repro): `std::span<int,2> s(a)` where `int a[3]` — [span.cons]/14 constrains the extent: a static_extent of 2 cannot be built from a range whose size is 3, so it is ill-formed; gcc/clang reject, ftlc accepts a span and reports size()==2 (and ftlc's own is_constructible<...> answers false — mcs self-inconsistent).

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |
| min_span_extent.cpp | 1/None | 1/None | 0/0 | false |

Stdout (case.cpp, all three): `size=5 front=1 back=5 fixed=3 sub=2 sub0=2 cv=2 cv1=8 bytes=20`

**Verdict: DIFF** — see result.txt for exact per-compiler stderr first line + md5s.
