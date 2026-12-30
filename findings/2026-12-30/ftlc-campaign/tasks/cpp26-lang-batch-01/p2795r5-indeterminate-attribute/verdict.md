# p2795r5-indeterminate-attribute — P2795R5 Erroneous behavior for uninitialized reads, [[indeterminate]] attribute

**判定：支持**

- **规范依据**：P2795R5（C++26）；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.indet.html` [dcl.attr.indet]；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes/indeterminate.html`
- **为什么引入**：C++26 引入 erroneous behavior（先于 UB 的第三类）：未初始化读是 erroneous；[[indeterminate]] 显式标记某变量/形参的存储初始为 indeterminate（明确允许读它而不触发 erroneous warning）。
- `case.cpp`：`int x [[indeterminate]] = 5;` 与 `int f(int p [[indeterminate]]);` 三方 cc=0、run_rc=0、stdout `5 0`（md5 `dc1efb292fb7f4e1d13901b16b98a348`）一致。
- 观察：**clang 23.1.7 尚未实现该属性**（`warning: unknown attribute 'indeterminate' ignored`）；gcc 16.2 实现了（对 `[[indeterminate(1)]]` 报 `error: 'indeterminate' attribute does not take any arguments`）；ftlc 静默接受（连带参形式也收）。
- 反例 `neg_attr_arg.cpp`：`[[indeterminate(1)]] int x` → gcc cc=1、clang cc=0（未知属性忽略）、ftlc cc=0 → gcc≠clang，按口径不算 DIFF。
- `__has_cpp_attribute(indeterminate)`：ftlc=0、gcc=202403、clang=0（三方不一致，记入 note）。
- **结论**：正例三方一致 → **支持**。
- **FTM**：__has_cpp_attribute(indeterminate): ftlc=0, gcc=202403, clang=0（clang 23.1.7 未实现该属性）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
