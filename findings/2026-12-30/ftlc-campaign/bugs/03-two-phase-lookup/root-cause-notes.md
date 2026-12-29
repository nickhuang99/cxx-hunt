# #1204 两阶段查找 根因定位（HP 2026-12-30 07:2x）

## 根因（已实测，含 trace）
1. **两阶段过滤在模板实例化时整个失效**：`two_phase_at` (sema_overload.cpp:3860) 第一行
   `if (pos_ >= first_pass_end_ ...) return UINT32_MAX;`。模板 body 是 lazy 解析（parse_lazy_body
   在文件末尾之后重解析），此时 pos_ >= first_pass_end_ 恒真 → 永远 early-return → late overload
   不过滤。（实测 trace：`TP_AT name=f pos=11302 fpe=11068` vs `name=g pos=11066 fpe=11051`。）
2. **ADL 判据把全局命名空间当成关联 ns**：`late_overload()` 里 `nss={0}, global_user=1`
   （trace 实测）→ f2 (template f(T*)) 被判 late=0 → 仍是候选。
3. `(f)(t)` 括号调用在 [basic.lookup.argdep] 下不发生 ADL（primary_parens_ 机制 parse_exprs.cpp:3885）；
   实例化时这层信息没传下来（adl_ 在 3932 行又被 `nss_.size()>1 ...` 收紧掉）。

## 部分补丁（0001-partial-two-phase-lookup.patch，2 文件 15 行）
· two_phase_at：pos_ >= first_pass_end_ 时用 `fn_->inst_of->seq`（模板定义点 seq）当 at；
· late_overload：非 ADL 调用时 late 一律 true（加 `adl_call_` 标志，在 call_overload_set_impl 入口从 adl_||adl 保存，RAII 恢复）。
实测：min.cpp #2→#1 ✓；function_template-36.cpp #2→#1 ✓；function_template-40.cpp #3→#1 ✓；51 train diffs=0。
**未解决**：function_template-44.cpp 应为 #2（无括号 ADL + 显式特化归属 #1）仍给 #3。

**结论：#1204 根因已定位（两层），补丁解决 3/4 用例；44 的显式特化归属是独立子问题，留给后续。**
