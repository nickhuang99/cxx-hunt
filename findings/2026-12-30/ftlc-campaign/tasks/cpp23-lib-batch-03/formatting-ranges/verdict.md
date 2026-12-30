# formatting-ranges — 判定: DIFF

**特性**：P2286R8 | range formatter: {} / {:n} / {:s} / {:?s} / {:m} / {:::X}。**paper**：P2286R8。
**为什么引入 / 规范**：read: cppreference cpp/utility/format/range_formatter (refs [format.range.formatter] local ISO format.range.formatter.html); why: format ranges with brackets/options. Positive case 3-way cc=0 md5 85eb0f5df8484625ee34d90405ebe282 ({} {:n} on vector, format of vector<string>), and {:s} {:?s} {:::X} {:n:_^4} on array match 3-way. DIFF: ftlc ACCEPTS ill-formed range-type specs: `std::format("{:?}", std::vector<int>{1,2})` and `std::format("{:m}", std::vector<int>{1,2})` -> ftlc cc=0 rc=0 prints [1, 2]; gcc16 & clang23 reject at compile (consteval: "'?' is allowed only in combination with 's'" / 'm' requires pair or tuple size 2). refs: [format.range.formatter]/2 range-type m s ?s, Table 115. repro: repro_bad_format_spec.cpp + bug-{1,2}. Also __cpp_lib_format_ranges UNDEF ftlc vs 202207L (known #701).

**case.cpp**：formatting-ranges/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 85eb0f5df8484625ee34d90405ebe282 |
| clang 23.1.7 | 0 | 0 | 85eb0f5df8484625ee34d90405ebe282 |
| ftlc 0.5.5 | 0 | 0 | 85eb0f5df8484625ee34d90405ebe282 |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**判定：DIFF**
