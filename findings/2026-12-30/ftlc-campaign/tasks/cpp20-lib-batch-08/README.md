# cpp20-lib-batch-08 — FTLC C++20 chrono C++20-since 成员实测（20 成员）

- 清单：`cpp20-lib-batch-08.features.txt`（cppreference since-cxx20 成员表，过滤已测）；
  20 条 → 20 个 feature 子目录，一一对应（编号 01–20，顺序同 features.txt）。
- 标准口径：`-std=c++20 -O0` 三方 —— ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`)、
  gcc 16.2.0 (`/mnt/sda1/gccdev/install/bin/g++`，`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`)、
  clang 23.1.7 (`-nostdinc++ -isystem .../16.2.0 + x86_64-pc-linux-gnu + backward -L.../lib64 -lstdc++`)。
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（本 run：`/tmp/ftlc-worker-szbKnw`），HOME/TMPDIR 在沙盒内；所有中间文件仅放沙盒；未写任何源码树/共享目录。
- 脚本：`gen-results.sh <sandbox>`（重跑全部 20 目录生成 result.txt）。
- 每目录：`case.cpp`（穿透性正例，批量输出表）、`cmd.txt`、`result.txt`（三方矩阵 + 输出 md5）、`verdict.md`（判定 + 规范引用 + 依据）。
- 汇总：`batch-result.tsv`（20 行 9 列，无表头）：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`。

## 结果概览（20 = 19 支持 + 1 DIFF + 0 拒绝 + 0 ftlc-unsupported）

| verdict | count | dirs |
|---|---|---|
| 支持 | 19 | 01–20 except 02 |
| DIFF | 1 | 02-clock_cast（新 issue 候选：clock_cast 歧义转换被接受，见 issue-draft.md） |

## 一条 DIFF

**02-clock_cast** — 正例 `case.cpp` 三方同输出 md5 af9368fcba4e82e682c8f055cf837c45（sys→utc/tai/gps/system 往返）。
`repro_min.cpp`：src_clock 同时有 to_sys+to_utc、dst_clock 同时有 from_sys+from_utc → gcc 16 / clang 23 以
static_assert「clock_cast requires a unique best conversion」拒（cc=1），ftlc cc=0 运行输出 0。
依据 [time.clock.cast.fn]/2（Mandates: unique best conversion）；查重（GitHub API 6 个查询 + 1274 issue 本地快照）
0 命中 → `dedup-search.txt` + `issue-draft.md`（HP 复核后再提）。

## 不计 DIFF 的已知/未指定项（各 verdict.md 有记录）

- 字面量 operator""y/d 在全局命名空间（无需 `using namespace std::chrono_literals;`）→ 已知 #91 家族（标准库在全局命名空间），不重报。
- `file_clock` epoch 未指定（[time.clock.file.overview]/1）：from_sys 绝对值 gcc/clang=-6437664000 vs ftlc=0，差恒定，roundtrip/delta 一致。
- `is_clock` 对 is_steady 非 const bool / now() 返回非 time_point 的判定标准明说 unspecified。
- 越界输入：`day/make12/make24/month` 越界（如 month{259}）标准明说 unspecified，三家可不同。
- FTM：`__cpp_lib_chrono` 三方均 201907L，未发现 chrono 相关 FTM 差异（#701 不重报）。
