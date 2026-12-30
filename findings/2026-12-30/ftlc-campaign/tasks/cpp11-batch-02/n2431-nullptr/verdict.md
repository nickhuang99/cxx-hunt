# n2431-nullptr — nullptr (N2431) — DIFF

**判定：DIFF**

- **规范/文档**：N2431；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/nullptr.html`。
- **为什么引入**：C++03 用 0/NULL，`f(NULL)` 与 `f(void*)` 重载歧义、模板推导成 int、带 int 零的隐式漏洞。N2431 引入 `std::nullptr_t` 的 `nullptr`：可转任意指针/成员指针、不隐式转 int、布尔上下文为 false。
- **正面用例**：`case.cpp` 覆盖重载分辨（f(0)→int、f(nullptr)→char*）、`nullptr_t` 转 int*/函数指针/成员指针、bool(np)=0、sizeof=8、`decltype(nullptr)==std::nullptr_t`、`pick(nullptr,nullptr)` 推导为 nullptr_t、比较 `nullptr==0`、`nullptr!=(void*)0`。
  三方 cc=0，run rc=0，输出逐字节相同（md5 b3b1c58974c04fd001e47d4d446e788f）：`f(int)` / `f(char*=(null))` / `f(char*=(null))` / `bool=0 size=8 same=1` / `tmpl_type_is_nt=1` / `eq=1,1 nt=0`。
- **反例/边界**：
  - `ext_nullptr_to_int.cpp`（`int x = nullptr`）三方 cc=1 拒 — 一致。
  - `ext_nullptr_tmpl.cpp`（模板 `g(T)` vs `g(char*)`，`g(nullptr)`）：三方 cc=0 run=0 均输出 `1`（模板精确匹配 T=nullptr_t 优于 char* 转换）— 一致。
  - `ext_nt_member.cpp`（成员指针 = nullptr 比较）三方 cc=0 run=0 输出 1 — 一致。
  - **DIFF**：`repro_nullptr_arith.cpp` — `nullptr + 1`：gcc `invalid operands of types 'std::nullptr_t' and 'int' to binary 'operator+'`（cc=1），clang `invalid operands to binary expression ('std::nullptr_t' and 'int')`（cc=1），**ftlc cc=0**，运行 rc=0。`ext_nullptr_type.cpp`：ftlc 下 `decltype(nullptr+1)` 仍是 `std::nullptr_t` 且值 1（输出 `1` / `1`）。
- **FTM**：N2431 无 `__cpp_` 宏。
- **查重**：见 `dedup-search.txt`（`nullptr arithmetic` 0、`nullptr operator` 28 条均无关、`nullptr operator+` 限流）→ 无重复；草案 `issue-draft.md`。
- **判定：DIFF**。
