# 15-map-insert-or-assign — 支持

**Feature**: map::insert_or_assign (container/map/insert or assign)
**Paper**: N4279

## 为什么引入（why）
N4279：map::insert_or_assign 的 (1)(2)(4)(5) C++17 重载（返回 pair<iterator,bool> / iterator）；C++26 异构 (3)(6) 不在 C++17。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/insert_or_assign.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：(1) 插入 true/(1) 覆盖 false/(4)(5) hint 重载、key 左值/右值重载、move-only mapped
边界/反例：neg1.cpp 三方全拒（见 result.txt）；neg1.cpp = 异构 key（P2363R5 C++26）在 C++17 应被拒（insert_or_assign/try_emplace 探针）

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 5d9cf8032c3f |
| neg1.cpp | 1 | 1 | 1 | same md5 - |

**Verdict: 支持** — case.cpp 与 neg1.cpp 三方编译/运行/输出完全一致。
注：insert_or_assign/try_emplace 的异构 key 重载是 C++26（P2363R5，known #1344），C++17 下三方一致拒绝（neg1），非 DIFF。
