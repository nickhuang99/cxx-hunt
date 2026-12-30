# HP 验收 · C++20 lang batch-02 (task 01a2c4f9-c761-7ebf-90ae-428ed4eda2aa, commit 9621587)

- 17 features: 13 支持 / 4 DIFF（worker 报）
- HP 亲自复现（/tmp/hpv，ftlc 0.5.5 + gcc 16.2.0 + clang 23.1.7, -std=c++20 -O0）:
  - p0634r3 neg_needs_typename.cpp: ftlc=0 run rc=3, gcc=1, clang=1 → 复现 ✔ issue **#1276** (godbolt https://godbolt.org/z/abvTEseGE)
  - p0969r0 neg_private_from_outside.cpp: ftlc=0 run rc=1, gcc=1, clang=1 → 复现 ✔ issue **#1277** (godbolt https://godbolt.org/z/fK3fjP9Mx)
  - p0892r2 neg_nonconst.cpp: ftlc=0 run rc=0, gcc=1, clang=1 → 复现 ✔ issue **#1278** (godbolt https://godbolt.org/z/31P4f6TKh)
  - p0941r2 (__cpp_constexpr 201304 vs 202002): known #701, 不重提 ✔
- 查重: 三例 github search 0 命中自身（closest #1111 反向、#327 其它）→ 全部新 issue
- 结论: worker 交付真实，3 条新 issue #1276/#1277/#1278 关闭本条
