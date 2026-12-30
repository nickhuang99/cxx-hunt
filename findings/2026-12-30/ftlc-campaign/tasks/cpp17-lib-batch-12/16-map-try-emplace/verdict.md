# 16-map-try-emplace — 支持

**Feature**: map::try_emplace (container/map/try emplace)
**Paper**: N4279

## 为什么引入（why）
N4279：map::try_emplace 命中时不构造 mapped_type；C++17 重载 (1)(2)(4)(5)。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/map/try_emplace.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（associative.reqmts / unord.req / container.adaptors）

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：Cnt 计数证明命中不构造（c2=0）；hint 重载；key 右值命中时 key 未被移动
边界/反例：neg1.cpp 三方全拒（见 result.txt）；neg1.cpp = 异构 key（P2363R5 C++26）在 C++17 应被拒（insert_or_assign/try_emplace 探针）

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 798b7ee52c8e |
| neg1.cpp | 1 | 1 | 1 | same md5 - |

**Verdict: 支持** — case.cpp 与 neg1.cpp 三方编译/运行/输出完全一致。
