# issue-draft — 01-exchange-n3668 — KNOWN #1304 (already filed from cpp14-lib-batch-02)

The DIFF probes for std::exchange in this batch are the same two defects already filed as issue
https://github.com/rysana-os/ftlc/issues/1304 ("C++14: std::exchange accepts a const object and is
constexpr-folded in C++14 mode (N3668)"):

- `min_exchange_const.cpp`: `std::exchange(const int&, int)` — gcc=clang cc=1, ftlc cc=0 (r=5 a=5).
- `min_exchange_constexpr.cpp`: constexpr use of std::exchange in C++14 — gcc=clang cc=1, ftlc cc=0.

HP's HP-ACCEPTANCE.md of batch-02 confirmed it (#1304, godbolt https://godbolt.org/z/asKzY1sYs).
No new issue drafted here.

Related known #1253: `noexcept(std::exchange(x,5))` — in ftlc noexcept(std::exchange(int&,int)) == 1,
gcc 16.2.0 also 1 (libstdc++ marks exchange noexcept when the move-assign is), clang 23.1.7 (libstdc++ 11) = 0.
gcc != clang -> not an ftlc DIFF, recorded only.
