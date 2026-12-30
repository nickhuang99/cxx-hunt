# p0609r3-attributes-structured-bindings — P0609R3 Attributes for structured bindings (FTM)*

**判定：支持**

- **规范依据**：P0609R3（C++26）；ISO 草案 [dcl.struct.bind] / `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.deprecated.html`；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/structured_binding.html`（sb-identifier 可带 attribute-specifier-seq since C++26）、`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`（__cpp_structured_bindings 202403L）
- **为什么引入**：让 structured binding 的每个名字可以单独加属性（[[maybe_unused]] / [[deprecated]]），不必给整个声明加。
- `case.cpp`：`auto [a [[maybe_unused]], b] = std::pair{1,2};` 与 `auto [c [[deprecated("old")]], d] = std::pair{3,4};` 三方 cc=0、run_rc=0、stdout `1 2 3 4`（md5 `fe59a05ba880dc4ad0d50e7401b1648d`）一致。
- 反例 `neg_bad_attr_arg.cpp`：`auto [a [[nodiscard(1)]], b] = P{1,2};` gcc=clang=reject(cc=1)、ftlc cc=0——这是**标准属性参数不校验**的同一根因（已在 P2552R3 记 DIFF + issue-draft），本特性不另开；按口径本特性的正例三方一致 → **支持**，note 注明该副现象。
- FTM `__cpp_structured_bindings` ftlc=201606L（应 202403L，属 #701）。
- **结论**：**支持**。
- **FTM**：__cpp_structured_bindings: ftlc=201606L（gcc/clang=202403L）
- **实测矩阵**（-std=c++26 -O0，三方）：见 `result.txt`；命令见 `cmd.txt`。
