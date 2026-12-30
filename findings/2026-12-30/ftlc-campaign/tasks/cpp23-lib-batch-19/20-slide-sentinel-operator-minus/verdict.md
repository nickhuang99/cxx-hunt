# 20-slide-sentinel-operator-minus — 判定: 支持

**特性**：operator- (slide_view::sentinel)（C++23）。**paper**：P2442R1。**page**：`ranges/slide view/sentinel/operator-`（本地 cppreference 镜像 `en/cpp/ranges/...`）
**为什么引入**：distance between slide_view::iterator and its sentinel, requires sized_sentinel_for<sentinel_t<V>, iterator_t<V>>
**环境**：env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
**口径**：mode: -std=c++23 -O0; FTLC_NOCACHE=1 for ftlc; clang23 uses libstdc++ 16.2.0 headers (-isystem .../16.2.0 ... -L.../lib64 -lstdc++)

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 5c310adadf667c5cd8f8a33de88202ce | `ra=1 common=0 ss=1~it_minus_se=-5 se_minus_it=5 eq=0~it2_minus_se=-4~last_minus_se=-1 end_eq=1 rewind_se=1~` |
| clang 23.1.7 | 0 | 0 | 5c310adadf667c5cd8f8a33de88202ce | `ra=1 common=0 ss=1~it_minus_se=-5 se_minus_it=5 eq=0~it2_minus_se=-4~last_minus_se=-1 end_eq=1 rewind_se=1~` |
| ftlc 0.5.5 | 0 | 0 | 5c310adadf667c5cd8f8a33de88202ce | `ra=1 common=0 ss=1~it_minus_se=-5 se_minus_it=5 eq=0~it2_minus_se=-4~last_minus_se=-1 end_eq=1 rewind_se=1~` |

**判定依据**：三方 compile rc=0、run rc=0、stdout 逐字节一致（md5 5c310adadf667c5cd8f8a33de88202ce）。用例覆盖正例 + 边界（空/单元素/末块不足/非 common base/空视图等见 case.cpp）。

**判定：支持**
