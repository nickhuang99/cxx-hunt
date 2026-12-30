# 10-multimap-operator-cmp — DIFF

**Feature**: operator!=operatoroperator>operatoroperator>=  (container/multimap/operator cmp)
**Paper**: P1614R2 ([container.ops], <=> C++20)

## 为什么引入（why）
C++17 关系运算符集合（== != < > <= >=，[container.ops]）；operator<=> 是 C++20 P1614R2，且 <=> 记号本身也是 C++20。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/multimap/operator_cmp.html ; ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + 反例/探针）
case.cpp 三方 cc=0/run=0 同 md5 fb0c78763382（C++17 的 6 个关系运算符）。

反例/越界探针：
- probe_spaceship.cpp：`auto d = (m1 <=> m2)`（multimap::operator<=>，C++20 P1614R2）在 -std=c++17 下 gcc/clang 拒（1/1），ftlc 接受（0，run=0，输出 1 → d<0）。
- repro_min.cpp：`int a=1,b=2; auto c = a <=> b;` —— 纯语言层，<=> 记号是 C++20 ([lex.operators])，gcc/clang 在 -std=c++17 下语法级拒绝（1/1），ftlc 接受（cc=0，run=255 因 return (int)c = -1）→ 版本门/记号门缺失，新候选，见 dedup-search.txt / issue-draft.md。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 fb0c78763382 |
| probe_spaceship.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致 (md5 fb0c78763382)；probe_spaceship/repro_min（-std=c++17 下接受 C++20 的 <=> 记号/运算符：int a<=>b 与 multimap m1<=>m2）gcc/clang 拒(1/1)、ftlc 接受(0 并运行) → 新候选（查重 0），与 #1581（库比较运算符）/ #1404（queue::operator<=> 缺失）不同面

原始三方矩阵（compile rc / run rc / stdout / md5）见 result.txt；命令见 cmd.txt；失败时 stderr 首行见 result.txt。
