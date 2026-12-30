# cpp11-lib-batch-11 — FTLC C++11 io 库特性三方实测（20 条）

清单：`../cpp11-lib-batch-11.features.txt`（20 条）。标准一律 `-std=c++11 -O0`。
本目录由 worker cpp11-lib-batch-11 产出（原 run 01a2c61a 被 SSE 网络超时中断，本 run 01a2c62d 恢复并补完）。

## 环境
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc`，`FTLC_NOCACHE=1`，源码 HEAD 04df8fc49ed8
- gcc 16.2.0 `/mnt/sda1/gccdev/install/bin/g++`（`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`）
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`（`-nostdinc++ -isystem /usr/include/c++/11 ... -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`）
- 沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`（本次复跑：`/tmp/ftlc-worker-84xs4kzy`），中间文件只落沙盒。

## 布局
- `<slug>/case.cpp` 穿透性正例；`cmd.txt` 三方完整命令；`result.txt` 三方 cc/run/stdout/md5/首行 stderr；`verdict.md` 四态判定 + why + 标准依据。
- 负例/探针：`neg1.cpp`、`repro_min.cpp`；DIFF 项另有 `dedup-search.txt`、`issue-draft.md`（同根因合并写于 09）。
- `batch-result.tsv`：20 行 9 列无表头（feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note）。
- 复跑脚本：`run_batch.py <slug>`（或整批）。

## 结果
- 支持 14：01, 02, 03, 04, 05, 06, 07, 08, 11, 12, 14, 16, 17, 18（case 三方 stdout md5 一致；06 另有 neg1 三方全拒）。
- ftlc-unsupported 2：13 get_money、15 put_money —— ftlc 明确 `does not support the money facets`（known #728，不重报）。
- DIFF 4（同根因，1 个 issue-draft 合并写在 09）：09, 10, 19, 20 —— std 库类（内嵌 runtime prelude）的 protected 成员访问在 ftlc 下未检查；对照 probe_user_class 三方都拒。
- FTM 宏差未计（known #701）。
