# Issue draft — merged into 08-queue-formatter

Same root cause as `08-queue-formatter/issue-draft.md`: ftlc 0.5.5 has no
`std::formatter<std::queue<T, Container, U...>, CharT>` / `<std::stack<...>>` / `<std::priority_queue<...>>`
specializations (src/rt/prelude/format.hpp only has the primary template at :418 and pair/tuple at :568-569),
so `std::formattable<std::queue<int>, char>` is `false` (repro_min.cpp: gcc=clang `f=1 fstr=1`, ftlc `f=0 fstr=0`)
and `std::format("{}", queue)` fails to compile (see 08-queue-formatter/repro_min.cpp).
File ONE issue (08) and reference both 08 and 10 in its body. Dedup record: 08-queue-formatter/dedup-search.txt.
