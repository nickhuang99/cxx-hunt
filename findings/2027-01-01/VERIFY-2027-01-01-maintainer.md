# maintainer 通知记录（2027-01-01，只读轮询，仅知悉不代答）

轮询时间：2027-01-01T03:58Z（回合内只读 GET /notifications，unread 21，ftlc 5）。5 条 ftlc thread 已读标记（PATCH 已 read），下面记录内容；未做任何代答。

## ① #2072 — jrysana 2027-01-01T03:55:54Z（akbar1214 的 0.5.9 C++23 审计组 #041）
> For cpp_template_specialization_after_inst, C++23 [temp.expl.spec] explicitly waives the diagnostic requirement when the specialization declaration is unreachable at the earlier use that triggers instantiation. The program is ill-formed, but silent acceptance is permitted. The other examples still need independent review.

状态：open，comments 2（1 条 nickhuang99 2026-12-31T05:27:59Z，1 条 jrysana）。**仅知悉**（不是我们的 issue，是 akbar1214 的审计组）。

## ② #1283 — jrysana 2027-01-01T03:53:59Z（我们的）
> C++23 [res.on.headers] permits a library header to include other library headers. <coroutine> may expose std::terminate transitively. Portable callers should include <exception>, but this example cannot require the compiler to reject the call.

状态：closed completed，closed_by jrysana 2027-01-01T03:53:33Z?（实测 closed completed）。HP 实测旁证：`#include <coroutine>; int main(){ std::terminate(); }` 在 ftlc 0.5.11 与 g++ 16.2 均 rc=0（不支持「必须拒绝」），故 maintainer 定为 documented/不要求诊断成立。

## ③ #1860 — jrysana 2027-01-01T03:53:19Z（bedair81 的）
> C++23 [headers] permits <cstdlib> to provide std::abs without declaring ::abs. The example relies on optional global exposure. A direct call to std::abs(-3) tests the portable interface.

状态：closed completed。HP 实测：`#include <cstdlib>; int main(){ return std::abs(-3); }` ftlc 0.5.11 rc=0、g++16.2 rc=0。

## ④ #1854 — jrysana 2027-01-01T03:55:25Z（我们的）
> C++23 [alg.sorting.general] applies the BinaryPredicate requirements to Compare. Under [algorithms.requirements], the comparison must also work with a corresponding possibly const element. The conversion here cannot be called on const sample. Could we retest with operator const span&() const?

状态：closed completed（closed_by jrysana 03:55:25Z）。HP 实测：按建议把转换函数改成 `operator const span&() const` 后，ftlc 0.5.11 rc=0、g++ 16.2 rc=0 —— 即原 issue 的 non-const 转换在 `const sample` 下不可用，maintainer 的论点成立，原 issue 不成立。

## ⑤ #1848 — jrysana 2027-01-01T03:53:33Z（我们的）
> Under C++23 [namespace.std]/6, attempting to form a pointer to a standard library function without an addressable designation has unspecified behavior and may be ill-formed. This stream inserter has no such designation. A wrapper that calls the operator avoids the issue.

状态：closed completed（closed_by jrysana 03:53:33Z）。**仅知悉**；标准 [namespace.std]/6 的 addressable designation 论点我方接受，不再争。

---

结论：5 条全部仅记录，未代答；#1854 的 retest 建议我方本地已实测（const 版本两家 rc=0），确认 maintainer 论点成立（原例 non-const 转换在 const 元素上不可调）。

---

# 2027-01-01T04:32Z 轮（jrysana 批量 close，unread ftlc 4 → 已读标记 0）

jrysana 在 04:32:24–04:32:37Z 用**同一段模板话**关闭 4 条（closed completed, closed_by jrysana）：
> The behavior in this example is either permitted by the standard or outside its guarantees. We don't intend to guarantee compatibility with GCC or Clang in such cases. Closing as out of scope. Thanks for the report!

| issue | 作者 | 我们的评论 | 关闭时间 |
|---|---|---|---|
| #1878 `sizeof(std::optional<I>)` compiles for incomplete I | bedair81 | 8238669592（nickhuang99 复现评论） | 04:32:36Z |
| #1496 `std::set<int>::emplace("text")` accepted | nickhuang99（我方） | 8267674933（0.5.10 复测） | 04:32:34Z |
| #2181 user-declared `std::get` in namespace std ignored | nickhuang99（我方） | 8248435890（0.5.9 复现） | 04:32:32Z |
| #1702 own `sqrtf`/`fabsf`/`floor`/`copysign` with `__builtin_` | bedair81 | 8233169861（0.5.8 复现） | 04:32:24Z |

**处理**：仅知悉，不代答（按 §26 对外反馈纪律 + PM 2026-12-31 裁定「不多轮攀附」）。其中我方 2 条（#1496、#2181）被定性 "out of scope, don't intend to guarantee compatibility with GCC/Clang" —— 属维护者明确表态（by design 类），**同族不再新发此类 issue**（注：这类「ftlc 接受但 gcc/clang 拒」的诊断缺失类报告，维护者今天起统一回 out-of-scope；后续报 bug 优先报 wrong-code/ICE 类）。

---

# 2027-01-01T04:48Z 轮（jrysana 再关 2 条，unread ftlc 2 → 已读标记 0）

| issue | 标题 | 作者 | 关闭 | 关闭评论 |
|---|---|---|---|---|
| #1804 | Wrong code: pointer to empty struct moves by 1 byte in C although sizeof 0 | bedair81 | 04:47:57Z closed completed | jrysana（04:48:20Z 通知）：已 close completed |
| #1697 | range-based for over size-0 array runs once per element | bedair81 | 04:47:55Z closed completed | jrysana：「Closing in favor of #1586, where we'll track compatibility with zero-sized structures and arrays」 |

**处理**：仅知悉不代答。#1697 明确说归到 #1586（zero-sized struct/array 兼容性跟踪 issue）下 —— 说明 zero-size 类是维护者在单一 issue 跟踪的族，后续不要再开同族 issue。
