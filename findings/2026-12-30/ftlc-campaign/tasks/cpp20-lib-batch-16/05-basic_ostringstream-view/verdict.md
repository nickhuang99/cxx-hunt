# 05-basic_ostringstream-view — 支持

**Feature**: std::basic_ostringstream::view — P0408R7
**Why introduced**: P0408R7（Efficient Access to basic_stringbuf's Buffer）给 basic_stringbuf / basic_ostringstream 加 view()，无需拷贝 str() 即可得到底层缓冲的 string_view。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_ostringstream/view.html; ISO [stringbuf.members]

## 穿透性用例
- case.cpp（cppreference 例 + 边界）: stringstream 写出后读回再 view(); ostringstream(ate) 追加；istringstream view(); view() 是活视图（后续追加后 view 变长）；const 流可调；view()==rdbuf()->view()。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: 1) [69] n=69|2) [test1]|3) [-42] n=-42|4) v=[ab] now=[abcd] size=4|5) const=[abcd]|6) eq=1|

**Verdict: 支持** — 三方 md5 3fce1c9a4806 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
