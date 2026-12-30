# wave-1 段 05/8 — lib-051..lib-063 (C++11, 260 pages) — 三方实测汇总

- 三方: ftlc 0.5.5 (`2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7`, src HEAD `04df8fc49ed8`), gcc 16.2.0, clang 23.1.7 (+gcc16 headers); 全部 `-std=c++11 -O0`; `FTLC_NOCACHE=1`
- 来源清单: `matrix/untested-100-batches.tsv` lib-051..lib-063 (13 batch × 20 = 260 页)
- 生成器/运行器: `tools/wave1-05-gen/gen_051..063.py`, `tools/wave1_05_run.py`, `tools/wave1_05_tsv.py`, `tools/wave1_05_report.py`

| batch | 页数 | 支持 | DIFF | 拒绝 | ftlc-unsupported |
|---|---|---|---|---|---|
| lib-051 | 20 | 14 | 6 | 0 | 0 |
| lib-052 | 20 | 19 | 1 | 0 | 0 |
| lib-053 | 20 | 20 | 0 | 0 | 0 |
| lib-054 | 20 | 20 | 0 | 0 | 0 |
| lib-055 | 20 | 20 | 0 | 0 | 0 |
| lib-056 | 20 | 20 | 0 | 0 | 0 |
| lib-057 | 20 | 20 | 0 | 0 | 0 |
| lib-058 | 20 | 19 | 1 | 0 | 0 |
| lib-059 | 20 | 20 | 0 | 0 | 0 |
| lib-060 | 20 | 20 | 0 | 0 | 0 |
| lib-061 | 20 | 20 | 0 | 0 | 0 |
| lib-062 | 20 | 20 | 0 | 0 | 0 |
| lib-063 | 20 | 20 | 0 | 0 | 0 |
| **合计** | **260** | **252** | **8** | **0** | **0** |

## DIFF 8 条（全部附 repro_min.cpp / dedup-search.txt / issue-draft.md）

1. lib-051/07-memory-gc-declare-reachable — N2670 GC 库支持缺失（`<memory>` 无 `declare_reachable`）→ known N2670（cpp11-batch-05/n2670-gc-support issue-draft）
2. lib-051/08-memory-gc-undeclare-reachable — 同上（`undeclare_reachable`）
3. lib-051/09-memory-gc-declare-no-pointers — 同上（`declare_no_pointers`）
4. lib-051/10-memory-gc-undeclare-no-pointers — 同上
5. lib-051/11-memory-gc-pointer-safety — 同上（`std::pointer_safety`）
6. lib-051/12-memory-gc-get-pointer-safety — 同上（`std::get_pointer_safety`）
7. lib-052/03-filesystem — **新候选**：`-std=c++11` 下 ftlc 接受 `<filesystem>` / `std::filesystem`（C++17 P0218R1），gcc/clang 拒(1/1)，ftlc 接受(0 run=0 输出 `b`）；GitHub 查重 4 组查询 0 命中同面 → issue-draft.md
8. lib-058/09-types-is-literal-type — `std::is_literal_type` 缺失（N2255）→ known N2255（cpp11-batch-01/n2255-type-traits issue-draft）

## 说明
- 每个 slug 目录: `case.cpp` / `cmd.txt` / `result.txt` / `verdict.md` / `page.txt`；DIFF 另加 `repro_min.cpp` / `dedup-search.txt` / `issue-draft.md`。
- 260 行 batch-result.tsv 无表头 9 列（`slug/id, slug, paper, gcc_cc, clang_cc, ftlc_cc, run_same, verdict, note`）。
- 拒绝类：0（此段所有合法用例三方均接受；被三方同拒的中间用例已修正为合法 c++11 用例）。
- 新候选只有 1 条（filesystem 版本门）；未自行提 issue。
