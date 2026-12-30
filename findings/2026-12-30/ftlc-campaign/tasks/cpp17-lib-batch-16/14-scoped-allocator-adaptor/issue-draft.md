# issue-draft — DO NOT FILE: known #1390

No new issue. Duplicate of rysana-os/ftlc#1390 "C++20 P0591R4: std::string construction from
std::scoped_allocator_adaptor rejected" — same surviving root cause: the uses-allocator construct path does not
accept `std::scoped_allocator_adaptor<...>` as the inner allocator, and the error text is the same family
`no matching function for call to '__ftl_range_assign(... , const std::scoped_allocator_adaptor<...>)'`.
Repro here (repro_min.cpp, -std=c++17 -O0): vector<vector<int>> / vector<string> with scoped_allocator_adaptor
emplace — gcc 16.2.0 / clang 23.1.7 cc=0 run ok, ftlc cc=1. See dedup-search.txt.
Note: probe_ctad.cpp (C++17 deduction guide) is a libstdc++ 16.2.0 host-header gap (gcc/clang reject), ftlc is correct.
