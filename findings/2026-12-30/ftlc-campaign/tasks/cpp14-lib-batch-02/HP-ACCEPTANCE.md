# HP 验收 · C++14 lib batch-02 (task 01a2c4f9-da65-78b4-8f14-50eaead01c69)

- 12 features: 8 支持 / 4 DIFF (worker 报)
- HP 亲自复现（/tmp/hpv，ftlc 0.5.5 + gcc 16.2.0 + clang 23.1.7, -std=c++14 -O0）:
  - 02 n3668 exchange: const int a; std::exchange(a,9) ftlc=0 gcc=1 clang=1 ✔；constexpr 例 ftlc=0 gcc=1 clang=1 ✔ → **#1304** godbolt https://godbolt.org/z/asKzY1sYs
  - 06 n3655 make_unsigned_t<float> ftlc=0(4) gcc=1 clang=1 ✔ → **#1305** https://godbolt.org/z/jjjqGdjo6
  - 12 n3887 tuple_element_t<0,std::string> ftlc=0(1) gcc=1 clang=1 ✔ → **#1306** https://godbolt.org/z/s9eaE569c
  - 04 n3670 get<T> SFINAE: HP 实测 min_get_sfinae.cpp ftlc=0 gcc=0 clang=0 三方一致（同输出 one=1 dup=0 none=0）→ **不是 DIFF**，不提交（worker 自己标 "candidate, HP to judge"，标准不要求 SFINAE 友好）
- 查重: 三条均 0 命中
