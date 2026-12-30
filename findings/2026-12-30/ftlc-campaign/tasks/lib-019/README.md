# lib-019 — C++23 library member pages, three-way (ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7, `-std=c++23 -O0`)

Source: `matrix/untested-100-batches.tsv` batch `lib-019` (20 page slots; `algorithm/ranges/return_types/min_max_result` appears twice).

- `runner`: `run_batch.py <this-dir> [--jobs N] [slug ...]` (reads `features.py`, writes `<slug>/{case.cpp,cmd.txt,result.txt,verdict.md}` and `batch-result.tsv`)
- Sandbox: `mktemp -d /tmp/ftlc-lib-lib-019-XXXXXX` (only /tmp)
- ftlc: `FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc`; gcc: `/mnt/sda1/gccdev/install/bin/g++` with `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`; clang: `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23 -nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 … -L/mnt/sda1/gccdev/install/lib64 -lstdc++`.

## Result (2026-12-30)

20 rows: **18 支持 / 2 DIFF / 0 拒绝 / 0 ftlc-unsupported**.

- `16-utility-feature-test` — DIFF, **KNOWN #701** (no new issue): `<version>` macros stale under ftlc 0.5.5 (`__cpp_lib_concepts` 202002 vs 202207; `__cpp_lib_ranges` 201911 vs 202302). `dedup-search.txt` present, no issue-draft.
- `19-ranges-swap` — DIFF, **NEW candidate** (`issue-draft.md`, dedup 0): `std::ranges::swap` rejects array operands whose element types differ (`IntLike[3]` / `int[3]`) even though each element pair is ADL-swappable — [range.swap]/4, P0896R4's own example. Single-element heterogeneous swap works in ftlc. Also reproduces at `-std=c++20`.

## Two verdict overrides with evidence (not ftlc differences)

- `01-is-corresponding-member` → 支持: gcc == ftlc (`1 1 1 0\n1 0`); clang 23.1.7 + libstdc++16 headers omit the trait because clang reports `__has_builtin(__builtin_is_corresponding_member)=0` (libstdc++ `type_traits.h:4056` guard). ftlc reports `__has_builtin=0` too yet supplies the trait.
- `06-ranges-min-max-result-b` is a DUPLICATE of `05` (same page listed twice in the batch matrix); both run identical code and are 支持.

## Note / fix history during this batch

- `03-iota` first draft wrongly used `int* end = std::iota(...)` (iota returns `void`) → fixed (all three agree it returns void).
- `05` first draft took `minmax_element` of a temporary (returns `std::ranges::dangling`, all three agree) → fixed to a named vector.
- `07-ranges-in-out-result` first draft dereferenced `*res.in` where `in` is past-the-end (UB; gcc 16 printed a garbage 128, clang/ftlc 0) → fixed to compare `in - src`. A separate probe showed gcc 16's `ranges::copy` range overload yielding `*r.in` differently in one probe; that probe also dereferenced past-the-end, so it is not counted as a finding.
- `14-range-adaptor-object` first draft moved the vector then iterated it (`std::move(tr)(std::move(v), sq)` then `for (x : r4)` over the moved-from vector) → all three printed 0; fixed by moving only the adaptor. Final output `30 30 30 30 / 1 9 25`.
