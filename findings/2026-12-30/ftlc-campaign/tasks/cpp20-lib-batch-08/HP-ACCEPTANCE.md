# HP 验收 · cpp20-lib-batch-08（task 01a2c5c6-7ec9-75ec-89c2-00c3fade77cd，C++20 chrono 20 成员）

- 20 成员：19 支持 + 1 DIFF
- HP 亲测（-std=c++20 -O0，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 02-clock_cast/repro_min.cpp（src 同时有 to_sys+to_utc、dst 同时有 from_sys+from_utc）：ftlc=0（运行打印 0）gcc=1 clang=1 → **#1401**（[time.clock.cast.fn]/2 唯一最佳转换 mandate 未查，godbolt 6K5vqrf55）
- 查重（API 现查）：clock_cast=0 / clock_time_conversion=0 / P1466R3=0
- 结论：worker 交付真实；1 条新 issue（#1401）。第三波 8/8 验收收官：新 issue 15 条（#1385-#1387,#1390-#1394,#1396-#1401）。
