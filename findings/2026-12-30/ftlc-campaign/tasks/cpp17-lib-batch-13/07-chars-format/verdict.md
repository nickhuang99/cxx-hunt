# 07-chars-format — DIFF

**Feature**: utility/chars format (utility/chars format)
**Paper**: P0067R5

## 为什么引入（why）
P0067R5：chars_format 是 BitmaskType（scientific=1, fixed=2, hex=4, general=fixed|scientific），指定浮点转换格式。

## 本地文档
/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/chars_format.html ；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/

## 穿透性用例（case.cpp + neg1.cpp + probes）
case.cpp：正例（典型用法 + 边界 + 反例），逐行输出见 result.txt；neg1.cpp：边界/反例，三方全拒 (1/1/1)。

## 三方结果（-std=c++17 -O0，gcc 16.2.0 / clang 23.1.7+gcc16头 / ftlc 0.5.5）
| 文件 | gcc_cc | clang_cc | ftlc_cc | 输出 |
|---|---|---|---|---|
| case.cpp | 0 | 0 | 0 | same md5 19b8b50f97ff |
| neg1.cpp | 1 | 1 | 1 | same(拒) |
| probe_enum_errc.cpp | 1 | 1 | 0 | DIFF |
| probe_enum_scoped.cpp | 1 | 1 | 0 | DIFF |
| repro_min.cpp | 1 | 1 | 0 | DIFF |

**Verdict: DIFF** — case 正例三方一致；repro_min/probe_enum_scoped（int x = chars_format::fixed，scoped enum 隐转 int）gcc/clang 拒（1/1）、ftlc 接受（0 并 run=2）；另 probe_enum_errc（std::errc 同缺陷，ftlc 0 / 输出 22）→ 同根已知 #1292（std::endian scoped enum 隐转 int）

最小复现、GitHub 查重记录与 issue 草稿见本目录 repro_min.cpp / probe_*.cpp / dedup-search.txt / issue-draft.md。
