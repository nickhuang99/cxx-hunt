# Issue draft (known — dedup hit #701, no new issue needed)

**Title**: P2493R0 — `__cpp_concepts` must be 202002L in C++23.

**Dedup**: GitHub search `repo:rysana-os/ftlc __cpp_concepts` → **#701 open**: `` `<version>`: 43 feature-test macros are not defined and 15 have an older value `` (body table: `| __cpp_concepts | 201907 | 202002 | conditionally trivial special member functions |`).
**Conclusion**: known issue, no new report. Evidence kept as `repro_cpp_concepts_ftm.cpp` + result.txt.
ftlc: `#define __cpp_concepts 201907L`; gcc 16.2.0 / clang 23.1.7: 202002L.
