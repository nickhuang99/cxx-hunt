# WORKER BRIEF · FTLC C++26 库特性实测（batch 02）

你是 FTLC 攻坚团队 worker。HP 是 FTLC PM。**开工前必读** `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/SANDBOX.md`（沙盒/命令/判据/验收模板全在里面）。
本批次测试 C++26 库特性（来源：cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/compiler_support/26.html`，raw 在 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/matrix/cpp26-lib-raw.tsv`；共 82 条，分 4 个 independent batch，本批 21 条）。
标准:**`-std=c++26 -O0`**（三方一律）。

## 待测 feature（本批次 21 条，逐行 feature<TAB>paper<TAB>gcc<TAB>clang<TAB>msvc）

```
feature	papers	libstdc++	libc++	msvc
std::copyable_function (FTM)*	P2548R6			
std::bind_front, std::bind_back, and std::not_fn to NTTP callables (FTM)* (FTM)* (FTM)*	P2714R1			
std::submdspan() (FTM)*	P2630R4P3355R1			
Freestanding Language: Optional ::operator new	P2013R5			N/A
Freestanding std::char_traits, std::errc and facilities in: <charconv>, <cstdlib>, <cstring>, <cwchar> (FTM)* (FTM)* (FTM)* (FTM)* (FTM)* (FTM)*	P2338R4			N/A
More freestanding facilities (FTM)* (FTM)* (FTM)* (FTM)* (FTM)* (FTM)* (FTM)* (FTM)*	P2198R7			N/A
Saturation Arithmetic (FTM)*	P0543R3	14	18	
<debugging>: Debugging support (FTM)*	P2546R5P2810R4			
<linalg>: A free function linear algebra interface based on the BLAS (FTM)*	P1673R13P3050R2P3222R0			
Making assert() macro user friendly	P2264R7			
Runtime format strings (FTM)*	P2918R2	14	18	
std::span over an initializer list (FTM)*	P2447R6		18	
std::span::at() (FTM)*	P2821R5	14	18	
Added tuple protocol to std::complex (FTM)*	P2819R2		19	
A new specification for std::generate_canonical	P0952R2			19.42*
Removing deprecated typedef std::allocator::is_always_equal	P2868R3	15	18	
Removing function overload of std::basic_string::reserve() that takes no argument	P2870R3		18	
Removing deprecated Unicode conversion facets (<codecvt>)	P2871R3		18	
Freestanding: removing std::strtok (FTM)*	P2937R0	14		19.40*
Freestanding Library: Partial Classes (FTM)* (FTM)* (FTM)* (FTM)* (FTM)*	P2407R5	14		19.42*
Freestanding Library: std::inout, std::expected, std::span (FTM)* (FTM)* (FTM)* (FTM)*	P2833R2	14		19.42*
```

## 每个 feature 必须做的 5 件事（缺一不算完成）
1. **读文档**：本地 cppreference 条目（`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/...`，按 feature 名找页）+ ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`；写明「为什么引入」（一句话）。
2. **写测试**：至少 1 个**穿透性**用例（不是 hello world）：包含 feature 的典型用法 + 边界/反例。库特性注意 FTLC 的内嵌库镜像：std 头并不来自系统 libstdc++（FTLC 是 whole-program + 内嵌 13.5MB 库镜像）——它可能**声称支持但缺实现/缺宏**，要实测。
3. **三方实测**（`-std=c++26 -O0`，用 `tools/run3.sh <case.cpp>` 或等价命令）：
   - ftlc 0.5.5：`FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++26 -O0 case.cpp -o out`（沙盒内）
   - gcc 16.2.0：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++ -std=c++26 -O0 case.cpp -o out`
   - clang 23.1.7：`clang-23 -std=c++26 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 case.cpp -o out -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`
   记录：compile rc、run rc、stdout（md5 或全文 ≤200 字符）。ftlc 特征宏：`FTLC_NOCACHE=1 ftlc -std=c++26 -dM -E -x c++ /dev/null | grep __cpp_<name>`。
4. **判定四态之一**：`支持`（三方 rc 一致且输出一致）/ `拒绝`（三方都拒且用例确实非法）/ `ftlc-unsupported`（ftlc 明确说 does not support）/ `DIFF`（gcc=clang 但 ftlc 异 → **候选 bug**）。
   `DIFF` 必须给：最小复现文件、gcc/clang 期望输出、ftlc 实际输出首行、ISO 条文号或 cppreference 链接路径、GitHub issue 查重关键词与结果（`curl -s "https://api.github.com/search/issues?q=repo:rysana-os/ftlc+<kw>"`；若被限流，至少用 `https://api.github.com/search/issues?q=repo:rysana-os/ftlc+author:nickhuang99+<kw>` 查我们自己已报的）。已有人报写 "known #NNN, no new issue"；我们已报 (41 条 #1211-#1263) 写 "already filed #NNNN"。
   注意：FTLC 库是**内嵌镜像**，已知 #701（43 个 feature-test 宏未定义、15 个值旧）——FTM 宏值差异属 known #701，不重复报新 issue，但功能缺失若真影响编译/运行仍是 DIFF。
5. **落盘**：写到 `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/tasks/cpp26-lib-batch-02/<feature-slug>/`：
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
