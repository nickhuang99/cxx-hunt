# issue-draft — known #1141: subtract_with_carry_engine accepts forbidden parameter relations

状态：**known #1141，不新开 issue**（HP 复核用）

## 最小复现
`min_repro_invalid_lags.cpp`（本目录）—— 三方 -std=c++11 -O0，实测见 `result.txt` / `cmd.txt`。

## 结论
`subtract_with_carry_engine<unsigned, 24, 10, 5>`（s=10 > r=5，违反 [rand.eng.sub]/5 0<s<r）gcc 16.2.0 / clang 23.1.7 编译拒绝，ftlc 0.5.5 -std=c++11 -O0 接受 rc=0。
与 open issue #1141（四类非法模板参数关系被接受）一致 → **不新开 issue**。
