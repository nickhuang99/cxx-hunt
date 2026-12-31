# 154 条待清理 issue 的 C++23 复核（PM 01-01 06:39 令）

日期：2027-01-01 06:5x–07:1x CST（解禁前）。**只核实、不写 GitHub。**

## 输入
- `cleanup-below23-or-c26.tsv`（154 行 = 49 条首 flag c++26 + 105 条首 flag 低于 c++23），来自 sager `/home/nick/diabloforum/host/2027-01-01/cleanup-below23-or-c26.tsv`。
- `unflagged.tsv`（10 条无 flag，PM 要求一并复核）。
- issue 正文：GitHub API `search/issues author:nickhuang99 state:open` 全量 253 条（`/tmp/recheck/open-all.json`，与 154+10 名单完全覆盖：0 缺失）。

## 做法（逐条实测，不推断）
1. 从每条 body 抽最小 repro 代码块（优先含 `main` 的块，否则第一块）；`#2288` 无代码块。
2. 统一用 **`-std=c++23 -O0`** 编译：`ftlc 0.5.10 x64-linux`（sha256 855dd1b0… 官方二进制，`FTLC_NOCACHE=1`）vs `g++ 16.2.0`（/mnt/sda1/gccdev/install/bin/g++）vs `clang++ 22.1.8`（/mnt/sda2/clangdev/install/clang-22.1.8，加 `-isystem` 指向 gcc16 libstdc++ 头，因为 clang 默认拿 gcc12 头缺 `<format>`）。
   - 4 条 C issue（1890/1894/1895/1923）额外用 `-std=c23` 与 gnu11 各跑一次（结论相同：ftlc fail、gcc/clang pass；1894 需 gnu11 gcc/clang 才通过）。
3. 交叉核验：对「三方编译都通过」的 16 条做了**链接+运行**对照（`runtime-diff-000.json`），发现 7 条**运行输出不同**（ftlc vs gcc/clang）—— 这些不是「不复现」，归 A。
4. 4 条特殊：1210（body 3 个坏 `#if` 块拼一起致三方均报错→拆开逐个测 3 个都是 ftlc 0/gcc 1/clang 1）、1242（body 两段程序合一起 redefinition→拆开两段都 ftlc 0/gcc 1/clang 1）、1327（constexpr structured binding 是 C++26 特性→B）、1823（ftlc 0/gcc 0/clang 1，gcc 与 clang 相反→C）。

数据：`final.tsv`（每条 number / flag / ftlc_c23 / gcc_c23 / clang_c23 / verdict / reason / title）、`final.json`、`raw-results-c23.json`（全 164 条三方 rc+首行诊断）、`src/*.cpp`（抽出的 repro）。

## 汇总（164 条 = 154 + 10）
| 判定 | 条数 | 含义 |
|---|---|---|
| **A 不关** | **122** | C++23 上仍复现（87 条 ftlc 接受而 gcc/clang 拒 + 28 条 ftlc 拒而 gcc/clang 通过 + 7 条编译三方过但运行输出不同）；解禁后回帖「已用 -std=c++23 复测，仍复现」+ c++23 命令 |
| **B 关** | **40** | C++23 上不复现（30 条三方都拒——特性属 C++26/低 std 专属；9 条三方都过且运行输出一致；1 条 1327 gcc 仅扩容警告 + clang 拒 → 属 C++26）；解禁后由 PM 关 |
| **C 保留** | **2** | 1823（gcc 与 clang 相反，无法判定）、2288（Enhancement 支持矩阵，不是缺陷） |

细分：A 里含 10 条 unflagged 中的 8 条（1252 1253 1254 1821 1822 1824 1825 1826）；B 里 unflagged 0 条；C 里 unflagged 1 条（2288）。

## B 名单（建议关闭，40 条）
1234 1249 1315 1320 1325 1327 1328 1332 1334 1335 1336 1337 1338 1339 1340 1341 1342 1344 1345 1346 1347 1348 1349 1350 1352 1353 1354 1356 1357 1358 1360 1380 1388 1391 1404 1621 1622 1623 1624 1894
理由分两类：① c++26 特性/库缺失在 C++23 下三方都拒（32 条 c++26：1315 1320 1325 1327 1328 1334–1360 1621–1624 等）→ 不是 C++23 issue；② 低 std 的升档/行为在 C++23 下三方一致（1234 1249 1332 1380 1388 1391 1404 1894，共 8 条）→ C++23 不复现。

## C 名单（保留，2 条）
- 1823：ftlc rc=0 / gcc rc=0 / clang rc=1（consteval defaulted ctor call not constant expression）→ gcc 与 clang 相反而 ftlc 同 gcc，无法按「gcc/clang 通过」判据判。
- 2288：Enhancement（C++ 支持矩阵），无 repro 代码，保留 open。

## A 名单（不关，122 条）
见 `final.tsv` verdict 列 = A（完整 122 个号 + 每条理由）。

## 解禁前交付的两份现成文本（PM 01-01 07:0x 令）
- `close-comments/<number>.md`（40 条 B）：每条 close comment 正文 —— 为什么不属于 C++23 / FTLC 意图 + 实测的 `-std=c++23` 命令与 ftlc / g++ 16.2.0 / clang++ 22.1.8 三行 rc。
- `close-comments.jsonl`：同一内容的 JSONL（每行 `{"number":N,"action":"close","body":"..."}`），便于 PM 逐条 POST 再 close。
- `recheck-replies/<number>.md`（122 条 A）：每条补充回帖 —— 一句「Re-tested with -std=c++23 on FTLC 0.5.10 (x64-linux): still reproduces.」+ 命令 + 三列 rc + 一句针对该 issue 的断言（不是通用模板，逐条带各自现象与 rc）。7 条运行时输出不同的（1253/1407/1563/1570/1571/1572/1579）写入了 ftlc 与 gcc/clang 的运行输出对照。
- `recheck-replies.jsonl`：同上 JSONL（每行 `{"number":N,"body":"..."}`）。
- C 的 4 条：1890/1895/1923 的 A 回帖命令用 `repro.c`；1894 的 close comment 写明 C++23/c23 三方全拒、只有 gnu11 有差异。
- 1210 / 1242 的回帖写明「body 把多个片段拼一块，拆开逐个测都复现」。
- 1327 的 close comment 写明 gcc 只带 -Wc++26-extensions 警告接受、-pedantic-errors 拒。
