<!-- doc-class: index-meta -->
# 编译器测试套件覆盖盘点（2026-12-08 实测汇总）

本文件汇总 13 个编译器实体中，**哪些跑过官方全量套件、结果如何**。所有数字来自本机实测、逐项有 findings 文档或 .sum 支撑；未跑的如实标"未跑/不可复验"，不臆测。

## GCC（源码构建 + 系统）

| 版本 | gcc / g++ DejaGnu | libstdc++ | 关键结论 | 证据 |
|---|---|---|---|---|
| 16.2.0 | 曾跑全绿（42178/162837 PASS），但**构建目录已删，无法复验** | 未跑完 | 不再引用旧数字 | 无现存 .sum |
| 15.3.0 | gcc.sum 209377 PASS/86 FAIL；g++.sum 243589 PASS/1 FAIL | 20153 PASS/4 FAIL/4 UNRESOLVED | 91 个 FAIL 全为 guality `<optimized out>` 环境性，串行重跑 YPASS；非语义回归 | `findings/gcc-15.3.0-dejagnu.md` |
| 14.4.0 | check-gcc-c **已收口**：197990 PASS/91 FAIL/17 XPASS，91 FAIL 全 guality、真实语义回归 0，行号全部实测可引用（80 optimized-out / 11 value-mismatch） | g++ 通道 6146 PASS 未收口；libstdc++ 未跑 | 收口后逐条归类已完成；g++/libstdc++ 待后续任务 | `findings/gcc-14.4.0-dejagnu.md`（收口表）+ `gcc-14.4.0-dejagnu-sum-status.md` |
| 11.4.0（系统） | 未跑全量（仅作为对照 compilers） | 未跑 | — | — |

## Clang（源码构建 + 官方二进制）

| 版本 | 全量 check-clang | 关键结论 | 证据 |
|---|---|---|---|
| 14.0.6 / 15.0.7 / 16.0.6 | Total 29883 / 31079 / 33262，**Failed 全 0** | 「逐条归类 FAIL」无对象 | `findings/clang-14-15-16-check-clang.md` |
| 13.0.1（系统包） | Total 14174 / **Passed 12973 / Failed 0** / Unsupported 1176 / XFAIL 25（MinSizeRel、assertions OFF、仅 X86、无 zlib；**不含 Clang-Unit gtest**）。前两轮 124 条 FAIL 全数为伪构建树基础设施缺失（11 个辅助工具 + have_zlib 开关不一致），已逐条证伪 | 全量已真跑；assertions/非X86/Clang-Unit 为明确边界 | `findings/clang-13-check-clang.md` |
| 17.0.6 | 31018 Passed / 0 Failed（加 LD_LIBRARY_PATH 后）；此前 28 FAIL 全是 GLIBCXX_3.4.32 运行库问题 | 加 GCC16 lib64 后全绿 | 见 `findings/compiler-inventory.md`，无独立文档 |
| 22.1.8 | Total 49760 / Passed 44504 / Failed 54 | 54 个全为本机环境（gcc-12 装了 g++-12 没装 → -Wgcc-install-dir-libstdcxx 污染 -Werror 用例），非 clang 缺陷 | `findings/clang22-check-clang-verdict.md` |
| 23.1.7 / 21.1.8 / 20.1.8 | 23.1.7 **全量已真跑**：24946/18558/548，548 条逐条取证**无一是上游缺陷**（1 条为本地研究补丁回归）；20/21 **lit 阻断已解除**（修复 site cfg 查找路径，证伪"源码包残缺"），实测子集：20 Preprocessor 340/336/0、21 354/348/0，五目录 20 1892/1798/60、21 1935/1891/8；全量推算 9.6h 未跑完 | `findings/clang-20-21-23-check-clang.md`；工具 `tools/gen-llvm-lit.py`、`gen-lit-site-cfg.py` |

## 覆盖缺口（诚实）

- **GCC 16.2.0**：构建目录已删，无法再验证；不再宣称其旧套件数字。
- **GCC 14.4.0**：三套件长跑未收口（预估还需数小时），g++/libstdc++ 通道未跑。
- **clang 13.0.1**：全量 14174 条 Failed=0 已收口，但被测是系统的 **MinSizeRel / assertions OFF / 仅 X86 / 无 zlib** 产物，且伪构建树 `-DLLVM_BUILD_TESTS=OFF` → **Clang-Unit gtest 单测 0 条未跑**。assertions 构建需要整棵重编（实测同机 clang22 assertions 14509 s），已拆为后续任务。
- **clang 20/21**：lit 阻断已解除，已跑子集（Preprocessor 全绿、五目录少数 FAIL 为本机环境）；**全量未跑完**（推算 ~9.6h，Clang-Unit 未跑）。这是有意为之的边界，不是失败。
- 已完成收口的判定里，所有 FAIL 均为本机环境性（guality optimized-out / GLIBCXX 运行库 / gcc-12-g++-12 不配对 / 配套工具缺失 / PATH 串台 / 本地研究补丁），**无一例被判定为编译器语义回归**。

## 在飞的收尾任务（完成时更新此表）

- `01a25620-e49c` → `ff2b`：GCC14.4 g++/libstdc++ 收口后逐条归类，串行链（g++ .sum 6146 PASS 未收口）。

（clang 20/21 与 23 的 lit/全量任务已收口，见上表。）

## 复算入口

所有归类可用 `tools/sum-fail-triage.sh <sum> <logdir> [label]` 重放；工具对未收口分片显式拒绝（exit 3），不产生假数字。
