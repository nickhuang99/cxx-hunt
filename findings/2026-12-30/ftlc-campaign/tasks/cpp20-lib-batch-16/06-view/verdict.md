# 06-view — 支持

**Feature**: std::basic_stringbuf::view — P0408R7
**Why introduced**: P0408R7 给 basic_stringbuf 加 view() 返回 underlying string 的 string_view（basic_ostringstream::view() 即 rdbuf()->view()），避免 str() 拷贝。
**Local sources**: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/basic_stringbuf/view.html; ISO [stringbuf.members]

## 穿透性用例
- case.cpp: stringbuf(out) 写后 view(); static_assert 返回类型 string_view 且 noexcept；继续写入后 view 反映增长；istringstream 视图==str()；wchar_t 的 wstringbuf::view() 返回 wstring_view。

## 三方结果 (-std=c++20 -O0)
| case | gcc cc/run | clang cc/run | ftlc cc/run | same out |
|---|---|---|---|---|
| case.cpp | 0/0 | 0/0 | 0/0 | true |

Stdout: v=[hello] size=5 eq=1|after_more=[hello world] sz=11|isview=[abc] eq_str=1|wv_size=4 w0=119|

**Verdict: 支持** — 三方 md5 5e792f628743 一致。

See result.txt for exact per-compiler stderr first line + md5s; cmd.txt for reproduce commands.
