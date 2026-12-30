# HP 验收 · C++26 lang batch-01 (task 01a2c4f9-e26d-726b-8f20-727edf7ccc3e, commit da8de1e)

- 15 features: 4 支持 / 11 DIFF (worker 报)
- HP 亲自复现（-std=c++26 -O0 (clang -std=c++2c)，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）:
  - P2621R3 不完整 UCN `\u004` in string: ftlc=0 gcc=1 clang=1 ✔ → **#1313** https://godbolt.org/z/3PPxW18x3
  - P1854R4 surrogate `\uD800`: ftlc=0 gcc=1 clang=1 ✔ → **#1314** https://godbolt.org/z/Mozrdv8sW
  - P2361R6 unevaluated string `L"wide"`: ftlc=0 gcc=1 clang=1 ✔ → **#1315** https://godbolt.org/z/of1f7ETx7
  - P2738R1 constexpr cast void*→char*: ftlc=0 gcc=1 clang=1 ✔ → **#1316** https://godbolt.org/z/6W93EWT7o
  - P2552R3/P2741R3 static_assert message `const char*`: ftlc=0 gcc=1 clang=1 ✔ → **#1317** https://godbolt.org/z/rKjbffbvq
  - P2169R4 dup `_` params: ftlc=0 gcc=1 clang=1 ✔ → **#1318** https://godbolt.org/z/z3x13zscz
  - P2308R1 A<{3}>: ftlc=1 gcc=0 clang=0（rejects-valid）✔ → **#1319** https://godbolt.org/z/xMh35dTK1
  - P2748R5 return ref to temp: ftlc=0(warn) gcc=1 clang=1 ✔ → **#1320** https://godbolt.org/z/1Peqj6Yes
- P2552R3 [[nodiscard(1)]] / [[deprecated(1,2)]] 与上轮 #1311（C++14 [[deprecated]] 参数约束）同族 → 不重复提，已给 #1311 留 comment 8209836604
- P2864R2 enum+float: ftlc warn / gcc warn / clang error → 非 ftlc-only 分歧（worker 已标 not DIFF），不提交
- 查重: 8 条均无精确命中（#1224/#361/#1254/#1246 同族已在正文注明关联）
- 结论: worker 交付真实，8 条新 issue #1313–#1320 关闭本条 + 1 条 comment。
