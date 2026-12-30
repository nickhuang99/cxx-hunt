# issue-draft — known #1002 item 4: discard_block_engine accepts r>p

状态：**known #1002，不新开 issue**（HP 复核用）

## 最小复现
`probe_invalid_params.cpp`（本目录）—— 三方 -std=c++11 -O0，实测见 `result.txt` / `cmd.txt`。

## 结论
`std::discard_block_engine<std::minstd_rand,2,3>`（r=3 > p=2，违反 [rand.adapt.disc]/4 0<r<=p）gcc 16.2.0 / clang 23.1.7 编译拒绝（static_assert），ftlc 0.5.5 -std=c++11 -O0 接受并运行 rc=0。
与 open issue #1002 的 item 4 完全一致（该 issue 在 0.5.5 复测仍复现）→ **不新开 issue**。
