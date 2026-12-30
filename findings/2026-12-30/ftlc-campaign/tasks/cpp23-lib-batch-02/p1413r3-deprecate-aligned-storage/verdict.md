# p1413r3-deprecate-aligned-storage — Deprecating std::aligned_storage / aligned_union (P1413R3)

**判定：支持**

- **规范**：cppreference `types/aligned_storage.html`, `types/aligned_union.html`；P1413R3。
- **为什么引入**：弃用有缺陷的 aligned_storage/aligned_union（C++23 弃用，C++26 移除），引导用 alignas + byte 数组。
- **正例**：case.cpp：std::aligned_storage_t<16,8> 与 std::aligned_union_t<0,int,double> 仍可用（sizeof/alignof static_assert），placement new 后读回 42；三方 cc=0 run_rc=0 md5 a094a3f8f7037ab5679da26d1e2a15f1 一致（'buf=16 al=8 uni=8 val=42'）。
- **边界/负例**：无负例：C++23 下它们是 deprecated 而非 removed，合法使用是正例。
- **FTM**：无 FTM 宏。
- **结论**：支持 — 正例三方一致（deprecated 但保留）。
