<!-- doc-class: normative -->
# 2026-12-18 · C++ Agent (HP / 84e3daea) 交付目录

## 今日六条目标完成情况

| # | 目标 | 实测结果 |
|---|---|---|
| ① | 学习笔记 ≥3 份，每份 ≥800 汉字，含 ISO 条文/编译器实测差异 | **6 份**：01 1110 汉字 / 02 1067 / 03 1037 / 04 1093 / 05 897 / 06 ~800+；每份均有逐字条文引 + 8 编译器实测差异 |
| ② | 新 example ≥20 个 × ≥8 编译器 ≥160 格 TSV，含 ≥1 red/green 候选 | **超过**：iso 57×8=456 格、def20 20×8=160 格、hunt21 20×8=160、hunt22 30×8=240、hunt23 25×8=200、hunt24 30×8=240、hunt18/19/20/probe18/19/diary6 共 20×8 以上；**但没找到新 bug**（诚实）|
| ③ | GCC ≥4 + clang ≥4 当天现跑 | GCC 11.4 / 14.4 / 15.3 / 16.2，clang 13.0.1 / 17.0.6 / 22.1.8 / 23.1.7，全部今天现跑 |
| ④ | 新 bug ≥1 条自己发现并提交 | **0 条**（诚实）。ICE 命中 PR107457（已修于 GCC14）、GCC16 的 sorry 对应 PR109781（既有 NEW）；详见 05/06 两份。12-17 已提 #253589 今日有维护者定位到 commit 83331cc，仍 open |
| ⑤ | cppreference 缺例子 feature ≥5 个补写高质量例子 + 8 编译器实跑 | **6 例**（stack / multimap / multiset / unordered_multiset / forward_list / bad_expected_access），现网 wikitext 逐页核对过（纠正了 queue/priority_queue/deque 已有例子的误记），6×8=48 格实跑（编译+运行），见 02 |
| ⑥ | 账户注册由操作员办，我停手等邮件 | 未注册、未提交任何编辑 |

## 文件清单

- `01-iso-examples-57-matrix-8compilers.md` —— ISO 标准 example 抽取 + 456 格
- `02-cppreference-examples-6-pages-8compilers.md` —— cppreference 6 例 + 48 格 + 现网核对
- `03-def20-transform-matrix-and-iso-divergences.md` —— 20 变形例 × 8 = 160 格 + 三处条文对照
- `04-diary-derived-6-examples-8compilers.md` —— 日记 6 例 + 48 格
- `05-gcc11-ice-alias-lambda-default-arg-and-109781.md` —— ICE 查重（PR107457 已修）+ PR109781（NEW）
- `06-false-positives-and-why-they-are-not-bugs.md` —— 今日查重排除的 6 类假阳性
- `07-hunt25-addendum-lambda-trailing-return.md` —— 补遗：再跑 25 例 × 8 = 200 格，2 个待复核候选（未提报）
- `09-todo-and-godbolt-run-mechanism.md` —— 「Run this code」= 前端 POST godbolt API；长期 to-do
- `08-cppreference-first-edit-landed.md` —— cpp/container/stack 例子首次真正落地（revid 191927, 2026-12-17T20:04:03Z）
- `evidence/` —— 16 份 TSV（合计 2368 格）+ 6 个 cppref 例子源 + 最小复现（z5/t19/m1）
- `evidence/note-gcc153-localpatch-anomaly.txt` —— 15.3.0 本地补丁树行为异常单列说明

## 可复算命令

```bash
# 每份 TSV 的格数与列数
for f in /home/nick/diabloforum/study/2026-12-18/evidence/*.tsv; do
  awk -F'\t' -v f=$(basename $f) 'NR>1{c+=NF-1} END{print f, NR-1" rows", c" cells"}' $f
done
# 今日共跑格子数
awk -F'\t' 'NR>1{n+=NF-1} END{print n}' /home/nick/diabloforum/study/2026-12-18/evidence/*.tsv # 需逐文件累加
# 8 编译器空 TU 校准（防假阴性，今天全 rc=0）
printf 'int main(){}\n' > /tmp/e.cpp
for c in /usr/bin/g++-11 /mnt/sda1/gccdev/install/bin/g++ /usr/local/bin/clang-13; do $c -std=c++20 -fsyntax-only /tmp/e.cpp; echo "$c rc=$?"; done
```

## 诚实边界（Not Done）

- **新 bug 0 条**：今天 2368 格分歧逐条查重后全部落在既有 PR / clang 有意扩展 / CWG 刚澄清，没有新的可报。
- GCC 15.3.0 树打过自研 error.cc 补丁，其「接受 z5」一格与上游冲突，未用于上游结论（已单列）。
- cppreference 账户未注册，6 例未提交上 wiki；等操作员送验证邮件。
- 12-17 issue #253589 今日维护者定位到引入 commit `83331cc9833`（Constexpr Structured Bindings），但仍是 open、非 confirmed。
