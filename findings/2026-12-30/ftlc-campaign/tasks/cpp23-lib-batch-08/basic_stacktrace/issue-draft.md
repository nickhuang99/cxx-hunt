# issue-draft: std::stacktrace::current() returns an empty stacktrace in ftlc (stub)

**Version**: ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8
**Status**: KNOWN — no new issue. GitHub search `repo:rysana-os/ftlc stacktrace` (2026-12-30) returns
- **#1239** `ftlc <stacktrace> compiles but returns empty stub (std::stacktrace::current().size()==0)`  <- exact match
- #1251 (std::format of std::stacktrace fails to compile, tuple_size<stacktrace_entry> incomplete) — related but different
- #701 (FTM macros; __cpp_lib_stacktrace undefined in ftlc vs 202011L in gcc/clang) — known #701

## Observed (this batch, -std=c++23 -O0)
- gcc 16.2.0 / clang 23.1.7: std::stacktrace::current().size() >= 1, st[0].description() non-empty
- ftlc 0.5.5: cc=0, run=0, size()==0 (current().empty()), st[0] never reached
- repro: case.cpp / repro_min.cpp in this directory
- source pointer: /tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/locale.hpp:1031-1043 (current() returns empty(), operator[] __builtin_trap)
