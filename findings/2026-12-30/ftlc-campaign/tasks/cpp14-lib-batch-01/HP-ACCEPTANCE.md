# HP 验收 · C++14 lib batch-01 (task 01a2c4f9-da30-76fb-bd85-68d5672082ab, commit 5b34b18)

- 13 features: 7 支持 / 6 DIFF (worker 报)
- HP 亲自复现（-std=c++14 -O0，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）:
  - 01 constexpr complex operator+: ftlc=0 gcc=1 clang=1 ✔ → **#1329** https://godbolt.org/z/EEGr6Eacd
  - 02 CTAD std::less l: ftlc=0 gcc=1 clang=1 ✔ → **#1330** https://godbolt.org/z/n57YrTb8G
  - 05 constexpr array.at(5) OOB: ftlc=0 gcc=1 clang=1 ✔ → **#1331** https://godbolt.org/z/seM1jzKad
  - 13 tuple_size<make_index_sequence>: ftlc=0 gcc=1 clang=1 ✔ → **#1332** https://godbolt.org/z/n8dfs8boP
  - 03 result_of SFINAE static_assert missing member type: ftlc=0 gcc=1 clang=1 → **dup #410 family**（不重提）
  - 06 static_assert over constexpr initializer_list: worker 自标 NO NEW ISSUE (#888/#410 family) → 不重提
- 查重: 4 条新 issue 无精确命中
