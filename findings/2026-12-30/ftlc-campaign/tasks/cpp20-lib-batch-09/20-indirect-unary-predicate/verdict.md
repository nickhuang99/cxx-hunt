# 20-indirect-unary-predicate — std::indirect_unary_predicate

**判定：支持**

- **feature**：std::indirect_unary_predicate · **paper**：P0896R4 + P2609R3 (DR, indirect-value-t) + P2997R1 (DR) · **cxx std**：C++20 · **page**：iterator/indirect_unary_predicate
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirect_unary_predicate.html；ISO [iterator.concept.indirectunarypredicate]`
- **为什么引入**：算法的一元谓词参数：F& 对 indirect-value-t<I> 与 iter_reference_t<I> 都要满足 predicate（返回 boolean-testable 且 copy_constructible<F>）。
- **用例**：`case.cpp` — positive: IsEven (vector iter + int*), ReturnsInt; negative: ReturnsVoid, ExplicitBool, NonCopyable(非 copy_constructible), std::less<int>
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `even_v=1 even_ptr=1 retint=1 retvoid=0 expbool=0 noncopy=0 less=0|r=1|` md5 a64b853e296615d823c54232ccda1d6d；ftlc out `even_v=1 even_ptr=1 retint=1 retvoid=0 expbool=0 noncopy=0 less=0|r=1|` md5 a64b853e296615d823c54232ccda1d6d
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
