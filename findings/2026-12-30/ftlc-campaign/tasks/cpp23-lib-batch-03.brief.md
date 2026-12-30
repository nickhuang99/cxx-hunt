# WORKER BRIEF · FTLC C++23 库特性实测（batch 03）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md`（沙盒/命令/判据/验收模板全在里面）。
本批次测试 C++23 **库**特性（来源：cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/23.html` 的 library 表，raw 在 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/matrix/cpp23-lib-raw.tsv`；本次分 5 个 independent batch，共 103 条，本批 21 条）。
标准:**`-std=c++23 -O0`**（三方一律）。

## 待测 feature（本批次 21 条，逐行 feature<TAB>paper<TAB>libstdc++<TAB>libc++<TAB>MSVC）

```
<flat_set> (FTM)*	P1222R4	15		
ranges::find_last(), ranges::find_last_if(), and ranges::find_last_if_not() (FTM)*	P1223R5	13	19	19.36*
Freestanding Library: Easy <utility>, <ranges>, and <iterator>	P1642R11	13*		N/A
views::stride (FTM)*	P1899R3	13		19.34*
Compatibility between std::tuple and tuple-like objects (FTM)*	P2165R4	14	2.9 (partial)*	19.36* (partial)*19.37*
Rectifying constant iterators, sentinels, and ranges. views::as_const (FTM)*	P2278R4	13		19.35* (partial)*19.36*
Formatting Ranges (FTM)*	P2286R8		16	19.37*(partial)*19.39*(partial)*19.41*(partial)*19.42*
Improve default container formatting (FTM)*	P2585R1		16 (partial)*17	19.42*
Formatted output library <print> (FTM)*	P2093R14P2539R4	14	17 (partial)*18	19.37*
Formatting std::thread::id and std::stacktrace (FTM)*	P2693R1	14	17 (partial)*	19.38*
constexpr for integral overloads of std::to_chars() and std::from_chars() (FTM)*	P2291R3	13	16	19.34*
ranges::contains() and ranges::contains_subrange() (FTM)*	P2302R4	13	19	19.34*
Ranges fold algorithms (FTM)*	P2322R6	13		19.35*
views::cartesian_product (FTM)*	P2374R4P2540R1	13		19.37*
Adding move-only types support for comparison concepts (equality_comparable, totally_ordered, three_way_comparable) (FTM)*	P2404R3			19.36*
Ranges iterators as inputs to non-ranges algorithms (FTM)*	P2408R5			19.34*
constexpr std::bitset (FTM)*	P2417R2	13	16	19.34*
basic_string::substr() &&	P2438R2		16	19.34*
views::as_rvalue (FTM)*	P2446R2	13	16	19.34*
Standard Library Modules (FTM)*	P2465R3	15*	17 (partial)*	19.35*(partial)*19.36*
std::forward_like() (FTM)*	P2445R1	14	16	19.34*
```

## 每个 feature 必须做的 5 件事（缺一不算完成）
1. **读文档**：本地 cppreference 条目（`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/...`，按 feature 名找页，库特性多在 `cpp/header`、`cpp/utility`、`cpp/ranges`、`cpp/format` 等）+ ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`；写明「为什么引入」（一句话）。
2. **写测试**：至少 1 个**穿透性**用例（不是 hello world）：包含 feature 的典型用法 + 边界/反例。库特性注意 FTLC 的内嵌库镜像：std 头并不来自系统 libstdc++（FTLC 是 whole-program + 内嵌 13.5MB 库镜像）；它可能**声称支持但缺实现/缺宏**——要实测。
3. **三方实测**（`-std=c++23 -O0`，用 `tools/run3.sh <case.cpp>` 或等价命令）：
   - ftlc 0.5.5：`FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++23 -O0 case.cpp -o out`（沙盒内）
   - gcc 16.2.0：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++ -std=c++23 -O0 case.cpp -o out`
   - clang 23.1.7：`clang-23 -std=c++23 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 case.cpp -o out -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`
   记录：compile rc、run rc、stdout（md5 或全文 ≤200 字符）。ftlc 特征宏：`FTLC_NOCACHE=1 ftlc -std=c++23 -dM -E -x c++ /dev/null | grep __cpp_<name>`。
4. **判定四态之一**：`支持`（三方 rc 一致且输出一致）/ `拒绝`（三方都拒且用例确实非法）/ `ftlc-unsupported`（ftlc 明确说 does not support，例如 C++ modules 除 import std; 外不支持）/ `DIFF`（gcc=clang 但 ftlc 异 → **候选 bug**）。
   `DIFF` 必须给：最小复现文件、gcc/clang 期望输出、ftlc 实际输出首行、ISO 条文号或 cppreference 链接路径、GitHub issue 查重关键词与结果（`curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+<kw>"`，注意先查重再判 DIFF：若已有人报（查 issue 标题/正文）写 "known #NNN, no new issue"）。
   注意：FTLC 库是**内嵌镜像**，已知 #701（43 个 feature-test 宏未定义、15 个值旧）——FTM 宏值差异属 known #701，不重复报新 issue，但功能缺失若真影响编译/运行仍是 DIFF。
5. **落盘**：写到 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tasks/cpp23-lib-batch-03/<feature-slug>/`：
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
