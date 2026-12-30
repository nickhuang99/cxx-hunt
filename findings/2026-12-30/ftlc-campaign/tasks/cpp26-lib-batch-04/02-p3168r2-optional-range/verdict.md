# 02-p3168r2-optional-range — 判定: 支持

**特性**：P3168R2 std::optional range support（C++26）
**为什么引入**：让 std::optional 成为 range（begin/end，iterator 为 contiguous_iterator，空 optional 是空 range）；方便直接 range-for / ranges 算法。
**规范 / 文档**：cppreference local: en/cpp/optional.html；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/optional.iterators.html；`__cpp_lib_optional_range_support` 202406L。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`std::optional<int> o{7}, e{}`；`for (int x : o)`、`std::ranges::empty(e)`、`std::ranges::distance(o)`。**gcc cc=0 run_rc=0 输出 `7 1 1`（md5 f0dafd74ee0012e621073c273ad7964f）；ftlc cc=0 同输出同 md5**；clang23(+/usr/include/c++/11) cc=1（旧 header 无 optional::begin）。
- **边界**：`o.size()` 不存在三方都拒（optional 是 range 但不是 sized_range，[optional.iterators] 只给 begin/end）→ 正确。
- **FTM**：`__cpp_lib_optional_range_support` ftlc 未定义、gcc 202406L（#701 家族）。
- **判定依据**：三方 rc 与输出一致（gcc=ftlc；clang header 旧）→ 支持。

**判定：支持**
