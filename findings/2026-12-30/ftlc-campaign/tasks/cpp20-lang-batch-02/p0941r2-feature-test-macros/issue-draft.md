# Issue draft (known #701 — NO new issue)

**Title**: P0941R2 / feature-test macro `__cpp_constexpr` = 201304L in ftlc vs 202002L in gcc/clang (C++20)

**Dedup**: GitHub search `repo:rysana-os/ftlc explicit specifier constant expression` → #701 open "`<version>`: 43 feature-test macros are not defined and 15 have an older value, although the features work"; same class as memory `__cpp_concepts 201907 vs 202002` already tracked and reported by our cpp23-lang-batch-04/p2493r0 (known #701, no new issue).
Also `--dM -E`: ftlc `__cpp_init_captures 201304L` vs gcc/clang `201803L` (P0780R2 value) — same #701 family.

**Evidence**: case.cpp prints `char8_t=202207 constexpr=201304 ice=201811 has_version=1` in ftlc vs `... constexpr=202002 ...` in gcc and clang (md5 9194e4685911a558ff2c9272b8784440 vs 6da2d487ec07215a3535cf7c198af87f).
**Conclusion**: known #701, no new report.
