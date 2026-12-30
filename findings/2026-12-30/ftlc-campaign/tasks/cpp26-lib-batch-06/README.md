# cpp26-lib-batch-06 — C++26 thread/stop_token/rcu/hazard_pointer (20 features)

- 判定分布：支持 3（08, 19, 20）/ 拒绝 16（01-07, 10-18）/ DIFF 1（09-stoppable-callback-for）/ ftlc-unsupported 0
- `batch-result.tsv`：20 行 × 9 列（feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note），无表头（与 batch-01..05 一致）
- 每 feature 目录：case.cpp / cmd.txt / result.txt / verdict.md；DIFF（09）另有 min/{repro.cpp,repro_stop_callback.cpp} + dedup-search.txt + issue-draft.md + probe_is_convertible.cpp + probe_ss_known410.cpp
- 三方命令见各 cmd.txt；全部编译在 tmp 沙盒内，-std=c++26 -O0，ftlc 带 FTLC_NOCACHE=1
- FTM：gcc16 与 ftlc 都只有 __cpp_lib_execution=201902L、__cpp_lib_jthread=201911L；无 __cpp_lib_senders / __cpp_lib_rcu / __cpp_lib_hazard_pointer（#701 家族，不另报）
- 说明：本批大部分（16/20）是三方都未实现的 C++26 名称（libstdc++16 / libstdc++11 / ftlc prelude 均缺），按「拒绝（三方一致）」记；
  - 09 是唯一 ftlc 单方分叉：带 capture-default 的零捕获 lambda `[&]{}` 被 ftlc 误判为 captureless → 到函数指针的隐式转换 + std::stop_callback<void(*)()> 接受非法构造（gcc=clang 拒）。新 issue 候选（查重无命中）。
  - 08/19/20 是 exposition-only 概念，用逐字复写 + 模型观测三方一致 → 支持。
