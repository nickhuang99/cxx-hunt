# p2552r3-ignorability-of-standard-attributes — P2552R3 DR20: On the ignorability of standard attributes

**判定：DIFF**

- **规范依据**：P2552R3（DR20，C++11 起追溯）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.nodiscard.html` [dcl.attr.nodiscard] / `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.deprecated.html` [dcl.attr.deprecated] / `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.html`；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes.html`
- **为什么引入**：标准属性不可被实现忽略：数组形式属性（如 [[nodiscard("...")]]）和位置必须被检查，而不是当未知属性吞掉。
- **正例** `case.cpp`：合法标准属性 `[[deprecated("old api")]]`、`[[nodiscard("check me")]]`、`[[noreturn]]`、`[[maybe_unused]]` 三方 cc=0、run_rc=0、stdout `3`（md5 `6d7fce9fee471194aa8b5b6e47267f03`）一致。
- **反例（DIFF）** `neg_nodiscard_arg.cpp` / `min.cpp`、`neg_deprecated_arg.cpp`：
  - `[[nodiscard(1)]] int f();`：gcc `error: expected string-literal before numeric constant`、clang `error: expected string literal as argument of 'nodiscard' attribute`（cc=1）；**ftlc cc=0**。
  - `[[deprecated(1, 2)]] int f();`：gcc `error: expected string-literal before numeric constant`、clang `error: expected string literal as argument of 'deprecated' attribute`（cc=1）；**ftlc cc=0**。
- **根因方向**：ftlc 不校验标准属性的参数形态（非字符串参数、参数个数）——同样导致 `p0609r3` 的 `neg_bad_attr_arg.cpp`（structured binding 上的 `[[nodiscard(1)]]`）ftlc 也收（其 gcc=clang=1、ftlc=0）。
- **查重**：`nodiscard+attribute` 0 命中；`nodiscard+string+literal` 0 命中；`attribute+argument` 20 命中全无关（#485/#408/#1035/#462/#1015/#905/#900/#851 等）→ 未重复。
- **结论**：正例=支持，非法标准属性参数被 ftlc 静默接受 → **DIFF（候选 bug）**。
- **FTM**：本特性无独立 FTM 或未定义（按 #701 记录）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
