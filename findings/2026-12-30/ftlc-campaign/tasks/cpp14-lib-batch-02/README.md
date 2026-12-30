# cpp14-lib-batch-02 — FTLC C++14 library feature batch (12 features, cpp14-lib-raw lines 14–25)

Run 2026-12-30, ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8), gcc 16.2.0, clang 23.1.7, all `-std=c++14 -O0`,
ftlc with `FTLC_NOCACHE=1`, inside sandbox `/tmp/ftlc-worker-CExMt3` (HOME/TMPDIR inside it; all intermediate files scratch only).
Every feature dir holds `case.cpp` (positive + edge), `cmd.txt`, `result.txt` (three-way matrix + probe rows), `verdict.md`.
DIFF dirs additionally hold `min/*.cpp` (minimal repro), `issue-draft.md`, `dedup-search.txt`.

`batch-result.tsv` — 12 rows, 9 columns, no header:
`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`

## Verdicts (12)
- 支持: 8 — n3659 shared_timed_mutex, n3669 constexpr member no-const, n3671 dual-range algos,
  n3779 complex UDL, lwg2247 is_null_pointer, lwg2112 is_final, lwg2285 make_reverse_iterator
  (FTM #701 only), n3891 shared_timed_mutex FTM (FTM #701 only, run_same=false because of the FTM line)
- DIFF: 4 — one per candidate bug, each with `min/` + `issue-draft.md` + dedup record:
  1. `n3668-exchange` — `std::exchange(const int&, 9)` accepted (gcc=clang cc=1, ftlc cc=0 run `r=5 a=5`);
     plus constexpr `std::exchange` in `-std=c++14` accepted by ftlc (gcc=clang cc=1).
  2. `n3670-get-by-type` — SFINAE probe of `std::get<T>` returns 1/1 for dup/none on gcc=clang, 0/0 on ftlc
     (ftlc uses `enable_if_t<__ftl_tup_one<T,Ts...>>` in the signature; libstdc++ static_assert in body).
     Candidate only — HP to judge whether SFINAE-friendliness is acceptable.
  3. `n3655-transformation-alias-templates` — `make_unsigned_t<float>` / `make_signed_t<bool>` / `void`
     accepted by ftlc (cc=0) vs gcc=clang cc=1; also at `-std=c++20/23` (where C++20 makes it ill-formed).
     Source `src/rt/prelude/type_traits.hpp:238-257` primary template returns T.
  4. `n3887-tuple_element_t` — `tuple_element_t<0, std::string>` (also int/void/int[3]/vector<int>)
     accepted by ftlc (cc=0, sizeof 1) vs gcc=clang cc=1; direct `tuple_element<...>::type` is correctly
     rejected by ftlc. Source `src/rt/prelude/type_traits.hpp:322-333`.
- 拒绝 / ftlc-unsupported / not_run: 0

## Known #701 (FTM macros) — NOT re-filed
Verified against issue #701's body (web_fetch): `__cpp_lib_shared_timed_mutex`, `__cpp_lib_make_reverse_iterator`,
`__cpp_lib_robust_nonmodifying_seq_ops` are listed among the 43 undefined macros. ftlc `-dM -E` confirms absent
at `-std=c++14`; functionality itself works (three-way output identical).

## Harness notes
- `cmd.txt` in each dir: three-way command used. gcc runs with `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`;
  clang 23.1.7 uses `/usr/include/c++/11` libstdc++-11 headers, `-L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`.
- `result.txt` format: `-- case :` rows from `mx.sh` then `-- probes (...):` rows for min repros / negative probes.
- Non-DIFF observations recorded in verdict.md (not counted as DIFF):
  - gcc libstdc++ asserts (`__ret == 0`) when `try_lock_shared_until` is called while holding a shared lock, aborting rc=134;
    clang & ftlc return false (gcc-only).
  - `is_final<Incomplete>`: gcc=clang cc=1 (libstdc++), ftlc cc=0 → UB per cppreference.
  - `2i` (int literal + i): gcc cc=1, clang cc=0, ftlc cc=0 → gcc≠clang.
  - clang 23 link of `<complex>` requires `-lm` (DSO missing otherwise) — harness fix, not a compiler bug.
  - ftlc constant-evaluates non-constexpr library functions (`std::sqrt` in constexpr: gcc cc=0 warns/accepts, clang cc=1, ftlc cc=0) — separate probe k6, recorded in 02 verdict context only.
