# 07-unordered-map-insert-or-assign — DIFF

**Feature**: unordered_map::insert_or_assign  (container/unordered map/insert or assign)
**Paper**: N4279

## 为什么引入（why）
N4279 insert_or_assign：不要求 mapped_type 默认构造，键存在则赋值（要求 mapped_type 可由参数赋值，[unord.map.modifiers]）。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/unordered_map/insert_or_assign.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 dac28de67c3b。

反例/越界探针：
- neg1.cpp / repro_min.cpp：`std::unordered_map<int, const int> m{{1,1}}; m.insert_or_assign(1, 5);` 在 -std=c++17 下 gcc/clang 拒（1/1，mapped_type 不可赋值 [unord.map.modifiers]），ftlc 接受（0，run=1）→ known #1416（map::insert_or_assign 接受 const mapped_type，同一缺陷的 unordered_map 实例）。
- probe_het_key.cpp：异构 key 重载（C++26）三方全拒（1/1/1），符合 c++17。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 dac28de67c3b |
| neg1.cpp | 1 | 1 | 0 | DIFF |
| probe_het_key.cpp | 1 | 1 | 1 | same(拒) |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 dac28de67c3b)；neg1/repro_min（unordered_map<int, const int>::insert_or_assign 赋写到 const mapped_type）gcc/clang 拒(1/1)、ftlc 接受(0 并 run=1) → known #1416（map 版，unordered_map 同缺陷实例）

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
