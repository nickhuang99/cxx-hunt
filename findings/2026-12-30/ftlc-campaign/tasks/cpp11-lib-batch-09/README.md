# cpp11-lib-batch-09 — FTLC C++11 container 特性三方实测（20 条）

清单：`../cpp11-lib-batch-09.features.txt`（20 条）。标准一律 `-std=c++11 -O0`。

## 环境
- ftlc 0.5.5 (x64-linux) `/mnt/sda2/clangdev/ftlc/bin/ftlc`，`FTLC_NOCACHE=1`
- gcc 16.2.0 `/mnt/sda1/gccdev/install/bin/g++`（`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`）
- clang 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`（`-isystem` gcc16 libstdc++ 头 + `-L .../lib64 -lstdc++ -lm`）
- 沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`，中间文件只落沙盒；结果落盘至本目录。

## 布局
- `<slug>/case.cpp` 穿透性正例；`cmd.txt` 完整命令（三方）；`result.txt` 三方 cc/run/stdout/md5/首行 stderr；`verdict.md` 四态判定 + why + 标准依据。
- 探针/负例：`probe_*.cpp` / `neg*.cpp`；DIFF 项另有 `min_repro.cpp`、`dedup-search.txt`、`issue-draft.md`。
- `batch-result.tsv`：20 行 9 列无表头（feature_id, feature, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note）。

## 结果
- 支持 15：01 array, 02 forward_list, 06 unordered_multimap, 08 tuple_size, 09 begin/cbegin, 10 end/cend, 11 rbegin/crbegin, 12 rend/crend, 14 emplace_hint, 15–20 generic 变体。
- DIFF 5：
  - 03/04/05（同根因，1 个 issue-draft 合并写于 03，04/05 指向它）：C++17/C++20 成员 `extract`/`merge`/`try_emplace`/`contains` 在 `-std=c++11` 下仍可见并运行 → 版本门缺失。
  - 07：越界 `std::tuple_element<3, std::array<int,2>>` 被接受（gcc/clang static_assert）。
  - 13：`set<int>::emplace("text")` 被接受并插入垃圾值（变参未约束）。
- FTM 宏差未计（known #701）。
