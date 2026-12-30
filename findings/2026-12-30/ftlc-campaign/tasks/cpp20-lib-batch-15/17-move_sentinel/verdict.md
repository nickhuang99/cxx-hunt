# 17-move_sentinel — std::move_sentinel

**判定：支持**

- **feature**：std::move_sentinel · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/move_sentinel
- **规范**：cppreference 本地 `cppreference cpp/iterator/move_sentinel.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：move_iterator 的哨兵适配器：包装任意 semiregular S，提供与 move_iterator 的 operator== 和 sized 的 operator-。
- **用例**：`case.cpp` — sentinel_for/sized_sentinel_for/semiregular 均成立；运行期 n=4 dist=4 base 一致
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 022ce27c7fe60a939ca54b930d1c3b9d，输出 `n=4 eq=0 dist=4 base_ok=1 cti=0|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
