# HP 验收 · cpp23-lib-batch-13（task 01a2c5e9-bf46-7a75-bf86-2907dcf1b275，C++23 container 20 成员）

- 20 成员：17 支持 + 3 DIFF（2 根因）
- HP 亲测（-std=c++23 -O0，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 03-span/repro_min：ftlc 输出 `same_ci=0 same_cri=0` vs gcc `1 1` → 根因 known **#650**（span const_iterator 是 const int* 不是 std::const_iterator）→ 不重提
  - 08-queue-formatter/repro_min：ftlc=1 gcc=0 clang=0（gcc 打印 int=[[1, 2]]）→ **#1400**（P2286R8 容器适配器 formatter 缺失，godbolt 3s664P57c）
  - 10-std-formatter-queue：ftlc 输出 formattable=0 vs gcc=1 → 同根因并入 #1400
- 查重（API 现查）：formatter queue→1(#701 无关)；formatter<std::queue>→1(#701)；adapter formatter stack→0；P2286R8→#1383/#1384/#1363 不同缺陷
- 今日累计口径 API：见 ../../NUMBERING.md
- 结论：worker 交付真实；1 条新 issue（#1400），1 根因归 known #650。
