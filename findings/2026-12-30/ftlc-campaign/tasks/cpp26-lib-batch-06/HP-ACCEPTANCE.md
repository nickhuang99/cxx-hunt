# HP 验收 · cpp26-lib-batch-06（task 01a2c644-6781-7867-a2e5-d8023266638b，C++26 thread/stop_token/rcu 20 成员）

- 20 成员：2 支持（08/19 stoppable-source 模型）+ 17 拒绝（三方一致未实现）+ 1 DIFF（09）→ **1 条新 issue #1577**
- HP 亲测（-std=c++26 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）：
  - 抽测 01-sync-wait、02-inplace_stop_token、10-rcu_obj_base、16-hazard_pointer_obj_base：ftlc=1 gcc=1 clang=1（三家一致拒绝，C++26 新特性未实现，非缺陷）
  - **#1577**（godbolt v1e4exPfz）：`[&]{}` / `[=]{}`（有 capture-default 但零捕获）被当 captureless 可转函数指针：`void (*fp)() = [&]{};` ftlc 0.5.5/0.5.6=0、gcc/clang=1；`std::stop_callback<void (*)()> cb(t, [&]{})` ftlc=0 gcc/clang=1；标准 [expr.prim.lambda.closure]/7 要求无 lambda-capture 才有转换函数，capture-default 属 lambda-capture
  - 查重：capture-default function pointer→0、"[&]{}"→0、stop_callback capture-default→0、lambda captureless→2(closed #448/#1)、lambda capture default [&]→5(#1222 不同规则)
- 结论：worker 交付真实；1 条新 issue #1577 正文含 godbolt 短链 + Dedup。
