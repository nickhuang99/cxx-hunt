# run-suite.sh 接「外部 manifests」（给 Search Bot 的 ftlc-issue-suite 复用）

用法（不改脚本、不搬用例）：

```sh
./run-suite.sh --ftlc <ftlc二进制> --jobs 8 \
  --manifest /path/to/ftlc-issue-suite/manifest.tsv \
  --out /path/to/out-<ver>.tsv
```
- `--manifest FILE`（2026-12-31 新增）：13 列 TSV，表头同本目录 `manifest.tsv`
  （case_id, kind, std, batch, dir, src, flags, baseline_verdict, baseline_ftlc_rc, gcc_cc, clang_cc, extra, note）。
- **src 路径解析**：`CASEROOT` 环境变量（绝对路径）若给了就用它拼 `src`；否则默认取 `<manifest 所在目录>/..`。
  所以只要把 issue-suite 放在 `suite-root/manifest/manifest.tsv` + `suite-root/cases/<id>/case.cpp`（`src` 写 `cases/…`），
  直接 `--manifest …/manifest/manifest.tsv` 就能跑。也支持 `src` 写绝对路径。
- `extra` 列：同一目录下额外源文件（空格分隔，相对 src 目录），会一起交给编译命令（多文件用例）。
- `flags` 列：std 之外的建议 flags（`-std=` 从 `std` 列自动拼，与对齐用）；`baseline_ftlc_rc` 0=期望通过，非 0=期望失败（用于「错该拒/应拒」的负例）。
- 输出 TSV 9 列（case_id…build）+ counts 行：PASS / REGRESSION(期望0现在非0) / EXPECTATION-STALE(note 以 `EXPECTATION-STALE` 开头) / FIXED / NEW-FAIL / SKIP。
- 已用外置 manifest（绝对 --manifest + 默认 CASEROOT）实测 PASS 正常（2026-12-31）。
