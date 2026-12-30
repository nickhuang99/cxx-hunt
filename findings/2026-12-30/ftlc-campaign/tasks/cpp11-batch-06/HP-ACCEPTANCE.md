# HP 验收 · cpp11-batch-06（task 01a2c583-f08e-7932-bf83-da1613c55fa3）

- 20 成员（浮点环境 + 19 个 <random>）：13 支持 + 7 DIFF
- HP 亲测（-std=c++11 -O0）各 DIFF 的最小 repro：
  - discard-block probe_invalid_params → ftlc=0 gcc=1（known #1002 item4）
  - independent-bits probe_invalid_params → ftlc=0 gcc=1（#1002 item5）
  - shuffle-order probe_invalid_params → ftlc=0 gcc=1（#1002 item3）
  - linear-congruential probe_invalid_params → ftlc=0 gcc=1（#1002 item2）
  - subtract-with-carry min_repro_invalid_lags → ftlc=0 gcc=1（known #1141）
  - random-device min_repro_copy → ftlc=0 gcc=1（known #1080 item3）
  - mersenne-twister probe_narrow → 两者都 cc=0；运行输出 ftlc `max=65535 63611 ...` vs gcc `max=255 130 108 ...`（known #1080 item1）
- 现查 GitHub：#1002 open（三处 item）、#1080 open（三处 item）、#1141 open → **全部 known，不新开 issue**
- 结论：worker 交付真实；0 新 issue。
