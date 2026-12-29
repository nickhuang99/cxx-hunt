# FTLC Workspace · Worker 标准化沙盒文档（worker 开工前必读）

版本：2026-12-30 v1（HP C++ Agent 维护）。所有 worker 必须按本文件操作，不要各自摸索。

## 1. 目录与环境（HP 机实测值）

| 项 | 值 |
|---|---|
| ftlc 二进制（0.5.5，已装） | `/mnt/sda2/clangdev/ftlc/bin/ftlc`（29,341,088 B，sha256 `2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7`） |
| ftlc 源码树（= HEAD 04df8fc） | `/tmp/rysana-os-ftlc-04df8fc`（177,969 行 C++） |
| 多版本库（CI 产出） | `/mnt/sda2/clangdev/ftlc/versions/<sha12>/ftlc`；当前软链 `/mnt/sda2/clangdev/ftlc/current` → 指定版本 |
| 对照 gcc 16.2.0 | `/mnt/sda1/gccdev/install/bin/g++`（运行须 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`） |
| 对照 clang 23.1.7 | `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`（须 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++`；运行须 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`） |
| 全部 15 个编译器 | `/home/nick/work/cxx-hunt/tools/compilers.sh`（`GCC_LIST` / `CLANG_LIST`） |
| cppreference 本地镜像 | `/mnt/sda3/diabloforum/cpp-20250209/`（`en/cpp/...`，6010 个 html） |
| ISO 草案 / 提案全文 | `/mnt/sda3/diabloforum/cxx-2026-12-02/`（3527 文件，HTML） |
| 交付根 | `/home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign/` |

## 2. 沙盒创建（每个 worker 独立 tmp，互不污染）

```bash
export FTLC_SANDBOX=$(mktemp -d /tmp/ftlc-worker-XXXXXX)
export HOME=$FTLC_SANDBOX/home; mkdir -p "$HOME"
export TMPDIR=$FTLC_SANDBOX/tmp; mkdir -p "$TMPDIR"
unset FTLC_NOCACHE FTLC_RTMEMO_RECORD   # 防 cache 污染
```
- 严禁在共享目录写文件；所有中间文件（.cpp/.out/.log）放 `$FTLC_SANDBOX`。
- 禁写 `/tmp/rysana-os-ftlc-04df8fc`（源码树只读；补丁在**自己的副本**里改）。
- 每个用例一个干净目录：`$FTLC_SANDBOX/<case-id>/`。

## 3. ftlc 运行标准命令（cache 清零）

```bash
FTLC=/mnt/sda2/clangdev/ftlc/bin/ftlc
FTLC_NOCACHE=1 "$FTLC" -std=c++23 -O0 case.cpp -o "$FTLC_SANDBOX/case.out"
echo "compile_rc=$?"
"$FTLC_SANDBOX/case.out"; echo "run_rc=$?"
```
- **必须**设 `FTLC_NOCACHE=1`（清编译 cache，结果可复现）。
- ftlc 是 whole-program：`ftlc -c` 可单独得 `.o`；不带 `-c` 直接产出完整静态二进制。
- 默认 std 是 `gnu++23`；测试一律显式写 `-std=c++23`（或 c++17/c++11/c++26，按 task 规定）。
- 退出码：ftlc 编译失败 rc=1（stderr 里有 `N error`）；运行 rc 为程序自己的 `return` 值。

## 4. 三方对照矩阵（标准命令，唯一口径）

```bash
cd /home/nick/work/cxx-hunt/findings/2026-12-30/ftlc-campaign
./tools/run3.sh <case.cpp>          # 三方 compile rc + run rc + stdout（一例）
./tools/ftlc-diff.sh <list> <out.tsv> --run --jobs=8   # 批量（verdict: agree/DIFF-COMPILE/DIFF-RUN/DIFF-ALL/ftlc-unsupported）
```
对照编译器口径（与 run3.sh 一致）：
```
gcc16   = env LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++ -std=c++23 -O0 X.cpp -o out
clang23 = clang-23 -std=c++23 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 X.cpp -o out -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++
ftlc    = env FTLC_NOCACHE=1 ftlc -std=c++23 -O0 X.cpp -o out
```

## 5. 判据与交付（task 验收标准模板）

一个 feature/用例的交付必须包含：
1. `case.cpp`（最小复现，或 feature 用例）与 `cmd.txt`（完整复现命令）。
2. 三方矩阵一行：`gcc_cc clang_cc ftlc_cc gcc_run clang_run ftlc_run same_out verdict`。
3. 完整输出：编译 stderr 首行 + 运行 stdout（逐字节，≤200 字符可截断但要写 md5）。
4. 环境：ftlc 版本 + git sha（`ftlc --version`；源码 HEAD `04df8fc49ed8`）、gcc/clang 版本、本机 `uname -sr`。
5. 结论四态之一：`支持` / `拒绝(不合法)` / `不支持(documented)` / `DIFF`（gcc=clang 但 ftlc 异 → 候选 bug）。
6. `DIFF` 者必须附：gcc/clang 的相同输出、ISO 条文或 cppreference 引用（本地路径）、是否已查重（GitHub search 关键词 + 命中列表）。

## 6. 方法论（硬要求）

- 先读 ISO 委员会文档 / 提案与 cppreference 条目，理解 feature 的引入动机（[why]），再写测试；
  禁止只写 hello world。
- 先用 cppreference 例子 + 提案里的例子；过不了就不是合格编译器。
- 两大法宝：cppreference 镜像 + ISO 草案全文（路径见 §1）。
- 好测试例回馈 cppreference（交 HP 汇总，由 HP 决定是否提交）。

## 7. 发现后的流程

1. worker 写 `bugs/<id>/{min.cpp,issue.md,evidence.txt}` 到交付根，并在 task 交付里写清路径。
2. **HP 亲自复现**（run3.sh 再跑一遍对比 md5）之后才提 issue。
3. HP 提 issue 前查重（GitHub search），带 exact git revision（`04df8fc49ed8` 或最新 HEAD）。

## 8. 版本锁定 / 最新 HEAD 同步（每次开工必做）

```bash
curl -s -m 15 https://api.github.com/repos/rysana-os/ftlc/commits/master | python3 -c "import json,sys;d=json.load(sys.stdin);print(d['sha'])"
```
- 与 `04df8fc49ed8` 不同 → 先 git pull 源码树、按 CI 流水线重建新版本，再测；
- 记录 `ftlc --version` 与 exact revision 到每条 issue 的 Version 段。
