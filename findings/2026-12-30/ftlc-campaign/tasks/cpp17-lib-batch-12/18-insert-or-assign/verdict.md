# 18-insert-or-assign — DIFF

**Feature**: insert_or_assign (container/map/insert or assign)
**Paper**: N4279

## 为什么引入（why）
insert_or_assign（map，页第 2 行）：插入/覆盖语义、hint 重载、mapped_type 无需默认构造。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/insert_or_assign.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：插入/覆盖语义 + hint 重载 + 无默认构造 mapped_type + 覆盖后节点地址不变
边界/反例：neg1.cpp 三方全拒（见 result.txt）；neg1.cpp = mapped_type 为 const int，insert_or_assign 赋写不可赋值成员应 ill-formed

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 245f6a01de6b |
| neg1.cpp | 1 | 1 | 0 | same md5 - |
| repro_min.cpp | 1 | 1 | 0 | same md5 - |

**Verdict: DIFF** — case 三方一致；neg1/repro_min（map<int,const int>::insert_or_assign 赋写到 const mapped_type）gcc/clang 拒（1/1）、ftlc 接受（0 并 run=1）→ const 成员赋值未诊断

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / dedup-search.txt / issue-draft.md。
