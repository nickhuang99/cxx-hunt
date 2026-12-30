# n2347-strongly-typed-enum — Strongly-typed enum (N2347) — DIFF

**判定：DIFF**

- **规范/文档**：N2347；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/enum.html`（Scoped enumerations / Opaque enum declaration 节）。
- **为什么引入**：C++03 未限定 enum 会隐式转 int、作用域污染、底层类型实现决定、不能前向声明。N2347 加入 `enum class`/`enum struct`：限定作用域、不隐式转 int、可指定底层类型、可前向声明（须固定底层类型）。
- **正面用例**：`case.cpp` 覆盖 `enum class Color : unsigned char`（size=1，underlying_type=unsigned char）、`enum struct Shape`（默认 int）、先声明后定义 `enum class Later : short`、未限定但定底层 `enum Legacy : long long`（1099511627776）、比较/switch。
  三方 cc=0，run rc=0，输出逐字节相同（md5 fbeff85086ff7261a14b6607b7dfb8d1）：`c=2 s=1 l=300 size=1,4,2` / `underlying_is_uchar=1,1,1` / `compare=1,1 equal=1` / `switch=2 legacy=1099511627776 sz_legacy=8`。
- **反例/边界**：
  - `ext_implicit_int.cpp`（`int x = E::A`）三方 cc=1 拒 — 一致。
  - `ext_compare_int.cpp`（`E::A == 1`）三方 cc=1 拒 — 一致。
  - `ext_switch_unscoped.cpp`（switch case 用 enum 常量）三方 cc=0 — 一致。
  - **DIFF**：`repro_opaque_enum.cpp` — `enum E;`（无底层类型的不透明枚举声明）：gcc `use of enum 'E' without previous declaration`、clang `ISO C++ forbids forward references to 'enum' types`（cc=1），**ftlc cc=0** 静默接受。`[dcl.enum]`：不透明枚举声明须有 fixed underlying type（`enum E : int;`）。
- **FTM**：N2347 无专属 `__cpp_` 宏。
- **查重**：见 `dedup-search.txt`（`enum forward declaration` 2 条无关、`enum forward` 5 条无关、`opaque enum` 未查）→ 无重复；草案 `issue-draft.md`。
- **判定：DIFF**。
