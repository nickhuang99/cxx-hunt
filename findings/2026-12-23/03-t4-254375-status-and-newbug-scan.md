<!-- doc-class: normative -->
# 12-23 笔记 03：T4 —— #254375 状态核实 + 新 bug 扫描（27 用例 × 8 编译器）

## 一、#254375 状态（GitHub API 实测，2026-12-23 09:2x CST）
- state=open，comments=4，labels=[clang:frontend, accepts-invalid, lambda, diverges-from:gcc]。
- 最后一条评论仍是我 2026-12-20T06:17:14Z 的 version boundary 跟进；此后**无新评论**（无 maintainer 提问可回应）。
- 结论：本轮无可回应的新问题，维持监控（不缠斗）。

## 二、新 bug 扫描（27 用例，8 编译器，-std=c++20 -fsyntax-only）
用例覆盖：consteval/NTTP 聚合（s01）、requires 内 lambda 捕获约束变量（s02/t1-t5/u1-u4/v1-v1c）、模板模板参数 alias（s03/s06/s13）、deducing this（s04）、structured binding（s05/s07/s08/s09）、coroutine（s10）、tuple-like 展开（s11）、friend consteval（s12）、constexpr 局部（s14）、成员 constexpr（s15）、concept 内 lambda 族（w1）。

数字：`newbug-scan-matrix8-2026-12-23.tsv` 27 用例 × 8 = 216 格。
- **最新版本对照（gcc16.2 vs clang23.1.7）分歧 = 0 条**；全部差异只在旧版本上出现：
  - t1/u2/v1/v1b/v1c（requires(T t) 体内 lambda 引用 t）：gcc11=1、clang13/17=1，而 gcc14/15/16、clang22/23 = 0 → 旧版差异，新版已一致接受，不构成本轮候选。
  - t2（`[t]{}` 简单捕获）：gcc11/14/15/16=0，clang13=1，clang17/22/23=0 → 仅 clang13 一处旧版差异。
  - s10（<coroutine>）：clang13=1，其余 7 家=0 → 已记录的环境互斥（libstdc++-11 与 clang13 的 `__cpp_impl_coroutine` 判定）。
- 差异检查脚本：`awk -F'\t' 'NR>1 { if ($5 != $9) print }'`（列 5=gcc16.2，列 9=clang23.1.7）→ 空输出（已实测）。
- 对照 ISO 原文（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/`）：
  - [expr.prim.lambda.capture]/3 要求 capture-default 或 simple-capture 的 lambda 必须位于 block scope（无 block scope 则是 error）。
  - [expr.prim.req]/1 simple-requirement 是 unevaluated operand。
  - [expr.prim.lambda.capture]/7–9 对 potentially references 的规定在 requires 里的 lambda 引用约束形参时，各版本实现不一致（这也是 clang issue #96408 open 的同一族；不是本轮新发现）。
- 上游查重：LLVM issues 搜 "constraint variable" 48 条、"lambda requires capture local variable" 14 条，命中 #96408（open，[x=t] init-capture 在 requires 里，clang 拒绝）——本方 t1 属同一族旧版差异，**不提交新 issue**；GCC Bugzilla 搜 "requires lambda capture" 命中 123670 NEW / 99743 UNCONFIRMED（已存在，非本轮新）。

## 三、结论
- 本轮新 bug 扫描 **0 个新候选**（最新版本 0 分歧；旧版差异已有上游 issue 覆盖）。
- #254375 维持 open 监控。
- T4 两项按 PM 口径完成。
