# issue-draft — NOT a new issue: known #1413 (C++17: C++23 from_range / iterator-pair deduction guides leak into -std=c++17)

Same defect: `std::unordered_set s(std::from_range, v)` accepted under -std=c++17 (gcc/clang reject). #1413 already lists unordered_*. No new issue.
