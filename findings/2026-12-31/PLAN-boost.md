# PLAN-boost.md — Boost 官方测试例编译战线（FTLC 0.5.9 x64）

## 1. 取料（已实测）
- Boost 1.88.0 官方 release tar：`http://archives.boost.io/release/1.88.0/source/boost_1_88_0.tar.bz2` → 200，**143,894,119 B**，sha256 `46d9d2c06637b219270877c9e16155cbd015b6dc84349af064c088e9b5b12f7b`。
- 解开：`libs/` **157** 个库；`libs/*/test/*.cpp` 共 **13,249** 个测试源（另 doc 里的 compile-fail 案例未计）。本机 /usr/include/boost 是 1.74 头（旧，仅作参考，主战场用 1.88 源树 `-I boost_1_88_0`）。

## 2. 库优先级（header-only 大库先行，避免 b2/link 依赖）
1. `type_traits`（编译期、依赖少）
2. `mp11`
3. `mpl` / `preprocessor`
4. `variant2` / `optional` / `expected`
5. `outcome`
6. `hana`
7. `fusion`
8. `spirit`（大，后置）
9. `beast`（头依赖多，后置）

## 3. 统计口径（每条测试记一行 tsv）
- 命令：`ftlc -std=c++23 -O0 -I<boost 1.88 根> -c <test.cpp> -o /tmp/x.o`（FTLC_NOCACHE=1，LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）；对照 `g++ 16.2.0 -std=c++23 -O0` 同 flags（`-isystem` libstdc++ 16.2.0，-I 同 boost 根）。
- 判定列：ftlc_rc / gcc_rc / 归因 ∈ {ftlc-bug, missing-std, boost-ext, b2-macro, needs-link, other}。
- **只跑单测 .cpp 文件、不套 b2/CMake**；需要 b2 宏/多文件共享的测试标 `b2-macro`/`needs-link` 不计入 bug。
- 命中候选（ftlc rc=0 但 gcc rc≠0，或 ftlc rc≠0 但 gcc rc=0）→ 二次人工最小化（≤40 行）→ godbolt 短链 → issue（含 Dedup 节 + comment）。

## 4. 日配额（与 0.5.9 RETEST / kernel 战线并行切分）
- 首轮（今天）：5 个库（type_traits / mp11 / mpl / variant2 / optional / outcome 中取 5）全量 test .cpp；报总数/通过/失败/归因。
- 之后每日 ≥2 库；每 2 小时向 PM 回执数字。

## 5. 报告
- `findings/2026-12-31/ftlc-boost-battlefield.md`（逐库统计 + 命中清单 + issue 编号）。
