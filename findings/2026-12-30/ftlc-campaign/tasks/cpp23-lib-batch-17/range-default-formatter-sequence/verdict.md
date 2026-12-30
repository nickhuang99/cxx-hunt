# range-default-formatter-sequence — 判定: 支持

**特性**：range-default-formatter<range_format::sequence> (P2286R8) | **page**：`utility/format/ranges formatter/range default formatter sequence`
**为什么引入**：default formatter for sequence ranges ([...] brackets, :n removes brackets, nested element spec, :s/:?s for element strings)
**引用**：cppreference 本地镜像 `en/cpp/utility/format/ranges_formatter/range_default_formatter_sequence.html` ; ISO 草案本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/` (P2286R8)

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode: `-std=c++23 -O0`; ftlc `FTLC_NOCACHE=1`; clang 用 libstdc++ 16.2.0 头（`-nostdinc++ -isystem .../16.2.0 ... -L.../lib64 -lstdc++`）

| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 7a3b1609a27195af00c42bc7ae83ee0e | `v=[1, 2, 3]~n=4, 5, 6~pad=[  1,   2,   3]~l=["x", "y"]~x=[1, 2, 3]~cs=abc~q="abc"~vb=[true, false]~` |
| clang 23.1.7 | 0 | 0 | 7a3b1609a27195af00c42bc7ae83ee0e | `v=[1, 2, 3]~n=4, 5, 6~pad=[  1,   2,   3]~l=["x", "y"]~x=[1, 2, 3]~cs=abc~q="abc"~vb=[true, false]~` |
| ftlc 0.5.5 | 0 | 0 | 7a3b1609a27195af00c42bc7ae83ee0e | `v=[1, 2, 3]~n=4, 5, 6~pad=[  1,   2,   3]~l=["x", "y"]~x=[1, 2, 3]~cs=abc~q="abc"~vb=[true, false]~` |


## 判定依据（支持）
- 三方 cc=0 rc=0 同输出（md5 7a3b1609a27195af00c42bc7ae83ee0e）；覆盖 `{}`（[1, 2, 3]）、`:n`（去括号）、嵌套元素 spec `{::>3}` / `{::x}`、string 元素默认加引号（["x", "y"]）、char 数组 `:s` → abc、`:?s` → "abc"、vector<bool>。
- 注：`{:?}` / `{:m}` 这类非法 range-type spec 在 ftlc 被接受，属 known #1250（batch-03 formatting-ranges 已提），本行不重复。
