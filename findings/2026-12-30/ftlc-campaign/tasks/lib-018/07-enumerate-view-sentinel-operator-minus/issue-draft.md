# 07-enumerate-view-sentinel-operator-minus — DIFF, KNOWN #1367 family (no new issue)

- **判定**：DIFF（ftlc cc=1；gcc=clang cc=0 run=0 `distinct=1 common=0 se-it=5 it-se=-5`）
- **现象**：`views::enumerate(NCR)`（sized 非 common random access 基）在 gcc/clang 下 `end()` 返回独立 sentinel 类型，`se - it` / `it - se` 合法；ftlc 把基先 `__ftl_cmn(r)`（`ranges.hpp:1152`），`end()` 返回与 `begin()` 同型的 `__enumerate_it<__ftl_common_it<NCR::It, NCR::Se, true>, ...>`，于是没有 `operator-` → 编译错 `invalid operands ... to binary 'operator-'`。
- **判定归属**：**known #1367**（enumerate_view 假 common_range）+ 同族 #833/#1368 —— 本批不重开，不提新 issue。
- **min 复现**：`min/repro_enumerate_sentinel_minus.cpp`。
- **查重**：`dedup-search.txt`。
