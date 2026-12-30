# 11-mergeable — std::mergeable

**判定：支持**

- **feature**：std::mergeable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/mergeable
- **规范**：cppreference 本地 `cppreference cpp/iterator/mergeable.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：归并算法的要求：两个 input_iterator 可拷贝进同一个 Out，且 Comp 对投影后的两者是严格弱序。
- **用例**：`case.cpp` — int*/int*/int*=1; Out=const int*=0; 成员投影=1; void 比较器=0
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 0de226e67e3012d8f8b64a8b13650fca，输出 `pi=1 pco=0 proj=1 badcmp=0|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
