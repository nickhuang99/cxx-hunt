# HP 验收 · C++20 lang batch-04 (task 01a2c4f9-ce1d-71ab-9e89-29373b48df61, commit b699c19/ce9114f)

- 17 features: 14 支持 / 3 DIFF (worker 报)
- HP 亲自复现（/tmp/hpv，ftlc 0.5.5 + gcc 16.2.0 + clang 23.1.7, -std=c++20 -O0）:
  - 08 p1186r3 only operator< → a > b synthesized: ftlc=0 run rc=1, gcc=1, clang=1 → 复现 ✔ **#1284**
  - 10 p1814r0 deduction guide for alias template: ftlc=0 run rc=0, gcc=1, clang=1 → 复现 ✔ **#1285**
  - 13 p1946r0 defaulted member operator==(S) by value: ftlc=0 run rc=1, gcc=1, clang=1 → 复现 ✔ **#1286**
- 查重: 3 例 worker dedup-search + snapshot 0 命中 → 新 issue
- 结论: worker 交付真实，3 条新 issue #1284–#1286 关闭本条
