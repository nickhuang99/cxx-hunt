# 15-feature-test - feature test

**判定：DIFF**

- **feature**：feature test（P0096R5）
- **page**：cppreference `en/cpp/feature_test.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html`
- **标准**：-std=c++20 -O0（三方一律）

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 0 | 0 | ea57527496a2 | `hi_version=1\nattr_nodiscard=201907\nattr_maybe_unused=201603\nattr_likely=201803\nattr_deprecated=201309\nattr_no_unique_address=201803\nattr_likely_exp=201803\nhas_c` |
| clang | 0 | 0 | ea57527496a2 | `hi_version=1\nattr_nodiscard=201907\nattr_maybe_unused=201603\nattr_likely=201803\nattr_deprecated=201309\nattr_no_unique_address=201803\nattr_likely_exp=201803\nhas_c` |
| ftlc | 0 | 0 | fac0b7206219 | `hi_version=1\nattr_nodiscard=201907\nattr_maybe_unused=201603\nattr_likely=201803\nattr_deprecated=201309\nattr_no_unique_address=201803\nattr_likely_exp=201803\nhas_c` |
- **三方同输出**：false
- **DIFF 取证**：另见 `repro_min.cpp`（最小复现）、`dedup-search.txt`（GitHub 查重记录）、`issue-draft.md`（判定：是否 known #N / NEW 候选）。
- **备注**：feature_test page: __has_include(<version>), __has_cpp_attribute(nodiscard/maybe_unused/likely/deprecated/no_unique_address/fallthrough), __cplusplus, __cpp_inline_variables/__cpp_char8_t/__cpp_impl_coroutine/__cpp_consteval presence. DIFF: __cplusplus=202302L in ftlc vs 202002L in gcc/clang under -std=c++20 -> known #1619 (filed from lib-081/02-header, NOT a new issue); FTM value differences known #701; repro_min.cpp + dedup-search.txt + issue-draft.md (marked known).
- **环境**：ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；中间文件只在 mktemp 沙盒。
