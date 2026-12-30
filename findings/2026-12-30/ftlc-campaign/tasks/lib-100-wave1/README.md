# lib-100 wave-1 (lib-001..lib-013) runners

- run_batch.py <batch-dir> [--jobs N] [slug ...]: three-way runner (ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7).
  Reads <batch-dir>/features.py (STD, FEATURES=[{slug, feature, paper, page, code, note?, verdict_override?, link?}]),
  writes <batch-dir>/<slug>/{case.cpp,cmd.txt,result.txt,verdict.md} and <batch-dir>/batch-result.tsv (9 cols x 20 rows).
  ftlc: FTLC_NOCACHE=1; gcc: LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64; clang: -nostdinc++ + gcc16 libstdc++ headers.
  Sandbox: mktemp -d /tmp/ftlc-lib-<batch>-XXXXXX (never writes the source tree / shared dirs).
- annotate.py: adds repro_min.cpp + dedup-search.txt for every DIFF, issue-draft.md for NEW candidates,
  and marks known #N / NEW candidate in the batch-result.tsv note column.

Verdicts: 支持 / 拒绝 / ftlc-unsupported / DIFF. DIFF note column always carries either "known #N (no new issue)"
or "NEW candidate -> issue-draft.md (dedup 0)".
