# HP 验收 · C++26 lang batch-02 (task 01a2c4f9-e2a6-7198-9709-ed362350f047)

- 14 features: 4 支持 / 1 ftlc-unsupported (module decl macro) / 8 DIFF (worker 报) + 1 gcc-only (P2963R3 fold constraints: gcc=1 clang=0 ftlc=1 → not ftlc-only)
- HP 亲自复现（-std=c++26 -O0 / clang -std=c++2c，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7）:
  - 01 删除析构函数使用被接受: ftlc=0 gcc=1 clang=1 → **#1321** https://godbolt.org/z/1aPjsvs48
  - 02 friend class A, B: ftlc=1 gcc=0 clang=0 (rejects-valid) → **#1322** https://godbolt.org/z/a4bjsK4b7
  - 06 constexpr placement new 透明可替换: ftlc=0 gcc=1 clang=1 → **#1323** https://godbolt.org/z/vr4e3erP9
  - 07 if (auto [ok]=r): ftlc=1 gcc=0 clang=0 → **#1324** https://godbolt.org/z/ohPhEx3e8
  - 09 delete 不完整类型: ftlc=0 gcc=1 clang=1 → **#1325** https://godbolt.org/z/7zPPYeMYf
  - 10 structured-binding pack in non-template: ftlc=0(rc3) gcc=1 clang=1 → **#1326** https://godbolt.org/z/539bz8hfK
  - 11 constexpr auto [x,y]=arr: ftlc=1 gcc=0 clang=0 → **#1327** https://godbolt.org/z/MMej9nvqb
  - 14 数组比较 in C++26: ftlc=0(warn) gcc=1 clang=1 → **#1328** https://godbolt.org/z/5bjMnEcda
- P2963R3 fold-constraints: gcc=1 clang=0 ftlc=1 → gcc/clang 分歧非 ftlc 缺陷，不提交
- 查重: 8 条无精确命中（#1249 union 默认析构、#359 pack indexing 均不同）
