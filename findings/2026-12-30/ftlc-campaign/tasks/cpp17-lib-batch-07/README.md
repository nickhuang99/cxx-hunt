# cpp17-lib-batch-07 — FTLC C++17 container member pass (20 features)

Scope: `tasks/cpp17-lib-batch-07.features.txt` (20 rows from the local cppreference since-C++17 member
table: set/multiset/multimap `extract`, `merge`, deduction guides — `extract` and `merge` each appear
twice because the same page carries two table rows — plus the deduction guides of
array/vector/queue/list/forward_list).

Toolchain (all runs `-std=c++17 -O0`, inside a `mktemp -d /tmp/ftlc-worker-*` sandbox with nested
HOME/TMPDIR and `FTLC_NOCACHE=1`):
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc` (source snapshot `04df8fc49ed8`)
- g++ 16.2.0 `/mnt/sda1/gccdev/install/bin/g++` (LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64)
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`
  (`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`)
- Linux 5.15.0-185-generic

Per-feature folder: `case.cpp` (positive, penetrating), `cmd.txt`, `result.txt`, `verdict.md`;
negative/boundary probes live beside them as `neg*.cpp` / `probe_*.cpp` / `repro_min*.cpp` and are
reported in the same `result.txt`. DIFF folders (03, 08, 18, 12) also carry `issue-draft.md` and
`dedup-search.txt`.

Verdicts: 16 × 支持; 4 × DIFF in two families:
- **03 / 08 / 18 — missing 4-argument associative-container deduction guide.** `std::set s(v.begin(),
  v.end(), comp, alloc)` (guide (1) with both defaulted parameters supplied) deduces
  `set<int*, int*, std::greater<int>>` in ftlc and fails to compile; gcc/clang deduce
  `set<int, std::greater<int>, std::allocator<int>>`. Same for multiset/multimap. Source:
  `src/rt/prelude/map_set.hpp:1514-1547` `__FTL_ASSOC_GUIDES` has no `S(It, It, C, A)` guide.
- **12 — std::vector braced-list element type.** `std::vector v{1, 2.0}` is rejected by ftlc with
  "narrowing conversion of a constant from 'double' to 'int'" while gcc/clang deduce
  `std::vector<double>`; conversely `std::vector v{2.0, 1}` is accepted by ftlc (deducing
  `vector<double>`, output binary exits rc=2 on the failing static_assert) while gcc/clang reject it
  with a narrowing diagnostic. ftlc takes value_type from the first element instead of the common
  type of the list.

FTM note (measured with `-dM -E -x c++ /dev/null` and `echo | ... -dM -E -`):
`__cpp_deduction_guides=201703L` is defined by all three. `__cpp_lib_node_extract=201606L` appears
in ftlc's no-include output (its prelude defines it) while gcc/clang only define it after including
`<version>`/`<set>` — same class as known #701, recorded as a note only, no new issue.
`__cpp_lib_associative_heterogeneous_*` is absent from ftlc's no-include output — also #701 family.
