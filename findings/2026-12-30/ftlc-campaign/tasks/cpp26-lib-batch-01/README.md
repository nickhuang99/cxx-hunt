# cpp26-lib-batch-01 — FTLC C++26 库特性三方实测（21 条）

**Batch**: cpp26-lib-batch-01（`cpp26-lib-raw.tsv` 前 21 条），`-std=c++26 -O0`（三方一律）
**Environment**: ftlc 0.5.5 (x64-linux, rev 04df8fc49ed8) | gcc 16.2.0 | clang 23.1.7 | Linux 5.15.0-185-generic
**Sandbox**: `mktemp -d /tmp/ftlc-worker-XXXXXX`, HOME/TMPDIR inside it, `FTLC_NOCACHE=1`, `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
**clang flags**: `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`（host libstdc++ 11，按 batch brief）

## Result summary (`batch-result.tsv`, 21 rows, no header, 9 columns)
`feature_id	feature	paper	gcc_cc	clang_cc	ftlc_cc	run_same	verdict	note`

| verdict | count | ids |
|---|---|---|
| 支持 | 6 | 05,10,11,19,20,21 |
| DIFF | 11 | 01,02,03,04,06,09,12,14,16,17,18 — each has min repro + dedup-search.txt + issue-draft.md |
| 拒绝 | 4 | 07,08,13,15 — three-way consistent rejection (none of the three implements the feature: no `<rcu>`/`<hazard_pointer>` header; no `std::is_within_lifetime`; no `std::hash<std::weak_ptr>`) |
| ftlc-unsupported | 0 | — |

## Per-feature folders
Each of the 21 folders holds `case.cpp`, `cmd.txt`, `result.txt`, `verdict.md`. DIFF folders add the minimal repro (`min_*.cpp`), `dedup-search.txt` and `issue-draft.md`; a few non-DIFF folders carry an extra probe (`min_constexpr_complex_abs.cpp`, `probe_names.cpp`, `probe_intmax.cpp`).

## Notes / caveats
- **clang 23.1.7 header limitation**: pinned to host libstdc++ 11 headers (as required), clang lacks many C++26 headers/APIs (`<format>`, `<text_encoding>`, `native_handle`, `ispanstream`, `function_ref`, chrono hashes, hetero associative overloads, bitset/stringbuf from string_view, constexpr sqrt ...). Every `result.txt` records, per file, a `CTL for <file>:` control line — the same file built by clang-23 against the **gcc 16.2.0** libstdc++ headers. Where the control makes clang agree with gcc, the gcc/ftlc difference is recorded as DIFF (the feature is implemented by gcc's library, not by ftlc); where only clang-the-compiler fails even with gcc headers, that is a clang limitation, not DIFF.
- **FTM macro differences** (`__cpp_lib_to_string`, `__cpp_lib_text_encoding`, `__cpp_lib_associative_heterogeneous_insertion`, `__cpp_lib_fstream_native_handle`, `__cpp_lib_sstream_from_string_view`, `__cpp_lib_ratio`, `__cpp_lib_constexpr_cmath`, `__cpp_lib_rcu`, `__cpp_lib_hazard_pointer`, `__cpp_lib_is_within_lifetime`, ...) are of the known #701 class and are NOT filed as issues here; values were probed with `FTLC_NOCACHE=1 ftlc -std=c++26 -dM -E -x c++` (<version>).
- **19-constexpr-cmath-complex**: ftlc is ahead of gcc/clang on `constexpr std::abs(std::complex)` (C++26 [complex.value.ops]); gcc=clang reject. Per batch-02 precedent (ftlc correct, gcc/clang lag) this is recorded as 支持, not DIFF.
- **20-ratio-si-prefixes**: on this host `intmax_t` is 64-bit; [ratio.si]/1 says the new SI prefix typedefs are declared only if their constants fit `intmax_t`, so none of quecto/ronto/yocto/zepto/ronna/quetta exists — all three compilers agree (probe_names.cpp rejected by all three). 支持.
- **09 projected** and **12 variant visit**: positive part agrees gcc/fltc; the DIFF is the negative minimal repro (ftlc accepts a non-invocable `std::projected<int*, int>`; ftlc member `variant::visit` accepts mixed return types — likely same root cause as open #998 item 2).
- **Dedup**: all DIFF findings were searched against the local 1274-issue snapshot (`findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json`); a subset was also checked against the live GitHub search API (results in each `dedup-search.txt`). Issue drafts are for HP review.
