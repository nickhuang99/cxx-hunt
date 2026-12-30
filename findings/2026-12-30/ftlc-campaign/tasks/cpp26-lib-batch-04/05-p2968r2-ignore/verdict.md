# 05-p2968r2-ignore — 判定: 支持

**特性**：P2968R2 (DR11) Formal specification of the type of std::ignore
**为什么引入**：正式规定 std::ignore 的类型与行为（constexpr、可赋值任意类型、返回 const ignore-type&），不再依赖 exposition-only 描述；DR 回溯到 C++11/14。
**规范 / 文档**：cppreference local: en/cpp/utility/tuple/ignore.html（DR 表 P2968R2）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/（utility.syn/元组库）。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`std::ignore = 42`、赋 const int、`std::tie(std::ignore, x) = tuple{1,2}`、`constexpr auto r = (std::ignore = 5)`、`is_reference_v<decltype(std::ignore)>`、`is_const_v<remove_reference_t<...>>`、`is_class_v<...>`。**三方 cc=0 输出 `2 0 1 1` 同 md5 a25d2d8f29b47a019437ab2b86a9dbfb**（gcc/clang/ftlc/clangctl 全同）。
- **FTM**：无（cppreference 该特性无 feature-test macro）。
- **判定依据**：三方一致 → 支持。

**判定：支持**
