# issue-draft — DO NOT FILE: known #997 (section 3)

No new issue. Duplicate of rysana-os/ftlc#997 "C++23 library: five valarray, duration and ratio conformance defects",
section 3 "chrono::abs participates for an unsigned duration representation" (same repro, same cause
`src/rt/prelude/chrono.hpp:224` lacks the `numeric_limits<Rep>::is_signed` constraint).
Evidence here: -std=c++17 probe_unsigned.cpp gcc=1 clang=1 ftlc=0 (`abs_unsigned=1`); dedup-search.txt.
