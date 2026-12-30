# N1836 等 — Type traits

**判定：支持**

- **规范**：N1836（C++0x 标准库 Type traits）+ N2240/N2244/N2255/N2342/N2984/N3142 后续修订；C++11 [meta]（20.9 Type traits）；cppreference `types/*.html`（`is_same`, `is_integral`, `is_convertible`, `is_base_of`, `is_constructible`, `is_trivially_copyable`, `is_standard_layout`, `is_polymorphic`, `is_empty`, `underlying_type`, `rank`, `extent`, `make_signed`, `decay`, `conditional`, `enable_if` …）。
- **为什么引入**：把类型计算（谓词 + 变换 + `integral_constant` 标签派发）标准化，支撑 `enable_if`/`conditional` 等模板元编程与 `is_trivially_copyable`/`is_standard_layout` 等语义谓词。
- **用例**：`case.cpp` —— 18 条 `static_assert` 覆盖谓词与变换，含 `enable_if` 重载分派 `pick(1)=1` / `pick(1.0)=2`、`underlying_type<enum class Color : unsigned char>`、`rank<int[2][3]>::value==2`、`extent<...,0>::value==2`、`std::conditional`。
- **实测**（-std=c++11 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run=0，md5 99bfba5b6880，三方 `1 2 1`。
- **判定：支持**。
