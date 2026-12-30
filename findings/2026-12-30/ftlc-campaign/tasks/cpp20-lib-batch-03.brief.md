# WORKER BRIEF · FTLC C++20 库特性实测（batch 03）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md`（沙盒/命令/判据/验收模板全在里面）。
本批次测试 C++20 库特性（来源：cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/20.html`，raw 在 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/matrix/cpp20-lib-raw.tsv`；共 79 条，分 4 个 independent batch，本批 20 条）。
标准:**`-std=c++20 -O0`**（三方一律）。

## 待测 feature（本批次 20 条，逐行 feature<TAB>paper<TAB>gcc<TAB>clang<TAB>msvc）

```
feature	papers	libstdc++	libc++	msvc
DR17: std::variant and std::optional should propagate copy/move triviality	P0602R4	8.3	8	19.11*
DR17: A sane std::variant converting constructor	P0608R3	10	9	19.29 (16.10)**19.42**
std::function's move constructor should be noexcept	P0771R1	7.2	6	19.22*
The One Ranges Proposal (FTM)*	P0896R4	10	13 (partial)15*	19.29 (16.10)*
Heterogeneous lookup for unordered associative containers (FTM)*	P0919R3P1690R1	11	12	19.23* (P0919R3)19.25* (P1690R1)
<chrono> zero(), min(), and max() should be noexcept	P0972R0	9	8	19.14*
constexpr in std::pointer_traits (FTM)*	P1006R1	9	8	19.26*
std::assume_aligned() (FTM)*	P1007R3	9*11	15	19.28 (16.9)*
Smart pointer creation with default initialization (e.g. make_unique_for_overwrite) (FTM)*	P1020R1P1973R1	11*12*	16	19.28 (16.9)*
Misc constexpr bits (FTM)* (FTM)* (FTM)* (FTM)* (FTM)* (FTM)*	P1032R1	10	13	19.28 (16.8)*
Remove comparison operators of std::span	P1085R2	10	8	19.26*
Make stateful allocator propagation more consistent for operator+(basic_string)	P1165R1	10	15	19.26*
Consistent container erasure, e.g. std::erase(std::vector), or std::erase_if(std::map) (FTM)*	P1209R0P1115R3	9*10*	8*11*	19.25**19.27**
Standard library header units	P1502R1	11		19.29 (16.10)*
polymorphic_allocator<> as a vocabulary type (FTM)*	P0339R6	9	16	19.28 (16.9)*
std::execution::unseq (FTM)*	P1001R2	9	17	19.28 (16.8)*
std::lerp() and std::midpoint() (FTM)*	P0811R3	9	9	19.23* (partial)19.28 (16.8)*
Usability enhancements for std::span	P1024R3	10	9*14	19.26*
DR17: Make std::create_directory() intuitive	P1164R1	8.3	12	19.20*
std::ssize() and unsigned extent for std::span (FTM)*	P1227R2	10	9	19.25*
```

## 每个 feature 必须做的 5 件事（缺一不算完成）
1. **读文档**：本地 cppreference 条目（`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/...`，按 feature 名找页）+ ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`；写明「为什么引入」（一句话）。
2. **写测试**：至少 1 个**穿透性**用例（不是 hello world）：包含 feature 的典型用法 + 边界/反例。库特性注意 FTLC 的内嵌库镜像：std 头并不来自系统 libstdc++（FTLC 是 whole-program + 内嵌 13.5MB 库镜像）；它可能**声称支持但缺实现/缺宏**——要实测。
3. **三方实测**（`-std=c++20 -O0`，用 `tools/run3.sh <case.cpp>` 或等价命令）：
   - ftlc 0.5.5：`FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++20 -O0 case.cpp -o out`（沙盒内）
   - gcc 16.2.0：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++ -std=c++20 -O0 case.cpp -o out`
   - clang 23.1.7：`clang-23 -std=c++20 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 case.cpp -o out -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`
   记录：compile rc、run rc、stdout（md5 或全文 ≤200 字符）。ftlc 特征宏：`FTLC_NOCACHE=1 ftlc -std=c++20 -dM -E -x c++ /dev/null | grep __cpp_<name>`。
4. **判定四态之一**：`支持`（三方 rc 一致且输出一致）/ `拒绝`（三方都拒且用例确实非法）/ `ftlc-unsupported`（ftlc 明确说 does not support）/ `DIFF`（gcc=clang 但 ftlc 异 → **候选 bug**）。
   `DIFF` 必须给：最小复现文件、gcc/clang 期望输出、ftlc 实际输出首行、ISO 条文号或 cppreference 链接路径、GitHub issue 查重关键词与结果（`curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+<kw>"`，注意先查重再判 DIFF：若已有人报在标题/正文写 "known #NNN, no new issue"）。
   注意：FTLC 库是**内嵌镜像**，已知 #701（43 个 feature-test 宏未定义、15 个值旧）——FTM 宏值差异属 known #701，不重复报新 issue，但功能缺失若真影响编译/运行仍是 DIFF。
   **注意 C++20 已大量进入已报清单**：查重时也要在我们的 41 条 issue (#1211-#1263) 里查（`curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+author:nickhuang99+<kw>"`）；已报过的写 "already filed #NNNN"。
5. **落盘**：写到 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-03/<feature-slug>/`：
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
