# 14-remove-weak-strong-equality — 判定: 支持

**Feature 论文**: P1959R0

**引入动机与本地文档**: cppreference utility/compare.html + compiler_support/20.html；ISO [cmp.categories]。引入动机：删掉 `std::weak_equality`/`std::strong_equality`，只保留 strong_ordering/weak_ordering/partial_ordering。

case.cpp：三种比较类别对象及相互转换（`std::strong_ordering so = 1 <=> 2; std::weak_ordering wo = so; std::partial_ordering po = wo;`）—— 三方 cc=0、run_rc=0、stdout `1 1 1` md5 `ca2b5716c136493d670c362a7a2b3c2c`。
负例 neg_weak_equality.cpp（有用到 `std::weak_equality`）与探针 neg_weak_eq_use.cpp（`std::strong_equality::equal`）：三方 cc=1，gcc「'weak_equality' is not a member of 'std'」、ftlc「use of undeclared identifier 'weak_equality'」。

**判定：支持**（删除的三方均正确拒绝；剩余三类比较三方一致）。
