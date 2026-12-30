# cpp23-lib-batch-10 — FTLC C++23 `<string>` members three-way measured (20 rows)

Batch 10 from `../cpp23-lib-batch-10.features.txt` (20 rows = 13 distinct members, several repeated in the
cppreference since-cxx23 member table; duplicates got their own directory and a distinct probe).
Three-way: ftlc 0.5.5 (`FTLC_NOCACHE=1`) / gcc 16.2.0 / clang 23.1.7 (libstdc++ 16.2.0 headers), `-std=c++23 -O0`.

## Summary (20 rows)
- 支持: 10 — basic_string-resize_and_overwrite, resize_and_overwrite, basic_string_view-contains,
  contains-string-view-page, basic_string-append, basic_string-replace, basic_string-resize,
  basic_string-assign, basic_string-ends_with, insert_range
- DIFF: 10 — basic_string-assign_range, basic_string-insert_range, basic_string-append_range,
  basic_string-replace_with_range, basic_string-contains, assign_range, append_range, replace_with_range,
  contains, basic_string-insert
- 拒绝: 0
- ftlc-unsupported: 0
- Known #701 (not re-reported): `__cpp_lib_containers_ranges` undefined in ftlc (202202L in gcc/clang);
  `__cpp_lib_string_contains 202011L` and `__cpp_lib_string_resize_and_overwrite 202110L` are identical in all three.

## The 5 DIFF root causes (10 rows)
1. **subrange rejected by `*_range`** (6 rows: basic_string-assign_range, basic_string-replace_with_range,
   assign_range, append_range, replace_with_range, and the subrange line of basic_string-append_range):
   `s.assign_range(std::ranges::subrange(...))` → ftlc cc=1 `no matching function: the argument has no implicit conversion to a string`
   (gcc=clang cc=0). Root: `src/front/sema_library.cpp:203-207` treats a class with `explicit operator string_view` as a
   string argument candidate; `std::ranges::subrange` has `explicit operator string_view()` (`ranges.hpp:3610`, `:985`).
2. **wide/narrow basic_string lacks the range members** (basic_string-append_range): `std::wstring::append_range(wstring_view)`
   → ftlc cc=1 `no member function named 'append_range' in 'std::basic_string<wchar_t>'` (gcc=clang cc=0);
   same for assign_range/insert_range/replace_with_range on wchar_t/u16/u32 (measured, see issue-draft.md).
3. **`contains(int)` accepted** (basic_string-contains, contains): `s.contains(0)` / `s.contains(0L)` are ambiguous in
   gcc=clang (cc=1) but ftlc cc=0 and prints 0. `std::string_view::contains(0)` IS correctly ambiguous in ftlc.
4. **non-existent `insert(const_iterator, const string&)` accepted** (basic_string-insert): gcc=clang cc=1, ftlc cc=0
   and runs printing `XYab`. Related: `std::vector<int>{1}.insert(0, 2)` → ftlc cc=0, SIGSEGV (139), gcc=clang cc=1.
5. **`insert_range(int, range)` accepted then aborts** (basic_string-insert_range, neg.cpp == repro_min.cpp):
   gcc=clang cc=1; ftlc cc=0, runtime SIGABRT (-6), `basic_string::replace: __pos (which is 18446603341866369768) > this->size() (which is 1)`.

## Layout
- `<slug>/{case.cpp,cmd.txt,result.txt,verdict.md}` for all 20 slugs.
- DIFF slugs additionally: `repro_min.cpp`, `issue-draft.md`, `dedup-search.txt`.
- `neg.cpp` in the 4 `*_range` slugs of the C++23 range API (ill-formed call, rejected by gcc/clang).

## slug ↔ feature list (same order as features.txt)
| # | feature (features.txt) | slug | verdict |
|---|---|---|---|
| 1 | basic_string::assign_range | basic_string-assign_range | DIFF (subrange) |
| 2 | basic_string::insert_range | basic_string-insert_range | DIFF (int position accepted → abort) |
| 3 | basic_string::append_range | basic_string-append_range | DIFF (wstring/wide missing; subrange) |
| 4 | basic_string::replace_with_range | basic_string-replace_with_range | DIFF (subrange) |
| 5 | basic_string::resize_and_overwrite | basic_string-resize_and_overwrite | 支持 |
| 6 | basic_string::contains | basic_string-contains | DIFF (contains(int) accepted) |
| 7 | assign_range | assign_range | DIFF (subrange) |
| 8 | insert_range | insert_range | 支持 |
| 9 | append_range | append_range | DIFF (subrange) |
| 10 | replace_with_range | replace_with_range | DIFF (subrange) |
| 11 | resize_and_overwrite | resize_and_overwrite | 支持 |
| 12 | contains | contains | DIFF (contains(0L) accepted) |
| 13 | basic_string_view::contains | basic_string_view-contains | 支持 |
| 14 | contains | contains-string-view-page | 支持 |
| 15 | basic_string::append | basic_string-append | 支持 |
| 16 | basic_string::replace | basic_string-replace | 支持 |
| 17 | basic_string::resize | basic_string-resize | 支持 |
| 18 | basic_string::assign | basic_string-assign | 支持 |
| 19 | basic_string::insert | basic_string-insert | DIFF (iterator+string overload accepted) |
| 20 | basic_string::ends_with | basic_string-ends_with | 支持 |

## Notes
- The last 6 rows (basic_string::append/replace/resize/assign/insert/ends_with) are pre-C++23 members: they appear on
  the cppreference since-cxx23 table because of the constexpr-since-C++20 flags / C++23 reuse; they were tested
  anyway (positive + constexpr static_assert in cmd.txt), and insert yielded a DIFF.
- No numbers are invented: every cc / run rc / md5 in batch-result.tsv and result.txt comes from
  `python3 gen2.py` (each run in a fresh mktemp sandbox `/tmp/ftlc-worker-dyWEPa/gen/<slug>/<file>/`).
- batch-result.tsv: 20 rows, 9 columns, no header (`feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note`).
