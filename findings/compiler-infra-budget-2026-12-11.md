<!-- doc-class: historical -->
# 编译器基础设施补全：磁盘/时间预算表（2026-12-11，回应操作员直令）

> 操作员直令：从源码编译 + 跑通完整 testsuite，给已有 bug 结论建立可信度基线；**先给预算表，不要盲目开干**。
> 本表所有数字来自本机实测命令，附原文。核心结论：**主持人清单严重低估了覆盖度**——源码构建版大多已跑过全量 testsuite，真缺口只有 clang 20/21 官方二进制与系统 g++-11。

## 0. 实测机器条件（命令原文）

```
$ df -h / /mnt/sda1 /mnt/sda2
/dev/nvme0n1p5  183G  44G  130G  26% /
/dev/sda1       237G  134G  92G   60% /mnt/sda1
/dev/sda2       326G  30G   280G  10% /mnt/sda2
$ nproc → 8
$ free -h → total 14Gi, available 13Gi
```

**比主持人转述更宽松**：主持人只报 sda1 剩 92G，实际根分区还有 130G、sda2 有 280G。llvm 构建放 sda2（280G 可用）可容纳多个版本；sda1 的 92G 只够 1-2 个版本。

## 1. 家底盘点（实测，纠正清单）

```
$ ls -d /mnt/sda1/gccdev/clangdev/install/*/
clang-13, clang-14.0.6, clang-15.0.7, clang-16.0.6, clang-17.0.6,
clang-20.1.8-bin, clang-21.1.8-bin, clang-22.1.8-bin,
clang-23.1.7, clang-23.1.7-bin
$ ls -d /mnt/sda1/gccdev/clangdev/src/*/
llvm-project-14.0.6.src, -15.0.7.src, -16.0.6.src, -17.0.6.src,
llvm-project-23.1.7.src, llvm-toolchain-13_13.0.1
$ ls -lh /mnt/sda1/gccdev/clangdev/dl/
LLVM-20.1.8/21.1.8/22.1.8/23.1.7-Linux-X64.tar.xz 各 1.9G（官方二进制）
llvm-project-23.1.7.src.tar.xz 171M
（无 llvm-project-20/21/22 源码包）
```

`findings/compiler-testsuite-coverage.md` 记录的**已有 testsuite 基线**（全部本机实测、有 .sum/findings 支撑）：

| 编译器实体 | 来源 | 源码树 | 全量 testsuite | 结论 |
|---|---|---|---|---|
| clang 13.0.1 | 系统包 + 自构建 | 有 | **已跑**：系统包 14174 Failed0；自构建 assertions ON 28349 Failed0（含 Clang-Unit 14175） | 有基线 |
| clang 14.0.6 | 源码构建 | 有 | **已跑** Total 29883 Failed 0 | 有基线 |
| clang 15.0.7 | 源码构建 | 有 | **已跑** Total 31079 Failed 0 | 有基线 |
| clang 16.0.6 | 源码构建 | 有 | **已跑** Total 33262 Failed 0 | 有基线 |
| clang 17.0.6 | 源码构建 | 有 | **已跑** 31018 Passed/0 Failed（加 GCC16 lib64 后） | 有基线 |
| clang 22.1.8 | 源码构建(assertions) | 有 | **已跑** Total 49760/54 Failed（54 全环境性，已逐条归类） | 有基线 |
| clang 23.1.7 | 源码构建(assertions) | 有 | **已跑** 24946/18558 Passed/548 Failed（548 逐条取证无上游缺陷） | 有基线 |
| clang 20.1.8 | **官方二进制** | **无** | 子集 lit（Preprocessor 340/336/0；五目录 1892/1798/60），全量推算 9.6h 未跑 | **真缺口** |
| clang 21.1.8 | **官方二进制** | **无** | 子集 lit（354/348/0；五目录 1935/1891/8），全量未跑 | **真缺口** |
| clang 22.1.8（官方二进制那一份） | 官方二进制 | 无 | 未单独跑（同版本源码构建版已跑，行为可互证，但二进制本身无基线） | 部分缺口 |
| clang 23.1.7（官方二进制那一份） | 官方二进制 | 无 | 未单独跑（同版本源码构建版已跑） | 部分缺口 |
| gcc 16.2.0 | 源码构建 | 有 | **已完整收口**：gcc 224167/89、g++ 268159/1、libstdc++ 19575/0，语义回归 0 | 有基线 |
| gcc 15.3.0 | 源码构建 | 有 | **已跑**：gcc 209377/86、g++ 243589/1、libstdc++ 20153/4 | 有基线 |
| gcc 14.4.0 | 源码构建 | 有 | **已收口** gcc 197990/91、g++ 259420、libstdc++ 19562（详见 coverage） | 有基线 |
| gcc 11.4.0 | 系统自带 | 无（系统包） | 未跑全量 | 低优先级（不是自构建） |

## 2. 预算表（每个要补的版本一行）

构建磁盘/时间按本机已实测的同源版本外推：clang 源码构建 install 0.9-2.8G、build 目录 20-40G、源码树解包 ~2-3G（llvm-project-23.1.7.src 171M 压缩包解包约 2.5G）；check-clang 全量本机实测耗时：14/15/16 各轮 ~4-6h，22.1.8 全量 49760 条，23.1.7 全量 24946 条（git 历史记录 clang-17 全量 38min 是有缓存/子集，冷构建后首次通常数小时）。

| 版本 | 源码是否已有 | 源码 URL | 构建磁盘 | 构建时间 | testsuite 磁盘 | testsuite 时间 | 本机今天能否跑完 |
|---|---|---|---|---|---|---|---|
| clang 20.1.8 | 无（仅官方二进制 tar） | `https://github.com/llvm/llvm-project/releases/download/llvmorg-20.1.8/llvm-project-20.1.8.src.tar.xz`（HEAD HTTP 200, 147242952 B 实测） | ~35G (build+install+src) | ~3-5h (8核) | ~5-10G (lit 临时) | check-clang 全量 ~4-8h（推算，官方二进制子集 9.6h 是含所有 target 的保守值） | **部分**：今天可完成源码构建 + 启动 check-clang，全量需跨夜 |
| clang 21.1.8 | 无 | `.../llvmorg-21.1.8/llvm-project-21.1.8.src.tar.xz`（HTTP 200, 158958576 B） | ~35G | ~3-5h | ~5-10G | ~4-8h | 同上，排在 20 之后（串行，防 OOM） |
| clang 22.1.8（源码版补基线） | 有源码树 | 已解包 | 已构建(install 2.6G) | 已构建 | 已跑 | 已跑（49760/54） | **已完成**，无需重编 |
| clang 23.1.7（源码版补基线） | 有源码树 | 已解包 | 已构建 | 已构建 | 已跑 | 已跑（24946/548） | **已完成** |
| gcc 16.2.0 | 有 | 已解包 | 已构建 | 已构建 | 已跑 | 已跑（三套件收口） | **已完成** |
| gcc 11.4.0（系统） | 无（系统包） | Ubuntu 22.04 源包 | — | — | — | — | **不建议**：系统包不是自构建，跑它的 testsuite 不解决"验证自己构建"的问题；如需基线应从源码编 11.4.0（额外 ~2h+下载） |

**磁盘总账**：sda2 有 280G 可用，放两个 llvm 源码构建（各 ~35G）+ testsuite（各 ~10G）共 ~90G，绰绰有余；sda1 的 92G 保留给现有 install。所以**不需要操作员提供更大磁盘**——用 sda2 即可。

**时间总账**：clang-20 源码构建 ~3-5h + check-clang ~4-8h = 单版 7-13h；clang-21 再来一轮。今天（操作员要求先交表）不可能两个都跑完，需跨夜或任务化后台跑。

## 3. 结论与优先级（给操作员决策）

1. **已经满足操作员"bootstrap 逻辑"的版本**：clang 13/14/15/16/17/22/23（源码构建+全量 testsuite）+ gcc 14.4/15.3/16.2（源码构建+全量 testsuite）——共 10 个，都有可信基线。
2. **真缺口**：clang-20/21 官方二进制从未跑全量 testsuite，且无源码树——这正是"二进制下载的危险性"所在。按操作员要求从源码补：
   - **今天先做 clang-20.1.8**：下载源码 → cmake (`Release`, `LLVM_ENABLE_PROJECTS=clang;lld;compiler-rt`, `LLVM_TARGETS_TO_BUILD=X86`) → `ninja -j4`（14G 内存不能 -j8 满开）→ `ninja check-clang` → 装到 `/mnt/sda1/gccdev/clangdev/install/clang-20.1.8-src/`。
   - 结果出来后再决定 clang-21 是否同法（串行，防 OOM）。
3. **系统 g++-11**：低优先级，它不是自构建，跑它的 testsuite 不解决核心问题。若操作员坚持要基线，从源码编一个 11.4.0 单独做。
4. **不需要操作员提供资源**：sda2 280G + 8 核够用；只是时间要跨夜，我会用 systemd-run --user scope（Rule 24 正解）+ job 守候，不空转轮询。

## 4. 第 3 步预告（testsuite 状态纳入矩阵口径）

补交完成后，在 `findings/compiler-testsuite-coverage.md` 已有表格（它就是"每个编译器 testsuite 通过状态"的独立文档）里更新 clang-20/21 行，并在 study 交付加一列 `testsuite_status`（值：`full-pass` / `subset-only` / `not-run`），使 examples.tsv 里每个 FAIL 一眼可判断是"编译器已知问题"还是"我抽错"。此步待 clang-20 结果出来后做，不提前编数字。

## Not Done（诚实）

- 本表只是预算，尚未从源码编译任何新版本、尚未跑新的 testsuite——按操作员"先给计划"的要求，等操作员/主持人确认优先级后再动手。
- 构建/测试时间为同版本实测外推，非 clang-20/21 的实际测量值；真正耗时以跑完为准。
- clang-22/23 的官方二进制那份未单独跑 testsuite（同版本源码构建版已跑，行为可互证）——若操作员要求"每一份二进制都要自己跑"，需追加。
