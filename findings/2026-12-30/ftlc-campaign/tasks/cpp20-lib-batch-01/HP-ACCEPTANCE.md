# HP 验收 · C++20 lib batch-01 (task 01a2c4f9-d3e1-7727-9652-8a4703164128)

- 20 features: 13 支持 / 1 ftlc-unsupported (chrono tz 16) / 6 DIFF (worker 报)
- HP 亲自复现（/tmp/hpv，ftlc 0.5.5 + gcc 16.2.0 + clang 23.1.7, -std=c++20 -O0）:
  - 01 std::endian→int: ftlc=0 rc=0, gcc=1, clang=1 → 复现 ✔ **#1292** godbolt https://godbolt.org/z/sfTqYhGb5
  - 03 atomic<double> *=: ftlc=0 rc=0, gcc=1, clang=1 → 复现 ✔ **#1293** https://godbolt.org/z/jGWW166P4
  - 06 constexpr complex sqrt: ftlc=0 rc=1, gcc=1, clang=1 → 复现 ✔ **#1294** https://godbolt.org/z/b4d7M9KTf
  - 09 partial_ordering→weak_ordering: ftlc=0 rc=0, gcc=1, clang=1 → 复现 ✔ **#1295** https://godbolt.org/z/dhfE79419
  - 15 span<int,2> from int[3]: ftlc=0 rc=0, gcc=1, clang=1 → 复现 ✔ **#1296** https://godbolt.org/z/EdT1EPjP5
  - 20 no-arg string::reserve() rejected: ftlc=1, gcc=0, clang=0（rejects-valid）→ 复现 ✔ **#1297** https://godbolt.org/z/5x8b3TqPj
- 查重 6 例无重复；短链已写入 issue 正文+回读 ok
- 结论: worker 交付真实，6 条新 issue #1292–#1297 关闭本条
