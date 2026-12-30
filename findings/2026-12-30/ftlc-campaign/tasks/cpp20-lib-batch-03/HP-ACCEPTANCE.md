# HP 验收 · C++20 lib batch-03 (task 01a2c4f9-d444-7a37-8c55-6a9a0f6563bd, commit 2809a42)

- 20 features: 17 支持 / 1 ftlc-unsupported (header units P1502R1) / 3 DIFF (worker 报, 含 1 dup)
- HP 亲自复现（/tmp/hpv，ftlc 0.5.5 + gcc 16.2.0 + clang 23.1.7(-isystem /usr/include/c++/11), -std=c++20 -O0）:
  - p1007r3 assume_aligned<3>: ftlc=0 run rc=1, gcc=1, clang=1 → 复现 ✔ **#1300** godbolt https://godbolt.org/z/W4ffK1hbW
  - p1032r1 constexpr unique_ptr under -std=c++20: ftlc=0 run rc=42, gcc=1, clang=1 → 复现 ✔ **#1301** https://godbolt.org/z/vE91qGz3o
  - p0811r3 midpoint(1,2.0) static_assert (neg_midpoint_mixed): ftlc=0 rc=0, gcc=1, clang=1 → 复现但 **dup of #410**（static_assert 条件错误被忽略），worker 已正确标 DUPLICATE，不重提
- 查重: assume_aligned 0 命中、constexpr unique_ptr 仅 #701 无关 → 两条新 issue
- 结论: worker 交付真实，#1300 #1301 关闭本条（注：编号 1299 在 1298 之后由他人占用，故新号从 1300 起）
