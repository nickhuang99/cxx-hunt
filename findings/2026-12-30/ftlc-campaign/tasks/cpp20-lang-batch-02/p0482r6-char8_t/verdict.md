# p0482r6-char8_t — 判定: 支持

**feature**: char8_t (FTM)*
**paper**: P0482R6

**特性**：P0482R6「char8_t」（C++20；FTM `__cpp_char8_t` 201811L）。**为什么引入**：新增独立 UTF-8 字符类型 char8_t 与 `u8""` 字面量（cppreference `language/types.html#char8_t`）。

**case.cpp**：`u8'A'`、`u8"héllo"`、`std::u8string`、类型/大小断言 — 三方 cc=0 run=0，输出 `0 1 1 1 6 3 104 98|202207`（md5 875f5a8e821f75cc587bae4a78852ed9）一致。

**反例 neg_u8_to_char_ptr.cpp**（`const char* p = u8"abc"` 在 C++20 非法）三方都 cc=1 拒绝。

**判定：支持**。
