# flat-set — 判定: 支持

**特性**：P1222R4 | <flat_set>: flat_set/flat_multiset sorted contiguous adaptor。**paper**：P1222R4。
**为什么引入 / 规范**：read: cppreference cpp/container/flat_set + cpp/header/flat_set; why: cache-friendly sorted container adaptor over a contiguous container (vector). libstdc++ 15 marks it; gcc16/clang23(gcc16 headers) & ftlc compile+run identical (md5 43d71b9bcfdc1d192b11a288058b96cb). Note: __cpp_lib_flat_set UNDEF in ftlc vs 202511L gcc/clang (known #701). lvalue extract() rejected by all 3 (only &&); std::move(s).extract() sorted OK.

**case.cpp**：flat-set/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 43d71b9bcfdc1d192b11a288058b96cb |
| clang 23.1.7 | 0 | 0 | 43d71b9bcfdc1d192b11a288058b96cb |
| ftlc 0.5.5 | 0 | 0 | 43d71b9bcfdc1d192b11a288058b96cb |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
