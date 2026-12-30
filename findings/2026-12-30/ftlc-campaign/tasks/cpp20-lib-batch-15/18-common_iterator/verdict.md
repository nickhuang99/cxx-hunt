# 18-common_iterator — std::common_iterator

**判定：支持**

- **feature**：std::common_iterator · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/common_iterator
- **规范**：cppreference 本地 `cppreference cpp/iterator/common_iterator.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：把 iterator/sentinel 不同的 non-common range 适配成 common_range，作为旧式（要求 common_range）函数的桥。
- **用例**：`case.cpp` — input_or_output/forward_iterator/sentinel_for 均成立；运行期 sum=15 n=5 e-b=5
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 024ef01e3ed792ef7107b3a53d1d389f，输出 `sum=15 n=5 ge=5 base_ok=1 eq=1|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
