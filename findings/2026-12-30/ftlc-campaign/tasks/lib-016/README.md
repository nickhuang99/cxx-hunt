# lib-016 runners (C++23, 20 pages)

- run_batch.py <batch-dir> [--jobs N] [slug ...]: three-way runner (ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7, `-std=c++23 -O0`).
  Reads <batch-dir>/features.py (STD, FEATURES=[{slug, feature, paper, page, code, note?}]),
  writes <batch-dir>/<slug>/{case.cpp,cmd.txt,result.txt,verdict.md} and <batch-dir>/batch-result.tsv (9 cols x 20 rows).
  ftlc: FTLC_NOCACHE=1; gcc: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64; clang: -nostdinc++ + gcc16 libstdc++ headers.
  Sandbox: mktemp -d /tmp/ftlc-lib-<batch>-XXXXXX (never writes the source tree / shared dirs).
- DIFF dirs additionally carry repro_min.cpp + repro_result.txt (three-way re-run of the minimal repro),
  dedup-search.txt (GitHub search API + local 1274-issue snapshot) and issue-draft.md (NEW candidate; HP files).

Result (this run): 15 支持 / 0 拒绝 / 0 ftlc-unsupported / 5 DIFF (06 + 17/18/19/20)
  - 06-generator-promise-type-operator-new: promise_type::operator new(size_t) hidden for Allocator=void
    (ftlc coroutine.hpp:441 requires(!is_void_v<Al> && is_default_constructible_v<Al>)) -> NEW candidate
  - 17/18/19/20 set/map/multiset/multimap: 4-arg from_range ctor (from_range, R&&, Compare, Allocator) missing
    (ftlc map_set.hpp:1270/1273) -> NEW candidate family (one issue)
