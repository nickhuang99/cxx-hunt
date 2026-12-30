# 05-is-integer-like — is-integer-like / is-signed-integer-like (exposition-only)

**判定：支持**

- **feature**：is-integer-like / is-signed-integer-like (exposition-only) · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/is-integer-like
- **规范**：cppreference 本地 `cppreference cpp/iterator/is-integer-like.html；ISO [iterator.concept.winc]（__is_integer_like / __is_signed_integer_like 为 exposition-only）`
- **为什么引入**：区分「整数型」与「可作 difference_type 的整数型」：weakly_incrementable 要求 iter_difference_t 是 signed-integer-like，bool 被显式排除。
- **用例**：`case.cpp` — observed via weakly_incrementable<IncT<D>>: int=1, unsigned=0, bool=0, long long=1, short=1, ptrdiff_t=1, float=0
- **实测**：gcc_cc=0 clang_cc=0 ftlc_cc=0；gcc out `signed_int=1 unsigned=0 bool=0 long_long=1 short=1 ptrdiff=1 float=0|` md5 d7aa0677d7a2e9605c9f62cd5e1d812c；ftlc out `signed_int=1 unsigned=0 bool=0 long_long=1 short=1 ptrdiff=1 float=0|` md5 d7aa0677d7a2e9605c9f62cd5e1d812c
- **三方同输出**：true
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 三方口径 `-std=c++20 -O0`（见 cmd.txt / result.txt）
