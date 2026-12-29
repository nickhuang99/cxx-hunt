# issue-draft — N4267: `-std=c++17` 下 `u8'c'` 字符字面量类型是 `char8_t` 而非 `char`

状态：**草案**（HP 复核后才提 issue）

## Version
ftlc 0.5.5 (x64-linux) — binary sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7（源码 HEAD 04df8fc49ed8）

## Command
```
FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++17 -O0 min.cpp -o a.out
```

## Source (min.cpp)
```cpp
#include <type_traits>
static_assert(std::is_same<decltype(u8'a'), char>::value, "u8'a' must be char in C++17");
int main(){ return 0; }
```

## Expected
Under `-std=c++17`, `u8'a'` is a UTF-8 character literal of type `char` (N4267, [lex.ccon]; the change to `char8_t` is C++20). gcc 16.2.0 and clang 23.1.7 both accept (`cc=0 run=0`).

## Got
```
min.cpp:2:15: error: static assertion failed: u8'a' must be char in C++17
```
`Show<decltype(u8'a')>` 诊断输出 `Show<char8_t>`；`u8'a' + 1` == 98；ftlc `-dM -E` 显示 `__cplusplus` 恒为 202302L（对所有 `-std=`）。

## Root cause / linkage
- ftlc 编译 C++ 时固定按 C++23 处理，`-std=c++17` 不改变 u8 字面量语义。
- 相关已有 issue：**#16**（closed 2026-12-26，标题 "C++17 treats a UTF-8 literal as char8_t instead of char"，jrysana 回复 "By design: FTLC compiles C++ as C++23 today"）—— 该 issue 针对 **u8 字符串**字面量 `u8"…"`；本条是 **u8 字符**字面量 N4267（`u8'a'`），同源但不同的语法产生式（[lex.ccon]），且这里是 `decltype` 类型差异而非赋值转换错误。提的时候应明确引用 #16 避免被判重。

## 查重记录（GitHub Search API, repo:rysana-os/ftlc，2026-12-30 本机实测）
| 关键词 | total | 命中 |
|---|---|---|
| `char8_t` | 3 | #1136 (open, filesystem::path)、**#16 (closed, by design)**、#701 (open, `<version>` FTM) |
| `u8 literal` | 5 | 仅 #16 相关 |
| `u8 character literal` / `char8_t literal` | 当时 API 限流 403，未取得结果 → 需 HP 复核时补查 |

## 标准引用
- cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/character_literal.html`：(2) `u8'c-char' (since C++17)`；type table: `u8 UTF-8 character literal` — C++17 为 `char`，C++20 起为 `char8_t`。
- WG21 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/lex.ccon.html`（现行草案：`u8'x'` → `char8_t`，这是 C++20 起的规定）。
- N4267 本身："u8 character literals"。
