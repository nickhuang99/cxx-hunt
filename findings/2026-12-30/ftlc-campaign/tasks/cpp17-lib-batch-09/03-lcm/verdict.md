# 03-lcm — DIFF（正例支持；负例 known #1046）

## 判定
**DIFF**（case.cpp 三方一致；probe_bool.cpp 最小复现 → known #1046，no new issue）

## feature / 为什么引入（why）
- feature: `std::lcm`（`<numeric>`）
- paper: P0295R0，ISO [numeric.ops.lcm]
- why: 与 gcd 同提案加入的 constexpr 最小公倍数；`M`/`N` 必须为整数类型且不得为 (cv) bool；
  `|m|`、`|n|` 或 lcm 不可表示时 UB。
- 文档: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/lcm.html`

## 用例（case.cpp）
`lcm(4,6)=12`、`lcm(0,5)=0`、`lcm(-4,6)=12`、`constexpr lcm(24,36)=72`、
类型 `lcm(4u,6)->unsigned`、`lcm(4,6L)->long`。
最小复现（DIFF）`probe_bool.cpp`：`std::lcm(true, true)`。

## 三方结果（-std=c++17 -O0）
case.cpp：gcc cc=0 run=0 md5 d95049c14cb1；clang 同；ftlc 同。
probe_bool.cpp：
| 编译器 | cc | 结果 |
|---|---|---|
| gcc 16.2.0 | 1 | static assertion failed: std::lcm arguments must not be bool |
| clang 23.1.7 | 1 | static assertion failed due to requirement 'bool(2) == 2' |
| ftlc 0.5.5 | 0 | run=0，输出 `1`（接受 ill-formed 程序） |

## 判定依据
[numeric.ops.lcm]/1 排除 bool；gcc=clang 拒，ftlc 收 → DIFF 候选 → 查重命中 **#1046**（open，
同 #1046 §1–2 同时点名 lcm）→ **known #1046, no new issue**（见 `dedup-search.txt` / `issue-draft.md`）。
