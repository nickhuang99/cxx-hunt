# cpp26-lib-batch-05 — std::hash<std::chrono...> (P2592R3) + weekday formatter, C++26 library members

20 rows from `cpp26-lib-batch-05.features.txt` (feature<TAB>page). Every feature has its own directory:
`case.cpp` (penetrating case), `cmd.txt` (exact three-way + CTL commands), `result.txt` (one real run,
all rc + stdout md5 + ERR1), `verdict.md`.
DIFF dirs additionally carry `min.cpp` (minimal repro), `dedup-search.txt`, `issue-draft.md`.

## Summary (all at -std=c++26 -O0; ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7 + CTL = clang23 + gcc16 libstdc++ headers)

- **19 DIFF** — every `std::hash<std::chrono::X>` row: gcc 16.2.0 (and the CTL control) accept and run
  (`eq=1 noexcept=1` / unordered_set `size=2 has=1`), while **ftlc 0.5.5 rejects** with
  `error: std::hash has no specialization for 'std::chrono::...'` — ftlc has no P2592R3 specializations at all.
  clang 23.1.7 pinned to libstdc++-11 headers also fails (old header); CTL removes that. All 19 are the
  SAME root cause and **already tracked as open issue #1342** ("C++26: std::hash has no specialization for
  std::chrono value classes (P2592R3, rejects-valid)") → known #1342, no new issue. Per-type evidence kept.
- **1 支持** — `07-formatter-chrono-weekday`: `std::formatter<std::chrono::weekday>` (the list row says
  `formatter chrono/weekday/hash`; the real cppreference page is `chrono/weekday/formatter`, marked since
  C++20). gcc and ftlc both compile and run with byte-identical output
  `a=[Wednesday] b=[Sun 7 0] c=[      Mon]`; clang pinned to libstdc++-11 lacks `<format>` (CTL = same as gcc).
- **FTM** — `__cpp_lib_chrono`: ftlc 201907L, gcc 202306L, clang(libstdc++11) 201611. Value gap = known #701 family, not a new issue.

## Files
- `batch-result.tsv` — 20 rows × 9 cols, no header:
  `feature_id<TAB>feature<TAB>paper<TAB>gcc_cc<TAB>clang_cc<TAB>ftlc_cc<TAB>run_same<TAB>verdict<TAB>note`
- `01-hash-day/` … `20-hash-year_month_weekday/` — per-feature evidence (see above).
- Absolute path: `/home/nick/workspace/01a2c583-f0bb-73a8-bb40-51f465b08eca/findings/2026-12-30/ftlc-campaign/tasks/cpp26-lib-batch-05/batch-result.tsv`
