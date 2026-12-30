# constexpr-bitset — 判定: 支持

**特性**：P2417R2 | constexpr bitset operations。**paper**：P2417R2。
**为什么引入 / 规范**：read: cppreference cpp/utility/bitset; why: bitset usable in constexpr. static_assert on set/test/count/flip/shift/to_ulong: 3-way cc=0 md5 339c23e82ff236f9879a0fe8ad920f38. Note __cpp_lib_constexpr_bitset UNDEF ftlc vs 202202L gcc/clang (known #701).

**case.cpp**：constexpr-bitset/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 339c23e82ff236f9879a0fe8ad920f38 |
| clang 23.1.7 | 0 | 0 | 339c23e82ff236f9879a0fe8ad920f38 |
| ftlc 0.5.5 | 0 | 0 | 339c23e82ff236f9879a0fe8ad920f38 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：支持**
