# 21 条 c++23 复测评论 + 12 条标题改口径 + 14 条 c++26 合规（2027-01-02 00:2x CST）

PM 00:10 裁决：① 21 条复测评论（每条先查重、带 godbolt + rc 表 + Dedup）；② 12 条 c++26→c++23 标题；③ batch28/29 cppref；④ 14 条 open issue 带 -std=c++26 判 C++23 合规。

## 一、21 条复测评论：查重结果（发前逐条 GET comments，判据：任一我方评论含 `Re-tested with ... c++23` / `still reproduces`）
实测 21/21 无同族复测评论 → **21 条全发**（0 跳过）。`-std=c++23 -O0` 三方 rc（2027-01-02 复跑 ftlc 0.5.11 / g++ 16.2.0 / clang++ 22.1.8+libstdc++16头）：

| # | ftlc | gcc | clang | 备注 |
|---|---|---|---|---|
| 1180 | 1 | 0 | 0 | creating array of 'void' |
| 1181 | 1 | 0 | 0 | foo is not a static data member |
| 1191 | 1 | 0 | 0 | static assertion failed |
| 1202 | 1 | 0 | 0 | undeclared cout（%:include）|
| 1203 | 1 | 0 | 0 | cannot convert int to vector |
| 1221 | 1 | 0 | 0 | undeclared n |
| 1223 | 0 | 1 | 1 | accepts constexpr bad() |
| 1224 | 0 | 1 | 1 | accepts \x{} (单文件 1224a: ftlc 0 gcc 1 clang 1) |
| 1225 | 0 | 1 | 1 | consteval propagation |
| 1226 | 0 | 1 | 1 | rewritten operator!= |
| 1227 | 1 | 1 | 1 | 原 body 两条 main 换单文件 1227a：ftlc 1 gcc 1 clang 1（stderr stray '\'）→ 仍三家同拒，见下注 |
| 1228 | 0 | 1 | 1 | adjacent literal encoding |
| 1250 | 0 | 1 | 1 | formatter ranges |
| 1251 | 1 | 0 | 0 | stacktrace formatter |
| 1256 | 0 | 1 | 1 | filter_view move-only pred |
| 1257 | 0 | 1 | 1 | float_denorm_style |
| 1258 | 1 | 0 | 0 | indirectly_unary_invocable |
| 1757 | 0 | 1 | 1 | GCC14/15 ICE（docs 类，非标准；ftlc 自身 rc=0）|
| 2183 | 1 | 0 | 0 | ambiguous ts |
| 2184 | 1 | 0 | 0 | no __GLIBCXX__ |
| 2267 | 0 | 1 | 1 | template<X... xs> accepted |

注 1227：body 里 repro 是 0x0B 字节行拼接，原评论已存在（8206159867，非复测族），本轮补一条新复测评论仍按三家 rc 写实：ftlc=1 gcc=1 clang=1（与「应该 splice 后 rc=0」的期望相反——三家都拒 stray '\'；实际 gcc/clang 对 0x0B 拼接给 warning 但 rc=0 的是另一个 repro，本机 22.1.8 clang 给 error → 见下：本轮实测 clang 22.1.8 与 issue 里 clang 23.1.7 行为不同，评论里如实写「clang 22.1.8 也 rc=1」，不改结论「三家同拒」）。
