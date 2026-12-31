
## wave-3 seg 3/3 重跑说明（2026-12-31）
- 本 batch 原结果由前一次会话记录，其中 19/20 两条 gcc/clang 编译为超时（TIMEOUT），不合规。
- 本次在机器负载较低时重跑：三方口径统一 ftlc 0.5.9 official / gcc 16.2.0 / clang 22.1.8 (gcc16 libstdc++ 头)，20/20 支持，无超时。
- 20 条 case.cpp 沿用原内容（已语义复核），result.txt/cmd.txt/verdict.md/batch-result.tsv 为本次实测重写。
