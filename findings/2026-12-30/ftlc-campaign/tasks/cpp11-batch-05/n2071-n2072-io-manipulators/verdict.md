# N2071/N2072 — Money, Time, and hexfloat I/O manipulators

**判定：ftlc-unsupported**（三子项：time ✅ 支持、hexfloat ✅ 支持、money ❌ ftlc 文档化拒绝 known #728）

- **规范**：N2071（time I/O manipulators: `std::get_time` / `std::put_time`）、N2072（hexfloat/defaultfloat 操纵符）；C++11 [time.manip] / [ext.manip] / [facet.money]；cppreference `io/manip/put_time.html`、`get_time.html`、`fixed.html`、`put_money.html`、`get_money.html`。
- **为什么引入**：N2071 补齐 C++11 的 `time_get`/`time_put` facet 的直接操纵符（`<< put_time` / `>> get_time`）；N2072 给浮点输出加 `std::hexfloat`（十六进制浮点）与 `std::defaultfloat`。
- **用例**：`case.cpp`（三子项合一：put_time/get_time/hexfloat/defaultfloat/put_money）；拆分子探针 `probe_time_hexfloat_only.cpp`（不含 money）；最小复现 `min_repro_money.cpp`。
- **实测**（-std=c++11 -O0）：
  - 合并 `case.cpp`：gcc_cc=0 clang_cc=0 ftlc_cc=1；gcc/clang run=0 md5 cada5165978f（`put_time=2021-04-15 10:30:45` / `get_time fail=0 y=2021 mo=4 d=15 h=10 mi=30 s=45` / `hexfloat=0x1p-1` / `defaultfloat=0x1p-1 1.5` / `put_money=12345 12346`）。
  - ftlc 错误（首行）：`.../case.cpp:28:11: error: FTLC does not support the money facets (moneypunct, money_get, money_put, get_money, put_money)`（`min_repro_money.cpp` 同）。
  - 拆出 `probe_time_hexfloat_only.cpp`（N2071+N2072 本体）：三方 cc=0、run=0、逐字节一致（`put_time=get_time=hexfloat` 同 md5）。
- **判定依据**：N2071（time）与 N2072（hexfloat）ftlc **支持**；money facets 是 ftlc **文档化不支持**（`src/front/unsupported.cpp` / `unsupported.h:22`，`fatal_unsupported`；GitHub known issue **#728** closed completed，0.5.5 仍拒）。按四态量表：主用例因 ftlc 明确 "does not support" 拒绝 → `ftlc-unsupported`，不记 DIFF、不重复开 issue（dedup.txt：money/moneypunct/put_money 各命中 #728）。
- **判定：ftlc-unsupported**（money 子项；time/hexfloat 支持，known #728）。
