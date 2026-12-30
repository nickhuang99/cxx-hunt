# issue-draft — known #1002 item 5: independent_bits_engine accepts w>digits

状态：**known #1002，不新开 issue**（HP 复核用）

## 最小复现
`probe_invalid_params.cpp`（本目录）—— 三方 -std=c++11 -O0，实测见 `result.txt` / `cmd.txt`。

## 结论
`std::independent_bits_engine<std::minstd_rand,33,unsigned>`（w=33 > numeric_limits<unsigned>::digits=32，违反 [rand.adapt.ibits]/5）gcc/clang 编译拒绝，ftlc 0.5.5 接受 rc=0。
与 open issue #1002 的 item 5 完全一致 → **不新开 issue**。
