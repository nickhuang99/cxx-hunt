# issue-draft — known #1002 item 3: shuffle_order_engine accepts k=0

状态：**known #1002，不新开 issue**（HP 复核用）

## 最小复现
`probe_invalid_params.cpp`（本目录）—— 三方 -std=c++11 -O0，实测见 `result.txt` / `cmd.txt`。

## 结论
`std::shuffle_order_engine<std::minstd_rand,0>`（k=0 违反 [rand.adapt.shuf]/4 k>0）gcc/clang 编译拒绝，ftlc 0.5.5 接受 rc=0。
与 open issue #1002 的 item 3 完全一致 → **不新开 issue**。
