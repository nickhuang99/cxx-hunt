# 19-indirectly-unary-invocable — std::indirectly_unary_invocable / std::indirectly_regular_unary_invocable

**判定：支持**

- **feature**：std::indirectly_unary_invocable / std::indirectly_regular_unary_invocable · **paper**：P0896R4 + P2609R3 (DR, indirect-value-t) + P2997R1 (DR) · **cxx std**：C++20 · **page**：iterator/indirectly_unary_invocable
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirectly_unary_invocable.html；ISO [iterator.concept.indirectunaryinvocable]`
- **为什么引入**：一元可调用对象作用在「迭代器所引用的类型」上：要求 F& 对 indirect-value-t<I> 与 iter_reference_t<I> 均可调用，且两结果 common_reference_with；regular 版再要求 regular_invocable。
- **用例**：`case.cpp` — positive: &square, lambda; negative: ValRefDiff (int vs long), NonInv; reg_lam=1
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `fn=1 lam=1 valrefdiff=0 noninv=0 reg_lam=1 reg_valrefdiff=0|res=6|` md5 ff802180736ad254b3be5dd34e8e378d；ftlc out `fn=1 lam=1 valrefdiff=0 noninv=0 reg_lam=1 reg_valrefdiff=0|res=6|` md5 ff802180736ad254b3be5dd34e8e378d
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
