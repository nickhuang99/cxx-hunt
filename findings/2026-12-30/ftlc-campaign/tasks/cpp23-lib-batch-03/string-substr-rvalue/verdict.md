# string-substr-rvalue — 判定: 支持

**特性**：P2438R2 | basic_string::substr() && overload。**paper**：P2438R2。
**为什么引入 / 规范**：read: cppreference cpp/string/basic_string/substr (word: rvalue overload returns by moving); why: avoid copy when substr on an rvalue string. std::move(s).substr(6) etc 3-way cc=0 md5 998a8bcdfa2f722b1f1c1df3bb8a9d3b (lvalue path too). EXTRA probe repro_mfp_substr.cpp (static_cast to && pointer-to-member) is a DIFF: gcc/clang cc=0 rc=0, ftlc cc=1 `error: cannot convert '(lambda)' to std::string (std::string::*)(...)` — general for std-lib member pointers (&std::string::append, &std::vector<int>::size also fail in ftlc, pm5/pm11); recorded in issue-draft.md, feature itself works.

**case.cpp**：string-substr-rvalue/case.cpp（正面用例，-std=c++23 -O0 三方）。

**三方实测**（完整输出见 result.txt）：
| 编译器 | compile rc | run rc | stdout md5 |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | 998a8bcdfa2f722b1f1c1df3bb8a9d3b |
| clang 23.1.7 | 0 | 0 | 998a8bcdfa2f722b1f1c1df3bb8a9d3b |
| ftlc 0.5.5 | 0 | 0 | 998a8bcdfa2f722b1f1c1df3bb8a9d3b |

**判定依据**：见上述 note（原始探测记录保存在 /home/nick/.gopi/sessions/01a2c43f-aa14-79b1-91f9-92c20f3e85ee / /tmp/ftlc-worker-b03 沙盒）。
**补充 DIFF（非特性本身）**：`repro_ext_member_ptr_diff.cpp` / `repro_ext_substr_member_ptr.cpp` —— 对标准库成员函数取地址转 pointer-to-member，gcc/clang cc=0、ftlc cc=1（`cannot convert '(lambda)'`），见 issue-draft.md。

**判定：支持**（主用例 3 方一致；该 DIFF 记在 issue-draft.md）
