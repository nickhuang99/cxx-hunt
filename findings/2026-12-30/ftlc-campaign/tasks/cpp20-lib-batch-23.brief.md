# WORKER BRIEF · FTLC C++23 成员/特性实测（cpp20-lib-batch-23）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md`（沙盒/命令/判据/验收模板全在里面）。
本批次测试 C++20 algorithm (C++20) 续（来源：本地 cppreference 镜像的 since-cxx20 成员表，过滤已测；清单 cpp20-lib-batch-23.features.txt）。
标准:**`-std=c++20 -O0`**（三方一律）。

## 待测 feature（本批次 20 条，逐行 feature<TAB>page<TAB>std）

```
feature	page	cxx std
ranges::partition_copy	algorithm/ranges/partition copy	C++20
ranges::stable_partition	algorithm/ranges/stable partition	C++20
ranges::partition_point	algorithm/ranges/partition point	C++20
ranges::stable_sort	algorithm/ranges/stable sort	C++20
ranges::partial_sort	algorithm/ranges/partial sort	C++20
ranges::partial_sort_copy	algorithm/ranges/partial sort copy	C++20
ranges::is_sorted	algorithm/ranges/is sorted	C++20
ranges::is_sorted_until	algorithm/ranges/is sorted until	C++20
ranges::nth_element	algorithm/ranges/nth element	C++20
ranges::lower_bound	algorithm/ranges/lower bound	C++20
ranges::upper_bound	algorithm/ranges/upper bound	C++20
ranges::equal_range	algorithm/ranges/equal range	C++20
ranges::binary_search	algorithm/ranges/binary search	C++20
ranges::includes	algorithm/ranges/includes	C++20
ranges::set_union	algorithm/ranges/set union	C++20
ranges::set_intersection	algorithm/ranges/set intersection	C++20
ranges::set_difference	algorithm/ranges/set difference	C++20
ranges::set_symmetric_difference	algorithm/ranges/set symmetric difference	C++20
ranges::merge	algorithm/ranges/merge	C++20
ranges::inplace_merge	algorithm/ranges/inplace merge	C++20
```

## 每个 feature 必须做的 5 件事（缺一不算完成）
1. **读文档**：本地 cppreference 条目（`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/...`，按 feature 名找页，库特性多在 `cpp/header`、`cpp/utility`、`cpp/ranges`、`cpp/format` 等）+ ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`；写明「为什么引入」（一句话）。
2. **写测试**：至少 1 个**穿透性**用例（不是 hello world）：包含 feature 的典型用法 + 边界/反例。库特性注意 FTLC 的内嵌库镜像：std 头并不来自系统 libstdc++（FTLC 是 whole-program + 内嵌 13.5MB 库镜像）；它可能**声称支持但缺实现/缺宏**——要实测。
3. **三方实测**（`-std=c++20 -O0`，用 `tools/run3.sh <case.cpp>` 或等价命令）：
   - ftlc 0.5.5：`FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++20 -O0 case.cpp -o out`（沙盒内）
   - gcc 16.2.0：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++ -std=c++20 -O0 case.cpp -o out`
   - clang 23.1.7：`clang-23 -std=c++20 -O0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/backward case.cpp -o out -L/mnt/sda1/gccdev/install/lib64 -lstdc++`
   记录：compile rc、run rc、stdout（md5 或全文 ≤200 字符）。ftlc 特征宏：`FTLC_NOCACHE=1 ftlc -std=c++20 -dM -E -x c++ /dev/null | grep __cpp_<name>`。
4. **判定四态之一**：`支持`（三方 rc 一致且输出一致）/ `拒绝`（三方都拒且用例确实非法）/ `ftlc-unsupported`（ftlc 明确说 does not support，例如 C++ modules 除 import std; 外不支持）/ `DIFF`（gcc=clang 但 ftlc 异 → **候选 bug**）。
   `DIFF` 必须给：最小复现文件、gcc/clang 期望输出、ftlc 实际输出首行、ISO 条文号或 cppreference 链接路径、GitHub issue 查重关键词与结果（`curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+<kw>"`，注意先查重再判 DIFF：若已有人报（查 issue 标题/正文）写 "known #NNN, no new issue"）。
   注意：FTLC 库是**内嵌镜像**，已知 #701（43 个 feature-test 宏未定义、15 个值旧）——FTM 宏值差异属 known #701，不重复报新 issue，但功能缺失若真影响编译/运行仍是 DIFF。
5. **落盘**：写到 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-23/<feature-slug>/`：
   - `case.cpp`、`cmd.txt`、`result.txt`（三方矩阵一行 + 输出）、`verdict.md`（判定+依据）；DIFF 者另加 `issue-draft.md`（HP 会复核后才提 issue）。
   - 批次汇总 `batch-result.tsv`：`feature_id<TAB>feature<TAB>paper<TAB>gcc_cc<TAB>clang_cc<TAB>ftlc_cc<TAB>run_same<TAB>verdict<TAB>note`

## 资源（本地，勿访问官网）
- cppreference：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`
- ISO：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 编译器：`/home/nick/work/cxx-hunt/tools/compilers.sh`；ftlc：`/mnt/sda2/clangdev/ftlc/bin/ftlc`
- 沙盒：`export FTLC_SANDBOX=$(mktemp -d /tmp/ftlc-worker-XXXXXX)`，全部中间文件放里面；禁写源码树与共享目录。

## 完成标准（HP 验收）
- 本批次所列 feature 每条一行 `batch-result.tsv`，行数 = 清单条数，无遗漏。
- 每条有 case.cpp + result.txt（或等价内容）；DIFF 每条有最小复现 + 查重记录。
- 不编数字：没跑完的 clearly 标 `not_run` 并写原因。
- 完成后把 `batch-result.tsv` 的绝对路径写进 task 的 deliverable。
