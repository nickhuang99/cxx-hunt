# WAVE-1 seg 01 (lib-001..lib-013, 260 rows) — HP acceptance

Rows 260: 支持 150 / DIFF 57 / 拒绝 51 / ftlc-unsupported 2.
DIFF 57 分类：known（#1342 P2592R3 缺 14 行、#1345/#1350/#1352/#1353/#1354/#1357/#1358/#1339/#1239 等）+ **7 unique NEW candidates** 合并为 5 条 issue（HP 在 0.5.5 与 0.5.6 上都复跑）：
- #1620 constrained placeholder 未声明 concept-id 被接受（lib-001/01、02 同根）godbolt Ta6ME988c
- #1621 std::owner_hash / std::owner_equal 缺失（lib-002/10,11 + lib-009/04–11 共 10 行同根）q3WWhq5rP
- #1622 std::atomic_fetch_max/min 自由函数缺失（lib-002/14,15 + lib-004/20 + lib-005/01,03,04 同根）fsjGWcMEf
- #1623 std::projected_value_t 缺失（lib-003/06）4sdqoPj36
- #1624 std::submdspan_mapping_result 缺失（lib-003/18；与 #791 不同面）v6MKPjj6G
（每 slug 目录有 issue-filed.md 记录号与短链；短链已用 /api/shortlinkinfo 复核。）
