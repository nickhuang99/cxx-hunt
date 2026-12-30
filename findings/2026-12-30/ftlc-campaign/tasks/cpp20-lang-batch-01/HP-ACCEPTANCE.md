# HP 验收 · C++20 lang batch-01 (task 01a2c4f9-c72a-79b1-9ddd-0cde30724f60, commit d92b9a4)

- 18 features: 13 支持 / 5 DIFF (worker 报)
- HP 亲自复现（/tmp/hpv，ftlc 0.5.5 + gcc 16.2.0 + clang 23.1.7, -std=c++20 -O0）:
  - 01 p0409r2 [=, this] in main: ftlc=0 run rc=1, gcc=1, clang=1 → 复现 ✔ **#1287** godbolt https://godbolt.org/z/1je6oE857
  - 02 p0306r4 nested __VA_OPT__: ftlc=0 run rc=1, gcc=1, clang=1 → 复现 ✔ **#1288** https://godbolt.org/z/hcnPYTnx3
  - 03 p0329r4 designated init non-aggregate: ftlc=0 run rc=1, gcc=1, clang=1 → 复现 ✔ **#1289** https://godbolt.org/z/soz3eej95
  - 12 p0614r1 range-for init redeclaration: ftlc=0 run rc=0, gcc=1, clang=1 → 复现 ✔ **#1290** https://godbolt.org/z/Y9TKTs6aK
  - 14 p0641r2 defaulted copy assignment by value: ftlc=0 run rc=0, gcc=1, clang=1 → 复现 ✔ **#1291** https://godbolt.org/z/j7rT53zz9
- 查重: 5 例 GitHub search 0 命中自身 → 全为新 issue；短链已写进 issue 正文+回读 ok
- 结论: worker 交付真实，5 条新 issue #1287–#1291 关闭本条
