# HP 验收 · cpp26-lib-batch-05（task 01a2c583-f0bb-73a8-bb40-51f465b08eca，worker commit 见 cxx-hunt）

- 20 行：19 DIFF（全部 std::hash<std::chrono::X> P2592R3 缺失）+ 1 支持（formatter<weekday>）
- HP 亲测（-std=c++26 -O0）：
  - std::hash<std::chrono::day>{}（ftlc=1 `std::hash has no specialization for 'std::chrono::day'`，gcc 16.2.0=0）→ 与 #1342 同根因；#1342 现查 open、nickhuang99（我自己提的）标题即「C++26: std::hash has no specialization for std::chrono value classes (P2592R3, rejects-valid)」→ **known #1342, no new issue**
  - 07-formatter-chrono-weekday：ftlc=0 gcc=0 输出逐字相同 `a=[Wednesday] b=[Sun 7 0] c=[      Mon]`
  - FTM `__cpp_lib_chrono` 201907L vs 202306L = #701 家族，不重提
- 处置：无新 issue；按 PM 纪律「已有 issue 的同类扩充」可在 #1342 追加一条 comment 列全 19 个类型（待定，不缠斗）。
- 结论：worker 交付真实；0 新 issue。
