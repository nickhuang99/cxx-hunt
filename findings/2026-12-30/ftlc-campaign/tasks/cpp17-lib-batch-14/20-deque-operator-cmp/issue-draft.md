# issue-draft — NOT a separate issue: see ../10-multimap-operator-cmp/issue-draft.md

Same root cause: `<=>` token and C++20 container operator<=> accepted under -std=c++17 (deque instance: `std::deque<int> a{1,2}, b{1,3}; auto c = a <=> b;` ftlc cc=0 run=0 output `1 1`; gcc/clang cc=1).
