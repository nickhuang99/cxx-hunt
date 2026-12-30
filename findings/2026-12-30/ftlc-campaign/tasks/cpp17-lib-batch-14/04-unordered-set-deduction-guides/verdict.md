# 04-unordered-set-deduction-guides — DIFF

**Feature**: Deduction guides  (container/unordered set/deduction guides)
**Paper**: P0433R2 (+P1206R7 leak)

## 为什么引入（why）
P0433R2：unordered_set 的迭代器对 / initializer_list 推导指南（C++17 范围 (1)-(6)）；from_range 指南是 C++23。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_set/deduction_guides.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 18c4d5b21b22。

反例/越界探针：
- probe_from_range.cpp / repro_min.cpp：`std::unordered_set s(std::from_range, v)` 在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=2）→ 已知 #1413（同族；issue 已列 unordered_*）。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 18c4d5b21b22 |
| probe_from_range.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 18c4d5b21b22)；probe_from_range/repro_min（C++23 P1206R7 from_range 指南）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → known #1413（同族）

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
