# HP 验收 · cpp17-lib-batch-08（task 01a2c5a4-b5b8-7533-a97f-bbc3ebe749f4，C++17 string/string_view 20 成员）

- 20 成员：18 支持 + 2 DIFF
- HP 亲测（-std=c++17 -O0，ftlc / gcc 16.2.0）：
  - 01-basic-string-view-ctor：case.cpp ftlc=0 gcc=1；leak_range.cpp（C++23 range 构造）ftlc=0 gcc=1 → 真 DIFF（版本闸缺失）→ 新 issue **#1371**（同族 #1233/#1329，godbolt GMG6r4ehz）
  - 04-basic-string-operator-basic-string-view/repro_min.cpp：ftlc=1 gcc=0（`no member named 'operator' in 'std::string'`）→ 新 issue **#1372**（godbolt hYPzTEMrz）
  - 正对照 06-basic-string / 10-c-str 三方 rc=0 一致
- 查重（API 现查）：basic_string_view it end=0；"operator basic_string_view"=2(#1348/#1053 无关)
- 两条新 issue 均 open、nickhuang99、正文带 godbolt+Dedup。
- 结论：worker 交付真实；2 条新 issue（#1371/#1372）。
