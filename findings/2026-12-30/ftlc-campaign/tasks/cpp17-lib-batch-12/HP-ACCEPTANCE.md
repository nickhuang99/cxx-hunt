# HP 验收 · cpp17-lib-batch-12（task 01a2c5e9-eedf-7c0a-a6bb-73b1f8dfb3da，C++17 container 20 成员）

- 20 成员：3 支持 + 17 DIFF（4 根因：3 新 + 1 known）
- HP 亲测（-std=c++17 -O0，0.5.5 / 0.5.6 stage1 / gcc 16.2.0 / clang 23.1.7+gcc16头）：
  - 01/04/09/12 from_range 推导指南泄漏：ftlc=0 gcc=1 clang=1 → **#1413**（godbolt 8cnez9rss）
  - 02/05/07/10/13/20 异构 extract(K&&)（P2077R3）泄漏：ftlc=0 gcc=1 clang=1 → **#1414**（o1sY3PPMf）
  - 03/06/08/11/14 merge 无约束（不兼容 key_type 接受且真执行）：ftlc=0 gcc=1 clang=1 → **#1415**（nEPfje3P6）
  - 18 insert_or_assign 接受 const mapped_type：ftlc=0 gcc=1 clang=1 → **#1416**（sz9xne4q8）
  - 17 map 4 参推导指南缺失：ftlc=1 gcc=0 clang=0 → 同 **#1369**（set/multiset/multimap 同缺陷，已留评论 8215236902 补 map 例，eoaxGcr5q）
- 查重（API 现查）：from_range deduction guide→0；heterogeneous extract→0；merge incompatible key→0；insert_or_assign const→1(#1192 不同缺陷)；map deduction guide 4→#1369 + #4 无关
- 0.5.6 与 0.5.5 行为一致（全部 5 条复现同 5=0/6=0 或 5=1/6=1）
- 结论：worker 交付真实；4 条新 issue（#1413–#1416），17 条 DIFF 归 4 根因；第四波 8/8 验收收官。
