# p0962r1-range-for-begin-end — 判定: 支持

**feature**: DR11: Relaxing the range-for loop customization point finding rules
**paper**: P0962R1

**特性**：P0962R1（DR11）「Relaxing the range-for loop customization point finding rules」。**为什么引入**：只有成员 `end()`（无成员 `begin()`）时不再强制走成员解释，改为尝试 ADL `begin/end`；仅当成员 begin 与 end 都存在时才用成员（cppreference `language/range-for.html` DR P0962R1；提案 P0962R1 原文）。

**case.cpp**：基类有成员 `int end() const` 无 begin，Range 提供 ADL `begin/end`，`for (int v : r)` 求和 =7 — 三方 cc=0 run=0，输出 `7`（md5 84bc3da1b3e33a18e8d5e1bdd7a18d7a）一致。

**反例 neg_member_end_only.cpp**（只有成员 end、无 ADL begin/end）三方都 cc=1 拒绝。

**判定：支持**。
