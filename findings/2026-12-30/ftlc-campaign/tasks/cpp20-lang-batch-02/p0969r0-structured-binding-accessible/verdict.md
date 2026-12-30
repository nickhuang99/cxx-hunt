# p0969r0-structured-binding-accessible — 判定: DIFF

**feature**: DR17: Allow structured bindings to accessible members
**paper**: P0969R0

**特性**：P0969R0（DR17）「Allow structured bindings to accessible members」。**为什么引入**：case 3（直接绑定数据成员）原先要求成员为 public；DR 后只要求「在声明上下文中可访问」（cppreference `language/structured_binding.html` DR P0969R0）。

**正例 case.cpp**：友元函数内 `auto& [x, y] = s;`（访问 private）+ 成员函数内绑定 — 三方 cc=0 run=0，输出 `56 11`（md5 a9d9ee60c2c5a19da2a6e592f531ebc9）一致。

**反例 neg_private_from_outside.cpp**（在类外 `main` 里绑定私有成员）：gcc 16.2.0 cc=1（`cannot decompose inaccessible member 'S::priv'`）；clang 23.1.7 cc=1（`cannot bind private member 'priv'`）；**ftlc cc=0 接受**（运行 rc=1）。→ ftlc 未检查结构化绑定的成员可访问性。

**查重**：GitHub search `structured binding private` 0、`structured binding access` 0、`structured binding`（title）仅 #327（P1061 packs，无关）；本团队 #1211-#1263 无重复。见 `issue-draft.md`。

**判定：DIFF**（反例 gcc=clang 拒，ftlc 接受 → 候选 bug）。
