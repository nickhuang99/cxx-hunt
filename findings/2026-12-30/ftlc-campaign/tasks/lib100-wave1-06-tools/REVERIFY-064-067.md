# Re-verification receipt — lib-064..lib-067 (2026-12-30)

Scope: the 80 slug dirs of `tasks/lib-064..lib-067` (4 batches × 20 C++11 container-member pages),
already committed at `ae9eeaa` (`6ae58e64`, inherited by this ground).

This run re-ran EVERY slug's `case.cpp` three ways on this ground
(ftlc 0.5.5 `FTLC_NOCACHE=1` / gcc 16.2.0 / clang 23.1.7 + gcc16 headers, `-std=c++11 -O0`)
and compared the fresh compile/run exit codes and stdout md5 against each slug's committed `result.txt`.

Result (fresh run, 2026-12-30):

| batch | rows | 9-col | slugs w/ case.cpp+cmd.txt+result.txt+verdict.md | 支持 | 拒绝 | ftlc-unsupported | DIFF | mismatches vs committed result.txt |
|---|---|---|---|---|---|---|---|---|
| lib-064 | 20 | yes | 20/20 | 20 | 0 | 0 | 0 | 0 |
| lib-065 | 20 | yes | 20/20 | 20 | 0 | 0 | 0 | 0 |
| lib-066 | 20 | yes | 20/20 | 20 | 0 | 0 | 0 | 0 |
| lib-067 | 20 | yes | 20/20 | 20 | 0 | 0 | 0 | 0 |

- 80/80 slugs: gcc_cc = clang_cc = ftlc_cc = 0, run rc = 0, stdout md5 identical across the three.
- 0 DIFF rows → no `repro_min.cpp` / `dedup-search.txt` / `issue-draft.md` extras are required for these four batches.
- Re-verification driver: `reverify.py` in session `01a2c6a0-e92d-7b1a-a244-99be63e7c594`
  (log: `reverify.log`, machine output: `sand-reverify/reverify.json`) — evidence outside the repo.
