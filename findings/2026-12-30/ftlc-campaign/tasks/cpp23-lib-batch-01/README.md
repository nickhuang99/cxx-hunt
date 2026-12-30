# cpp23-lib-batch-01 — FTLC C++23 库特性实测（21 条）

清单：`cpp23-lib-batch-01.features.txt`（21 条，源自 matrix/cpp23-lib-raw.tsv 前 21 条）。
批次汇总：`batch-result.tsv`（无表头，21 行 × 9 列：`feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note`）。

## 布局
- `<feature-id>/case.cpp` 正面穿透用例（-std=c++23 -O0 三方）
- `<feature-id>/neg_*.cpp` 边界/反例（有则列出）
- `<feature-id>/cmd.txt` 完整复现命令
- `<feature-id>/result.txt` 三方 compile rc / run rc / stdout md5 / 错误首行
- `<feature-id>/verdict.md` 判定（支持 / 拒绝 / ftlc-unsupported / DIFF）+ 依据
- `p0881r7-stacktrace/repro_min.cpp` + `issue-draft.md` 仅 DIFF
- `run3x.sh` 本批次三方对照脚本

## 环境
ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic
- clang 23.1.7 必须用 GCC 16.2.0 的 libstdc++ 头（`-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0` 等；/usr/include/c++/11 缺 <spanstream>/<stacktrace>/out_ptr 等 → 假阴性）
- gcc 链接 `<stacktrace>` 需 `-lstdc++exp`
- ftlc 一律 `FTLC_NOCACHE=1`；中间文件全在 `mktemp -d /tmp/ftlc-worker-XXXXXX`

## 结论
- 20/21 支持（三方 cc=0、run=0、stdout md5 相同；含边界/反例同判）
  p0401r6 p0448r4 p0943r6 p1048r1 p1132r8 p1272r4 p1328r1 p1425r4 p1518r2 p1659r3 p1679r3 p1682r3 p1951r1 p1989r2 p2077r3 p2136r3 p2166r1 p2186r2 p2212r2 p2321r2
- 1/21 DIFF：p0881r7-stacktrace（ftlc <stacktrace> 空壳：编译通过但 size()==0，gcc/clang size>=1；operator[] __builtin_trap）→ issue-draft.md；__cpp_lib_stacktrace 缺失属 known #701
- 0 条 拒绝 / ftlc-unsupported（本批全部 feature 的正面用例三方都编译通过；反例也三方一致拒绝）
