# cpp20-lang-batch-02 — FTLC C++20 language feature batch (17 features, cpp20-lang-raw lines 19-35)

Run: 2026-12-30, ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8), gcc 16.2.0, clang 23.1.7. All three compiled with `-std=c++20 -O0`; ftlc run with `FTLC_NOCACHE=1`.
Per-feature dirs hold `case.cpp`, `cmd.txt`, `result.txt`, `verdict.md` (DIFF dirs also `issue-draft.md` + `dedup-search.txt`).
`batch-result.tsv` (no header, 9 cols): feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note.
`run3c20.sh` / `gen-results.sh` reproduce the three-way matrix from a mktemp sandbox.

Verdicts: 支持 13, DIFF 4 (P0634R3, P0969R0, P0892R2 — candidate new bugs; P0941R2 — known #701 FTM macro value).
