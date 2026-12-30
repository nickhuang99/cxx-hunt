# n2347-strongly-typed-enum — Strongly-typed enum (N2347) — DIFF

**判定：DIFF**（正例三方一致；ftlc 接受 `enum E;` 不透明枚举声明不要求固定底层类型 → 候选 bug，见 issue-draft.md）

- **规范/文档**：N2347；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/enum.html`（`Scoped enumerations` / `Opaque enum declaration` 节）。
- **为什么引入**：C++03 的未限定 enum 会隐式转成 int、作用域污染（名字泄漏到外围）、底层类型由实现决定（无法保证 ABI 尺寸）、不能前向声明。N2347 加入 `enum class`/`enum struct`：限定作用域、不隐式转 int、可指定底层类型（`enum class Color : unsigned char`）、可前向声明。
- **正面用例**：`case.cpp` 覆盖：`enum class Color : unsigned char`（size=1，underlying_type 为 unsigned char）、`enum struct Shape`（默认 int）、先声明后定义 `enum class Later : short`、未限定但定底层的 `enum Legacy : long long`（1LL<<40 值）、比较/switch/相等。
  三方 cc=0，run rc=0，输出逐字节相同（md5 fbeff85086ff7261a14b6607b7dfb8d1）：`c=2 s=1 l=300 size=1,4,2` / `underlying_is_uchar=1,1,1` / `compare=1,1 equal=1` / `switch=2 legacy=1099511627776 sz_legacy=8`。
- **反例/边界**：
  - `ext_implicit_int.cpp`（`int x = E::A`，scoped enum 不隐式转 int）三方 cc=1 拒 — 一致。
  - `ext_compare_int.cpp`（`E::A == 1`）三方 cc=1 拒 — 一致。
  - `ext_switch_unscoped.cpp`（switch 用枚举常量作 case）三方 cc=0 — 一致。
  - **DIFF**：`repro_opaque_enum.cpp` / `ext_opaque_no_base.cpp` — `enum E;`（无底层类型的未限定不透明枚举声明）。标准 `[dcl.enum]`：不透明枚举声明必须有 fixed underlying type（`enum E : int;`）；gcc `error: use of enum 'E' without previous declaration`、clang `error: ISO C++ forbids forward references to 'enum' types`（cc=1），**ftlc 0.5.5 cc=0** 静默接受。
- **FTM**：N2347 无专属 `__cpp_` 宏。
- **查重**（GitHub API 2026-12-30）：`enum forward declaration` → 2 hits（#103、#77，均无关）；`enum forward` → 5 hits（均无关）；`opaque enum` 未查（限流）。无重复 issue。
- **判定：DIFF**。
