# HP 验收 · cpp17-lib-batch-16（task 01a2c666-5b23-7011-a2cd-295fce0ede8c，C++17 chrono+memory 20 成员）

- 20 成员：14 支持 + 6 DIFF（01/02/03 duration floor/ceil/round → known #1044；04 duration abs(unsigned) → known #997 §3；14 scoped_allocator_adaptor → known #1390）→ **1 条新 issue #1579**
- HP 亲测（-std=c++17 -O0，0.5.5 / 0.5.6 / gcc 16.2 / clang 23.1.7）13-time_point_cast repro_min.cpp：ftlc 0.5.5=1、0.5.6=1（`tcast_int_valid=1`），gcc=0、clang=0（`tcast_int_valid=0`）→ time_point_cast 无 ToDuration 约束，[time.point.cast]/1 → **#1579**（godbolt v1fPYj77T）
- 查重：#1044/#1142 body 均不含 time_point_cast（API 回读确认），故另立一行
- 备注：worker 曾把结果提交到仓库根 tasks/ 目录（应为 findings/.../tasks/），已 git mv 归位
