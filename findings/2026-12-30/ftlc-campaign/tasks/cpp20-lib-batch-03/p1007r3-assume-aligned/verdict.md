# p1007r3-assume-aligned — std::assume_aligned() (P1007R3)

**判定：DIFF**（正例三方一致；负例探针 ftlc 接受 N 非 2 的幂，新候选）

- **规范**：cppreference `memory/assume_aligned.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/ptr.align.html` §5 `Mandates: N is a power of two`；P1007R3。
- **为什么引入**：让库/用户告知编译器指针至少 N 字节对齐，以启用对齐向量 load/store（SIMD）。
- **正例**：case.cpp：`operator new(64, align_val_t{64})` 得到 64 对齐内存，`std::assume_aligned<64>(p)` 返回值与原指针相等且对齐；三方 cc=0 run_rc=0，stdout md5 0d4ccda3a9fd03b8253494a4cd86bc33 一致（`same=1 aligned=1`）。
- **边界/负例（DIFF）**：`neg_align3.cpp`：`std::assume_aligned<3>(&x)`（及 `<0>`、`<6>`）—— N 非 2 的幂违反 ISO Mandates；libstdc++ 用 static_assert(has_single_bit(N)) 拒绝，gcc 16.2.0 cc=1、clang 23.1.7 cc=1（`has_single_bit(3UL)`），ftlc 0.5.5 cc=0（无诊断）。见 `issue-draft.md` / `dedup-search.txt`。
- **FTM**：`__cpp_lib_assume_aligned` 三方同为 201811L。
- **结论**：DIFF（ftlc 缺 N 为 2 的幂的 Mandates 检查）。
