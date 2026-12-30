# 13-indirect_result_t — std::indirect_result_t

**判定：支持**

- **feature**：std::indirect_result_t · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirect_result_t
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirect_result_t.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：取得「用 F 调用各迭代器解引用结果」的结果类型：invoke_result_t<F, iter_reference_t<Is>...>，带 indirectly_readable/invocable 约束。
- **用例**：`case.cpp` — cppreference 例子 5 例（const int*→long, move_iterator→int, const Fn+2→short, float*→int&, int**→void）+ identity/NoInv 探测
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 63c60c640496f778a92628aabc7d7301，输出 `cint=1 mv=1 cfn=1 cfloat=1 pp=1 noptr=1 noinv=0|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
