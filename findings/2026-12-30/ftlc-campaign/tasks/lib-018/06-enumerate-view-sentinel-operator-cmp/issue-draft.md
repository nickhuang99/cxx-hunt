# 06-enumerate-view-sentinel-operator-cmp — DIFF, KNOWN #1367 (no new issue)

- **判定**：DIFF（ftlc cc=0 run=0 `distinct=0 common=1`；gcc=clang `distinct=1 common=0`）
- **根因**：ftlc 的 `__enumerate_view::end()`（`src/rt/prelude/ranges.hpp:1128-1136`）恒返回 `__enumerate_it<I,K>`；且视图适配器对非 common 基先做 `__ftl_cmn(r)`（ranges.hpp:1152），`enumerate_view` 永远不产生独立的 sentinel 类型。
- **规则归属**：`common_range` 家族的 **known #1367**（"C++23: enumerate_view falsely models common_range for a non-sized forward base (same class as #833)"）——本批不重开、不提新 issue。
- **实测细节**：`it==se` / `it!=se` / `se==it` / 走完整个 range 的 `at_end=1` 三方数值一致；只有 `distinct`/`common` 两个探针不同。
- **min 复现**：`min/repro_enumerate_noncommon_base.cpp`（gcc/clang `distinct=1 common=0`；ftlc `distinct=0 common=1`）。
- **查重**：`dedup-search.txt`（命中 #1367）。
