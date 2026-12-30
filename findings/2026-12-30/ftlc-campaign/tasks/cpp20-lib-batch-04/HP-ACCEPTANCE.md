# HP 验收 · C++20 lib batch-04 (task 01a2c4f9-d471-7c77-8613-430311127aa0)

- 19 features: 15 支持 / 4 DIFF (worker 报)
- HP 亲自复现（/tmp/hpv，ftlc 0.5.5 + gcc 16.2.0 + clang 23.1.7(-isystem /usr/include/c++/11), -std=c++20 -O0）:
  - 03 p0408r7 stringbuf allocator-extended move ctor: ftlc=1, gcc=0, clang=0（rejects-valid）→ 复现 ✔ **#1302** godbolt https://godbolt.org/z/s6qMfnKec
  - 10 p0426r1 constexpr string OOB subscript: ftlc=0 rc=0, gcc=1, clang=1 → 复现 ✔ **#1303** https://godbolt.org/z/rrrcenYTc
  - 17 p0883r2 static_assert(ai.load()==0) 只 warning 跳过：ftlc=0, gcc=1, clang=1 → 复现但 **same family #410**（#888/#926 同类），不重提
  - 19 p0586r2 cmp_equal(true,1)：ftlc=0 rc=1, gcc=1, clang=1 → 复现但 **same root #1121**（cmp_* 不约束标准整数类型）→ 已给 #1121 留 comment 8209399333（不重提新 issue）
- 查重: 03/10 无命中 → 两条新 issue
- 结论: worker 交付真实，#1302 #1303 关闭本条，另 2 条正确归并到既有 #410 / #1121。
