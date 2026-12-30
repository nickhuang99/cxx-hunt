# issue-draft — 02-integer-sequence-n3658 — KNOWN #1332 (already filed from cpp14-lib-batch-01)

The DIFF probe is the same defect already filed as issue
https://github.com/rysana-os/ftlc/issues/1332 ("C++14: std::tuple_size<integer_sequence> accepted
(C++26 [intseq.binding] specialization leaks into C++14)"):

- `probe_tuple_size.cpp` / `min/probe_tuple_size.cpp`: `std::tuple_size<std::make_index_sequence<3>>::value == 3`
  — gcc=clang cc=1, ftlc cc=0.

No new issue drafted here.

Also checked and NOT a DIFF at C++14: `std::integer_sequence<double>` is accepted by all three
(gcc=clang=ftlc cc=0, output ok) — the C++23 prohibition (issue #1548) is not visible under -std=c++14 with
these compilers (gcc 16.2.0/clang 23.1.7 libstdc++ 11 both accept too).
