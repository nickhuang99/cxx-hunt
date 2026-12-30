# 16-unreachable_sentinel_t — std::unreachable_sentinel_t / std::unreachable_sentinel

**判定：支持**

- **feature**：std::unreachable_sentinel_t / std::unreachable_sentinel · **paper**：P0896R4 · **cxx std**：C++20 · **page**：iterator/unreachable_sentinel_t
- **规范**：cppreference 本地 `cppreference cpp/iterator/unreachable_sentinel_t.html`；ISO [iterator] 对应条款（P0896R4 引入）。
- **为什么引入**：空类型标签，表示无界区间的上界：与任何 weakly_incrementable 比较恒为 false，省掉每次循环比较。
- **用例**：`case.cpp` — eq/eq2=0；constexpr strlen（ranges::find with unreachable_sentinel）=19 与 find_first("unsigned short int","short")=9 都在 static_assert 里成立
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0；三方 run_rc=0，stdout md5 dfda8a0056b025b97587e72605adef79，输出 `eq=0 eq2=0 len=19 first=9|`。
- **FTM**：`__cpp_lib_concepts` ftlc=202002L vs gcc/clang=202207L；`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202110L（含 <iterator> 后 -dM 实测）；FTM 差异属 known #701（只记备注，不新报，不影响 verdict）
- **环境**：ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e) / Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-L3iAep
