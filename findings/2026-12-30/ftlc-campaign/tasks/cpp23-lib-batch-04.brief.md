# WORKER BRIEF · FTLC C++23 库特性实测（batch 04）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md`（沙盒/命令/判据/验收模板全在里面）。
本批次测试 C++23 **库**特性（来源：cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/23.html` 的 library 表，raw 在 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/matrix/cpp23-lib-raw.tsv`；本次分 5 个 independent batch，共 103 条，本批 20 条）。
标准:**`-std=c++23 -O0`**（三方一律）。

## 待测 feature（本批次 20 条，逐行 feature<TAB>paper<TAB>libstdc++<TAB>libc++<TAB>MSVC）

```
Support exclusive mode for std::fstream (FTM)*	P2467R1	12	18	19.36*
views::repeat (FTM)*	P2474R2	13	17	19.36*
Relaxing range adaptors to allow for move-only types (FTM)*	P2494R2	14	17	19.34*
std::basic_string_view range constructor should be explicit	P2499R0	12.2	16	19.34*
std::generator: synchronous coroutine generator for ranges (FTM)*	P2502R2P2787R0	14		19.43*
Add a conditional noexcept specification to std::apply	P2517R1	10	18	19.34*
Explicit lifetime management (std::start_lifetime_as) (FTM)*	P2590R2P2679R2			
Clarify handling of encodings in localized formatting of chrono types (FTM)*	P2419R2	15*		19.34**
std::move_iterator should not always be input_iterator (FTM)*	P2520R0	12.3*	17*	19.34**
Deduction guides update for explicit object parameter call operators	LWG3617	14		19.34*
Deduction guides update for static operator()	P1169R4	13	16	19.39*
Standard names and library support for extended floating-point types	P1467R9	13		19.37**
Monadic operations for std::expected (FTM)*	P2505R5	13	17	19.36*
views::enumerate (FTM)*	P2164R9	13		19.37*
std::is_implicit_lifetime (FTM)*	P2674R1		20	
std::common_reference_t of std::reference_wrapper should be a reference type (FTM)* (FTM)*	P2655R3			19.37*
Disallowing user specialization of std::allocator_traits	P2652R2		19	19.37*
Deprecating std::numeric_limits::has_denorm	P2614R2		18	19.37*
Making Multi-Param Constructors Of views explicit	P2711R1		17 (partial)*	19.36**
DR20: Relaxing Ranges Just A Smidge (FTM)*	P2609R3	15	20	19.37*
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
5. **落盘**：写到 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tasks/cpp23-lib-batch-04/<feature-slug>/`：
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
