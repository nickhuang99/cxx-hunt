# HP 验收 · C++26 lib batch-03 (task 01a2c4f9-e9b3-7f35-be49-b87e55a7fce5, commit 6af6c4d)

- 20 features: 16 支持 / 2 ftlc-unsupported (generate_random, execution library) / 4 DIFF (含行5? 实际 4 条 DIFF: 行5? 见下)
  verdict 列: 支持16 (行1,2,3,4,8,11,12,13,14,15,16,17,18,19,20 —— 其中行7 行19 为 ftlc-unsupported) / DIFF 5 行? 复核: grep DIFF=4 条 (p2591r5 行5, p2248 行6, p2642 行9, p3029 行10) — 注: 行3 p2909r4 gcc=1 但 ftlc 实现了，worker 标支持 not_run。
- HP 亲自复现（-std=c++26 -O0，ftlc 0.5.5 / gcc 16.2.0）:
  - p2591r5 wstring + wstring_view: ftlc=1 gcc=0 → **#1348** https://godbolt.org/z/K4vzjjhnn
  - p2248r8 ranges::fill(v,{1,2}): ftlc=1 gcc=0 → **#1349** https://godbolt.org/z/sdjWoqqrP
  - p2642r6 layout_left_padded 缺失: ftlc=1 gcc=0 → **#1350** https://godbolt.org/z/5dTc6hve4
  - p3029r1 span CTAD integral_constant: ftlc=1 gcc=0 → **#1351** https://godbolt.org/z/P6aG7hW4c
  - p3029r1 的 mdspan 半边 = 已知 open #810 → 已在 #810 留 comment 8210933417（说明 span 半边另提）；#1351 正文注明
- 查重: 4 条无精确命中
- 结论: worker 交付真实，4 条新 issue #1348–#1351 + 1 comment 关闭本条。
