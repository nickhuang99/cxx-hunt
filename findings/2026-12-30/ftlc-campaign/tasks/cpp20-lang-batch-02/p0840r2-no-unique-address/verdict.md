# p0840r2-no-unique-address — 判定: 支持

**feature**: Attribute [[no_unique_address]]
**paper**: P0840R2

**特性**：P0840R2「Attribute [[no_unique_address]]」（C++20）。**为什么引入**：允许空类类型成员与其它成员重叠、不占存储（cppreference `language/attributes/no_unique_address.html`）。

**case.cpp**：空类型成员 + int（`sizeof(Holder)` 对比无属性 `Plain`）、非空类型成员、模板内空类型成员、嵌套空类成员 — 三方 cc=0 run=0，输出 `4 8 4 16 1 1`（md5 2ab62430fb51c8df7b25a493e5e0b975）一致：有属性 Holder=4 小于 Plain=8。

**判定：支持**。
