# range_formatter — 判定: DIFF

**特性**：P2286R8「range_formatter」（C++23）
**为什么引入**：std::range_formatter<T> 是范围格式化的可复用部件：set_brackets/set_separator/underlying()，被 range formatter 与用户 formatter 共用；cppreference `cpp/utility/format/range_formatter`。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc FTLC_NOCACHE=1; clang linked against libstdc++ 16.2.0 headers (batch-04 recipe; `/usr/include/c++/11` has no <expected>/<print>/<stacktrace>/<spanstream>)

**正例 case.cpp**: `{}`/`{::d}`/`{:n}`/`{::02x}`/`{:n:_^4}`/`{::?s}` 于 array/vector/string-array，以及用 `range_formatter<int>` 作为成员的 `formatter<Wrap>`，`underlying()` 类型 `static_assert`。

**正例三方**：cc 全 0、run_rc 全 0、输出 md5 9febefc68f783921a2516bdc084ff47d 相同（10 行一致）。

**反例（repro_min.cpp）**：`std::range_formatter<NotFmt>`（NotFmt 无 formatter）与 `std::range_formatter<const int>`（违反 `same_as<remove_cvref_t<T>,T>`）— 标准要求该类模板有 `requires same_as<remove_cvref_t<T>,T> && formattable<T,charT>`。
- gcc 16.2.0 / clang 23.1.7：cc=1（`constraints not satisfied for class template 'range_formatter'` / `template constraint failure`）
- **ftlc：cc=0、run_rc=0、打印 `begin` / `accepted`**（`/tmp/rysana-os-ftlc-04df8fc/src/rt/prelude/format.hpp:571` 只有 `requires is_same_v<remove_cvref_t<T>,T>`，缺 `formattable<T,C>`；且 `const int` 亦未被 requires 拒）

**判定：DIFF — ftlc 接受违反类模板约束的 range_formatter 实例化**（两型各单独验过，不是 #410 static_assert 吞错）。
**查重**：`range_formatter` → #735/#770/#1250（均不同）；`range_formatter constraint` 0；`range_formatter formattable` 0 → 新 issue，见 issue-draft.md。
FTM: `__cpp_lib_format` ftlc 201907L vs 202304L、`__cpp_lib_format_ranges` 未定义（gcc/clang 202207L）→ known #701。

**判定：DIFF**
