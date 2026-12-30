# cpp23-lib-batch-13 — FTLC C++23 container 成员 20 条三方实测

环境：ftlc 0.5.5 (x64-linux, src HEAD 04df8fc49ed8) / g++ (GCC) 16.2.0 / clang 23.1.7（libstdc++ 16.2.0 头）/ Linux 5.15.0-185-generic
口径：三方 -std=c++23 -O0；ftlc 带 FTLC_NOCACHE=1；中间文件全在 mktemp -d /tmp/ftlc-worker-XXXXXX 沙盒（HOME/TMPDIR 重定向）；未写源码树/共享目录。

汇总：`batch-result.tsv`（20 行 9 列，无表头：feature_id / feature / paper / gcc_cc / clang_cc / ftlc_cc / run_same / verdict / note）。
每 slug 目录：case.cpp（穿透用例）、cmd.txt（复现命令）、result.txt（矩阵 + 输出 md5）、verdict.md（判定与依据）；
DIFF 另含 repro_min.cpp + issue-draft.md + dedup-search.txt。

结果：17 支持 + 3 DIFF（03-span = known #650；08/10 queue formatter = 同一根因，1 条候选新 issue）：
- 03-span — `std::span<int>::const_iterator` 为 `const int*` 而非 `std::const_iterator<iterator>`（ftlc format.hpp:1028/1030）
  → **KNOWN #650**（open，同 repro，不重复提）。cbegin/cend/crbegin/crend 本身工作。
- 08-queue-formatter — 缺 `std::formatter<std::queue/std::stack/std::priority_queue>` 适配器特化 →
  `std::format("{}", queue)` 编不过（`incomplete type std::tuple_size<std::queue<int,std::deque<int>>>`）→ 新 issue 草稿。
- 10-std-formatter-queue — `std::formattable<std::queue<int>, char>` 为 false（gcc/clang true）→ 与 08 同根因，并入 08。

FTM（`-dM -E` 实测）：`__cpp_lib_containers_ranges`、`__cpp_lib_format_ranges`、`__cpp_lib_mdspan` 在 ftlc 均未定义（gcc/clang = 202202L/202207L/202207L）→ known #701，不重复报。
