<!-- doc-class: historical -->
# Eelis cxxdraft-htmlgen 在 HP 本机完整重建 C++ 草案 HTML（2026-12-17 实测）

## 结论（一句话）

**能补，而且 HP 本机（14 GB / 8 核）足够，不需要操作员所说的大内存云端 VM。**
用 Eelis/cxxdraft-htmlgen（master，含 `\providecommand` 支持）对 cplusplus/draft
tip `af509a31ea`（2026-12-16）跑完整生成：**墙钟 1 分 19 秒，峰值 RSS 1.8 GB**，
产出 4262 个文件（4256 html + 6 css/png），236 MB，`index.html` 写 `Generated on 2026-12-16`。

## 三条选路的评估（PM 问题 3 的三点）

| 路线 | 可行性（实测） | 代价 |
|---|---|---|
| A. 自己跑 Eelis htmlgen 全量重生成 | 已跑通，见下 | 1m19s / 1.8GB RSS + 一次性环境搭建（~10 min 手工） |
| B. 逐 commit `git show` 改 .tex，再局部改 eel.is HTML | 不可行地易碎：42 commit、13 个 Motion 牵涉多节，还要同时改 TOC/索引/交叉引用/diff.* 页 | 人工改 3527 个 HTML 中的大量文件，必与上游不一致 |
| C. 等 eel.is 重生成 | 阻塞于上游，无时间表（eel.is 现仍 `Generated on 2026-12-02`） | 0 |

**建议选 A。** 它已经产出了完整、自洽、内部交叉引用一致的整站（含
`full.html` 47 MB / `fulltoc.html` / `generalindex.html` 等 735 个 eel.is 12-02
树里没有的页），不是"局部补丁"，所以没有 B 的边界问题。

## 实测数字（全部为本轮 HP 本机实测）

- clone：`git clone --depth 1 https://github.com/cplusplus/draft.git /mnt/sda2/draft-src/draft`
  → 430 s，382 MB，**246 个文件**，tip `af509a31ea7983c206be88a9f7ed80e47e36c0e6`（2026-12-16 17:08:19 +0100）
  （PM 说 depth-1 只拿到 4.0K 的那次是没 clone 完；`ls source/*.tex | wc -l` 实测 >0，`algorithms.tex` 等齐全）
- 生成器：`Eelis/cxxdraft-htmlgen` master tarball（2026-12-11 tip `5bc596da8a`），
  用 HP 自带 GHC 8.8.4 从 hackage 本地 tar 包直接 `Setup.hs` 编译（cabal 因缺 root.json 签名不可用）。
  需要两处小改：① `RawDocument.hs` 的 storeCmds 0 加 `bigoplus`（12-16 draft `algorithms.tex:13614` 用了它，
  否则 `undefined command: "bigoplus"`）；② `mathjax-batch` 依赖下的 `mathjax-node-cli` 需 `yargs@11`。
  另外要用 `+RTS -N2`（默认 `-N` 实测报 `failed to create OS thread: Cannot allocate memory`，
  此时 RSS 只 1.5 GB——是线程/虚拟内存上限而非物理内存不足）。
- 运行输出：`Parsed LaTeX in 10477 ms / Processed 6744 ms / Wrote files to 14882/ in 61286 ms`，
  `Elapsed 1:19.12`，`Maximum resident set size 1804752 KB`，`Exit status 0`。
- 产物：`/mnt/sda2/draft-src/htmlgen-full/14882/`，**237,751,728 B**（236 MB），4262 个文件。

## 与 eel.is 12-02 树（`/mnt/sda3/diabloforum/cxx-2026-12-02`，3527 文件 / 181 MB）的差异

- **文件名集合**：common 3527、**only_old 0**、**only_new 735**（新树是超集：多了 `full.html` 47 MB、
  `array.fill.html` 等拆页、121 个 `diff.*.html` 对 108 个）。
- **同名文件内容**：3416 个有差异。原因已查明是三类，均非内容错误：
  1. `sourceLink` 指向不同 repo/sha 与不同行号：eel.is 指向 `Eelis/draft/tree/52a6c452fec2…`（即
     `cxxdraft-htmlgen-fixes` 分支），新树指向 `cplusplus/draft/tree/af509a31ea…`；
  2. MathJax 输出比 eel.is 略少（`mjx-chtml` 9 vs 8，`mjx-char` 24 vs 20）：eel.is 用的是 Eelis 的
     `cxxdraft-htmlgen-fixes` 分支（带排版修正），新树用 master，mathjax-node，公式内容一致、渲染略有差别；
  3. 12-02→12-16 的实际条款改动。
- 归一化（抹掉 tree sha 与行号）后随机抽 60 个同名 html：**33 个逐字相同**，其余差异来自上面的生成器分支或真实改动。
- 新条款确认存在：`clmul`（P3642R8，12-15 并入）在 13 个页里出现，12-02 旧树 `numeric.ops.overview.html` 计 0。
- `index.html`：旧 `Generated on 2026-12-02` → 新 `Generated on 2026-12-16`。

## 回答 PM 的两个附带问题

1. **06 报告里「eel.is main tip e0fe4a3061 但最后生成 12-02」的来源**：本轮 2026-12-17 现查
   `api.github.com/repos/Eelis/draft/commits/main` 得 main tip **`e0fe4a306143`，日期 2024-07-21**
   （旧报告只写了 sha 没写日期，此处补上：它是 2024 年的提交），而 `api.github.com/repos/Eelis/draft`
   的 `default_branch` 是 **`cxxdraft-htmlgen-fixes`**（tip `52a6c452fec2` 2025-12-25，
   pushed_at 2026-12-02T22:19:25Z）。`curl https://eel.is/c++draft/` 现在仍返回
   `Generated on 2026-12-02`。所以「最后生成 12-02」来自对 eel.is 首页的现 curl；「main tip」来自
   GitHub API；两者拼在一起是旧报告的说法，严格说 eel.is 的生成器跟踪的是 `cxxdraft-htmlgen-fixes`
   分支（eel.is HTML 里的 sourceLink 指 `Eelis/draft/tree/52a6c452fec2…` 可证），本轮生成的则用
   cplusplus/draft tip + htmlgen master。
2. **操作员当年的「本机转失败」**：本轮实测在 HP（14 GB）成功，1.8 GB RSS 即可；当时的失败推测是内存更小的机器
   或 `-N` 线程数问题（默认 `-N` 在 RSS 1.5 GB 时就会报 `Cannot allocate memory`，加 `-N2` 即过），不是工具不行。

## 需要的操作员输入

- 无。整个流程不需 sudo、不需联网大下载（唯一联网是 `npm install mathjax-node split mathjax-node-cli yargs@11`，
  已装好；clone 已完成）。
- 待定：这 236 MB HTML 是留在 `/mnt/sda2/draft-src/htmlgen-full/14882/`，还是同步给 PM 上传云
  （`https://www.staroceans.com/cxx/` 现为 12-02 树）。上传按规范归主持人，我这里只备好成品路径。
