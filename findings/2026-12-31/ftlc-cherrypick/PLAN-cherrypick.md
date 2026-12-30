# FTLC Cherry-pick 式流水线 —— 计划（HP，2026-12-31）

## 目标
把 GCC Bugzilla / LLVM GitHub 上别人已经报过的缺陷（testcase）机械地拿来用 FTLC 0.5.8 试：
- 同源缺陷在 FTLC 上也复现 → 新 issue 候选（去重后）；
- 这是「大海捞针最快」的办法（编译器缺陷常同源），不需要动脑，同一套脚本跑到底。

## 数据源（HP 实测可达）
- GCC Bugzilla REST：`https://gcc.gnu.org/bugzilla/rest.cgi/bug?product=gcc&component=c%2B%2B&...`（HTTP 200，IPv6 优先），
  过滤 status=UNCONFIRMED|NEW|ASSIGNED，keywords 含 accepts-invalid / rejects-valid / wrong-code / miscompile（gcc 用 keywords：accepts-invalid / rejects-valid；wrong-code 在 summary 里）。
  附件：`/bug/<id>/attachment`，带 is_patch 标志，取非 patch 的 testcase（.C/.cpp/.c/.cc/.ii）。
- LLVM GitHub：`api.github.com/search/issues?q=repo:llvm/llvm-project+is:issue+label:miscompile|wrong-code|accepts-invalid|rejects-valid+created:>2026-10-01`，
  正文里的 ```cpp``` 代码块或附件作 testcase。

## 判定口径
- 编译器：ftlc 0.5.8 官方 x64-linux（sha256 7a42053f…efe13）；对照 g++ 16.2.0 + clang 22.1.8（必要时 g++ 11.4.0）。
- 编译：`-std=<std> -O0` 和 `-O2`（std 从 bug 正文/组件推断，默认 c++17，C 组件用 c11）。
- 判定表（只记 4 类可行动的）：
  - A: 对照双方 rc=0 且 ftlc rc=0 → **跑起来比输出**（stdout+exit），ftlc 输出错 ⇒ `WRONG-OUTPUT`（wrong-code）。
  - B: 对照 rc=0（题面标准是「应当接受」）、ftlc rc≠0 ⇒ `REJECTS-VALID`。
  - C: 对照 rc≠0（题面标准是「应当拒绝」）、ftlc rc=0 ⇒ `ACCEPTS-INVALID`（仅当 gcc 诊断含错误且题目标是 wrong-code 才关心）。
  - D: ftlc 与对照 rc 一致且输出一致 ⇒ `SAME`（无候选）。
- 只收 A/B/C；D 不计候选。原始行全记 candidates.tsv（含 D，便于数字）。

## 去重
- 与已有 241 条我方 issue（`/tmp/our-issues-all.json` + 今日新 17 条）比对标题/关键 API 关键词；
- 与同源 bug 的 gcc/llvm bug 号不重复计；同一 testcase 只保留一个来源；
- GitHub 搜索 API 查同题（repo:rysana-os/ftlc）。

## 产出
- `candidates.tsv`：source_bug, source, url, title, lang(c/cpp), std, rc_ftlc_O0, rc_gcc, rc_clang, verdict, run_same, dup, new_candidate, testcase_path
- `testcases/<source>-<bugid>.<ext>` 源文件；`raw/<source>-<page>.json` 原始数据
- `SUMMARY.md`：扫了多少、命中多少、查重后新候选多少、各来源占比、时间。

## 节奏
1. 第一批：GCC 最近 100（按 creation_time 倒序的 NEW/UNCONFIRMED c++/c 带关键词）+ LLVM 最近 100（miscompile/wrong-code 等 label，近 90 天）。出数字报 PM。
2. 之后放量（并行 8 路 `-j`），每批产出同一格式；候选 issue 按 §25 走 PM 复核（5W1H + godbolt 短链 + 查重节）。
3. 不打断现有 FTLC 工作（ftlc-upstream-watch / maintainer poll / cxx-hunt 提交照旧）。

## 工具
- `cherrypick.py`：拉取 → 抽 testcase → 编译对照 → 判定 → 写 TSV；可 `--source gcc|llvm --limit N --offset K`。
