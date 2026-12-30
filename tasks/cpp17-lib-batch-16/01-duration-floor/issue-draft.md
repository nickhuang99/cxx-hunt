# issue-draft — DO NOT FILE: known #1044

No new issue. Duplicate of rysana-os/ftlc#1044 "C++23: four chrono duration conversion functions omit required
destination-type constraints" (covers duration_cast, floor, ceil, round — chrono.hpp:237-255).
Same detection-idiom repro as repro_min.cpp; measured under -std=c++17: gcc=0/clang=0 print floor_int_valid=0,
ftlc 0.5.5 prints floor_int_valid=1 (probe_sfinae.cpp / repro_min.cpp). See dedup-search.txt.
