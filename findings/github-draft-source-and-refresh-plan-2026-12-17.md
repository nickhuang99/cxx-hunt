<!-- doc-class: normative -->
# 缺口回答：cplusplus/draft（GitHub 源）到什么程度能用 + 12-02→12-16 有没有要补的 + 刷新机制

（2026-12-16 18:xx 现查 api.github.com / eel.is / 本机实测）

## ① cplusplus/draft 到什么程度能用

| 项 | 实测 |
|---|---|
| 仓库 | `github.com/cplusplus/draft`，default branch **main**，tip **e8ab68ed02ac** 2026-12-16T10:01:04Z（`[range.filter.sentinel] Declare Parent (#9481)`） |
| 体积 | `size` 字段 **250,808 KB ≈ 245 MiB**（含 papers/ 等；source/ 下 56 项，都是 **LaTeX .tex**，如 algorithms.tex 651,145B、containers.tex 864,526B） |
| 内容 | 只有 LaTeX 源码 + tools/（sections.cpp、check-source.sh 等）+ papers/（提案）；**没有任何预生成 HTML** |
| 生成 | 需本地 TeX 链：README.rst 写 Debian 系 `latexmk texlive-latex-recommended texlive-latex-extra texlive-fonts-recommended lmodern`，在 `source/` 下 `latexmk` 出 **PDF**，不是 eel.is 那种 section-per-HTML 的 html |
| 本机 TeX 现状 | `/usr/bin/latexmk`、`/usr/bin/pdflatex`、`/usr/bin/xelatex` **已装**；但 html 版由 eel.is 的 Eelis/draft htmlgen 生成，cplusplus/draft 自己不出 HTML |
| 结论 | cplusplus/draft 可用作 ①**条款 LaTeX 原文对照**（逐节 .tex 可 grep，比 HTML 更权威）② 自己出 PDF ③ 看最新 editorial 改动历史（commit log）。**不能直接产 eel.is 同形态 HTML**，要 HTML 只能等 eel.is 重生成或自己跑 Eelis htmlgen（其分支 cxxdraft-htmlgen-fixes 停在 52a6c452fe 2025-12-25）。 |

## ② 12-02 之后到 12-16 的 draft 改动要不要补

- eel.is 页面现查仍 `Generated on 2026-12-02`（`curl https://eel.is/c++draft/`），HTML 树就是 12-02 快照，无更新可下。
- cplusplus/draft main 在 **2026-12-02 之后有 42 个 commit**（api.github.com commits?since=…，两页合计，最新 12-16 e8ab68ed02）：
  - 13 个 `Merge 2026-11 LWG/CWG Motion N`（12-08～12-15）：**2026-11 会议 motion 批量并入**（LWG Motion 1–9、CWG Motion 7–10）
  - 1 个 P-paper commit + 若干 editorial（`[range.filter.sentinel] Declare Parent (#9481)`、`[dcl.array]`、`[class.static] Dissolve subclauses`、大量 "Replace 'must' with 'is' in note" 类措辞）
  - 12-15 `Update configuration for building working drafts after N5070`（N5070 = 新的 working draft 号）
- **需要补吗？** 若操作员要"最新条款文本"：eel.is 12-02 快照不含 12-08～12-15 的 2026-11 motion 并入。补的方式二选一：
  A) 只用 cplusplus/draft 的 `source/*.tex` 做**条款原文核对**（按需拉某节 .tex，零成本，不入库全集）；
  B) 等 eel.is 重新生成（其 main 分支 tip e0fe4a3061 但最后生成 12-02），或自跑 Eelis htmlgen 出 HTML。
- 建议：**本轮不 clone 全书**；需要哪节就 `raw.githubusercontent.com/cplusplus/draft/main/source/<file>.tex` 现拉核对（零磁盘）；若操作员要 PDF 再 clone。

## ③ 是否建议 clone cplusplus/draft 到 /mnt/sda3

- **不建议现在 clone 到 /mnt/sda3**：① 体积 ≈ **245 MiB**（API `size` 250808 KB，git 历史另计），而 `/mnt/sda3` 实测 **30G avail / 92% used**（377G 总），虽装得下但已不宽裕；
  ② 本机 sda3 的 cxx-2026-12-02 是 eel.is HTML 树（182,305,884 B），与 .tex 源重复用途不同，不是替代；
  ③ 若要放，建议 `/mnt/sda2`（326G，剩 267G）——但 sda2 目前是 clang 构建区，建议另建 `/mnt/sda2/draft-src` 或等操作员定。
- 轻量替代（已可用，零磁盘）：按节 `curl https://raw.githubusercontent.com/cplusplus/draft/main/source/<file>.tex`，实测可达（README.rst 3763B、source 目录 56 项全列得出）。

## ④ 更新机制（可重跑；一行摘要）

- eel.is 镜像：`python3 /home/nick/workspace/_eel_mirror/mirror.py <outdir> 8`（脚本副本在 12-16 evidence/），
  跑完校验 `grep -o 'Generated on [0-9-]*' <outdir>/index.html` 与现拉 eel.is 一致；旧树保留不改名。
- cppreference：从 `github.com/PeterFeicht/cppreference-doc/releases` 取最新 **v* release 的 html-book-*​.tar.xz**
  （实测 v20251201 tag 无 release 资产，只有 v20250209 有 → 取"有资产的最新"），解包后把 `reference/en`、`reference/common` 上移到根。
- 每次更新都留 delta tsv（section 集合差）+ 新旧页对照（Cached 页脚），把数字写进当日 README。
- cplusplus/draft：`git clone --depth 1` 或按节 raw 拉；不参与 HTML 镜像生成。
