# issue-draft — NOT a separate issue: see ../14-unordered-map-erase-if/issue-draft.md

Same root cause: `std::erase_if(std::unordered_set&, Pred)` (P0458R2, C++20) accepted under -std=c++17 (ftlc cc=0, run prints `n=2 sz=1`; gcc/clang cc=1).
