# HP 验收 · cpp20-lib-batch-07（task 01a2c5a4-d273-746f-963b-7d97e0c969f7，C++20 <thread> 19 成员）

- 19 成员：18 支持 + 1 拒绝 + 0 DIFF + 0 unsupported
- 拒绝 1 条核对：10-never_stop_token 是 C++26 特性（P2300R10），-std=c++20 下三方一致（宏保护回退，输出 macro_absent md5 9ba1736d）→ 合理不是缺陷；注意该 feature 是清单里错标 C++20（应记 C++26，已在 case.cpp 注释注明）
- HP 抽测 5 例（-std=c++20 -O0 -pthread，ftlc / gcc 16.2.0，真跑）输出 md5 全同：
  - jthread 395e5280 / counting_semaphore 6b89c6f7 / latch 31272bb1 / barrier 78e05cd0 / nostopstate 64cffbe2
- 结论：worker 交付真实；0 新 issue。
