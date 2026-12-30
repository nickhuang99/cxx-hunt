# 06-n3655-transformation-alias-templates — DIFF

**feature**：Alias templates for transformation traits · **paper**：N3655
- **规范/为什么引入**：N3655 为 14 个变换 trait 增加 `_t` 别名模板（`remove_const_t`、`add_lvalue_reference_t`、`make_signed_t`、`make_unsigned_t`、`remove_extent_t` 等，C++14）。cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/make_signed.html`、`make_unsigned.html`。
- **用例**：`case.cpp`：14 个别名逐一 `is_same` 断言（含 `add_lvalue_reference_t<void> == void`、cv 组合）→ 三方 cc=0, run=0，md5 `05f6db151f49dfc7ce4ed030bb5b816a` 全 1 一致；FTM `__cpp_lib_transformation_trait_aliases=201304L` 三方一致。正向 **支持**。
- **探针（DIFF 所在）**：
  - `min/min_make_unsigned_float.cpp`：`sizeof(std::make_unsigned_t<float>)` — gcc=clang **cc=1**（`__make_unsigned_selector<float>` 不完整），**ftlc cc=0，输出 `4`**（`make_unsigned<float>::type = float`）。
  - `min/min_make_signed_bool.cpp`：`std::make_signed_t<bool>` — gcc=clang **cc=1**，**ftlc cc=0，输出 `0`**（`make_signed<bool>::type = bool`）。
  - 另 `make_signed_t<void>` / `make_unsigned_t<void>` 同样 ftlc 收（`aa`：ftlc 输出 `1 1 1`，gcc/clang cc=1）。
  - **模式/边界**：cppreference 原文「Otherwise, the behavior is undefined (until C++20) / the program is ill-formed (since C++20)」。在 `-std=c++14` 下是 UB（不要求诊断），但 ftlc 在 `-std=c++17/20/23` 下也照样接受（实测 gcc -std=c++20/23 cc=1，ftlc cc=0）——ftlc 按自带 C++23 语义编译，C++23 下这是强制 ill-formed 的程序被接受。
  - 源码定位：`src/rt/prelude/type_traits.hpp:238-240, 255-257` — `__ftl_mk_sign<T>` / `__ftl_mk_unsign<T>` 主模板 `{ using type = T; }` 无条件给回 T，缺少对非整型/非枚举/void 的拒绝。
- **判定**：DIFF（gcc=clang 拒、ftlc 收）→ 候选 bug，见 `issue-draft.md`。
- **查重**：`dedup-search.txt`（`make_unsigned float` 0、`make_signed bool` 0、`transformation_trait_aliases` 0、`make_unsigned` 0、`make_signed` 0）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
