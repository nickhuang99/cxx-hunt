# p0138r2-enum-direct-list-init — 支持

**判定：支持**

- **规范**：P0138R2（Direct-list-initialization of enumerations）；cppreference `language/list_initialization.html`（C++17 段：fixed underlying type U，单个 v，v 可隐式转 U 且非窄化）。
- **为什么引入**：C++17 前 `E e{2}` 对固定底层类型枚举不合法，只能 `E(2)`；P0138R2 允许直接列表初始化，但仍禁止窄化与无固定底层类型/复制列表初始化。
- **用例**：`case.cpp` 覆盖 `enum class E : unsigned char`、`enum F : int`、`enum class G : long` 的 `E{2}`、`E{1}`、`F{255}`、`G{5}`、以及同型无窄化变量 `unsigned char uc=2; E e3{uc}` 与 `long lg=5; G g2{lg}`。反例：`edge/e1_enum_narrow.cpp`（`E{300}` 窄化）、`edge/e2_enum_dbl.cpp`（`E{3.5}` 窄化）、`ext_copy_list.cpp`（复制列表 `E bad = {2}`）三方均 cc=1 拒绝。
- **实测**（-std=c++17 -O0）：case.cpp 三方 cc=0，run rc=0，输出逐字节相同（md5 08b02535c147a9431d1b8845ba8cb775，`2 1 255 2 5 5 / eq=1`）；`edge/e3_enum_bool.cpp`（bool→固定底层类型非窄化）三方输出 `1 0 7` 相同。
- **判定：支持**。
