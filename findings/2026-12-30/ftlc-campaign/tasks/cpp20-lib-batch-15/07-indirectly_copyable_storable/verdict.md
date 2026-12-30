# 07-indirectly_copyable_storable — std::indirectly_copyable_storable

**判定：支持**

- **feature**：std::indirectly_copyable_storable · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/indirectly_copyable_storable
- **规范**：cppreference 本地 `cppreference cpp/iterator/indirectly_copyable_storable.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：在 indirectly_copyable 之上要求经中间对象拷贝：Out 可写 iter_value_t<In> 的 4 种 cv/引用形式且 copyable。
- **用例**：`case.cpp` — positive: int*->int*; negative: int*->const int*; NoCopyIt（value_type 不可拷贝）= 0
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 bab19663135dad85c113f2122905013c，输出 `pi=1 pc=0 nocopy=0|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
