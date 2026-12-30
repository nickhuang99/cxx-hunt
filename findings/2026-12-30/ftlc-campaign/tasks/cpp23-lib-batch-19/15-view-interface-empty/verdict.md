# 15-view-interface-empty — 判定: 支持

**特性**：view_interface::empty（C++23）。**paper**：P0896R4 / LWG3715。**page**：`ranges/view interface/empty`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：default empty() using size()==0 when sized_range, else begin()==end(); LWG3715 extends to sized-only (non-forward) views
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | ebc01a8a570ec9677b2b646f44306ce2 | `sized_only_empty=1 nonempty=0 cppref=ok empty_vec=1 empty_view=1~` |
| clang 23.1.7 | 0 | 0 | ebc01a8a570ec9677b2b646f44306ce2 | `sized_only_empty=1 nonempty=0 cppref=ok empty_vec=1 empty_view=1~` |
| ftlc 0.5.5 | 0 | 0 | ebc01a8a570ec9677b2b646f44306ce2 | `sized_only_empty=1 nonempty=0 cppref=ok empty_vec=1 empty_view=1~` |

**判定依据**：三方 compile rc=0、run rc=0、stdout 逐字节一致（md5 ebc01a8a570ec9677b2b646f44306ce2）。用例覆盖正例 + 边界（空/单元素/末块不足/非 common base/空视图等见 case.cpp）。

**附注**：`__cpp_lib_ranges` ftlc=201911L vs gcc/clang=202302L（known #701，FTM 宏差，不报新 issue）；本轮 -dM -E 实测 ftlc 缺失 `__cpp_lib_ranges_starts_ends_with`/`__cpp_lib_ranges_filter`（同属 #701）。

**判定：支持**
