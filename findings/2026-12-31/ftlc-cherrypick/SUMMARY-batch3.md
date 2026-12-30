# FTLC cherry-pick 流水线 · 第三批（GCC offset 100–200 + LLVM offset 100–200）

时间：2026-12-31 06:5x–07:1x CST；ftlc 0.5.8 官方 x64（sha256 7a42053f…09efe13）；对照 g++ 16.2.0 + clang 22.1.8。
脚本同第二批 `batch2.py`（GCC 列表 `raw/gcc-list-frontend-2.json` offset 100；LLVM 列表 `raw/llvm-list-frontend-2.json` offset 100）。

## 数字
| 判定 | GCC 100（offset 100） | LLVM 100（offset 100） |
|---|---|---|
| NOCODE / NODATA | 52 + 3 | 16 |
| SAME | 6 | 19 |
| SAME-FAIL | 32 | 37 |
| AGREES-GCC | 0 | 1 |
| ACCEPTS-DIFF | 1 | 6 |
| ACCEPTS-INVALID | 3 | 17 |
| REJECTS-VALID | 0 | 1 |
| REJECTS-VALID-MAYBE | 3 | 3 |
| WRONG-OUTPUT | 0 | 0 |

## `-std=c++23` 三编译器复测（同第二批）
- GCC 候选 1 条（100037）→ 真分化 0：ftlc 接受、gcc+clang 拒的原因是抽取不完整（`always_int` 未定义，噪声）。其余为 clang-only 差（(0,0,1)=3、(1,0,1)=3）。
- LLVM 候选 26 条 → 复测分布 (0,1,1)=10、(0,0,1)=9、(1,1,0)=3、(0,0,-11)=3、(1,0,0)=1、(0,1,0)=1。
  - 真分化（ftlc 接受、gcc+clang 都拒）10 条：244855、244585、244189、244071、242842、241854、241610、240145、240105、239149。多数是 clang 断言/fuzzer 案例；**244585/244189/242842 等为非法 C/C++ 被 ftlc 接受**。
  - ftlc 拒而 gcc+clang 都过 1 条：245523（clang `volatile` 丢限定错误，ftlc 反而正确 → 非缺陷）。
- 已挑 2 条最干净提 ftlc issue（godbolt 短链进正文 + Dedup + comment）：
  - **#1849** `__attribute__((aligned(C::kAlign3)))` 用 private static constexpr 被接受 https://godbolt.org/z/f4nzf9v77（comment 8237146071）
  - **#1850** 匿名 struct 成员重声明类成员被接受 https://godbolt.org/z/e9coa93o9（comment 8237146966）
- 另从 Wesnoth 报告里未提的 4 条真 bug 中补提 1 条（第三方报告已复核未提的）：
  - **#1848** `&std::operator<<` 被拒 `use of undeclared identifier 'operator'` https://godbolt.org/z/6fq6PvE48（Wesnoth ban.cpp:648）
