# 07-p3247r2-is_trivial-deprecated — 判定: 支持

**特性**：P3247R2 Deprecating std::is_trivial and std::is_trivial_v（C++26）
**为什么引入**：弃用 is_trivial/is_trivial_v（鼓励用 is_trivially_default_constructible_v&&is_trivially_copyable_v），不是移除。
**规范 / 文档**：cppreference local: en/cpp/types/is_trivial.html（标记 deprecated in C++26）；ISO /mnt/sda3/diabloforum/cxx-2026-12-02/depr.meta.types.html。

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
- **case.cpp**：`is_trivial_v<T>`、`is_trivial<T>::value`、int、非平凡类。**三方 cc=0 输出 `1 1 1 0` 同 md5 411e1aaffaef83b64dbda720d284fff2**。
- **deprecation 诊断**：gcc 16.2（gcc16 headers）在 `-std=c++26` 下报 warning `'std::is_trivial_v<T>' is deprecated: use 'is_trivially_default_constructible_v && is_trivially_copyable_v' instead`（headers/type_traits 有 _GLIBCXX26_DEPRECATED_SUGGEST）；`clangctl`(gcc16 headers) 同报 warning；clang23+/usr/include/c++/11 不报（旧 header 无 deprecated 属性）；**ftlc 0.5.5 不报任何警告**（无 deprecated 诊断）。三者都能编过运行同结果。
- **判定依据**：功能三方一致；缺 deprecation 警告为已有「ftlc 不报 deprecated 警告」家族（见 cpp17-lang-batch-01 n4266-attributes-ns-enum），不另开 DIFF → 支持。

**判定：支持**
