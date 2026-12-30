# HP 验收 · cpp17-lib-batch-10（task 01a2c5a4-c2c5-702f-bffc-790f7f32e78f，filesystem 剩余 20 成员）

- 20 成员：20 支持、0 DIFF、0 拒绝
- HP 亲测抽 4 个（-std=c++17 -O0，ftlc / gcc 16.2.0）结果一致：
  - 01-create_hard_link ftlc=0 gcc=0 md5 0e83bed4 两侧同
  - 11-remove-remove_all ftlc=0 gcc=0 md5 72478303 两侧同
  - 16-temp_directory_path ftlc=0 gcc=0 md5 cd1351c4 两侧同
  - 04-exists ftlc=0 gcc=0 md5 2dfe6da6 两侧同
- 与上一批 cpp17-lib-batch-05（filesystem 前 20 个）合起来 filesystem 全部 40 成员：36 支持 + 4 DIFF（#1364/#1365 已在 batch-05 提）
- 结论：worker 交付真实；0 新 issue。
