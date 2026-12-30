# n2431-nullptr — nullptr (N2431) — DIFF

**判定：DIFF**（正例三方一致；ftlc 接受 `nullptr + 1` 且结果类型仍是 std::nullptr_t → 候选 bug，见 issue-draft.md）

- **规范/文档**：N2431；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/nullptr.html`。
- **为什么引入**：C++03 用 0/NULL（实现可为 0 或 `(void*)0`），`f(0)`/`f(NULL)`/`f(void*)` 重载决议歧义、模板推导出 int 而非指针类型、还带 `int` 转零的隐式漏洞。N2431 引入独立类型 `std::nullptr_t` 的指针字面量 `nullptr`：能转成任意指针/成员指针、不能隐式转 int、布尔上下文为 false。
- **正面用例**：`case.cpp`：重载分辨（`f(int)` vs `f(char*)`，f(0)→int、f(nullptr)→char*）、`std::nullptr_t` 转 `int*`/函数指针/成员指针、`bool(np)==0`、`sizeof(std::nullptr_t)==8`、`is_same<std::nullptr_t, decltype(nullptr)>`、模板推导 `pick(nullptr, nullptr)` 为 `nullptr_t`（C++03 会推成 int）、比较 `nullptr==0` / `nullptr!=nullptr`。
  三方 cc=0，run rc=0，输出逐字节相同（md5 b3b1c58974c04fd001e47d4d446e788f）：`f(int)` / `f(char*=(null))` / `f(char*=(null))` / `bool=0 size=8 same=1` / `tmpl_type_is_nt=1` / `eq=1,1 nt=0`。
- **反例/边界**：
  - `ext_nullptr_to_int.cpp`（`int x = nullptr`）三方 cc=1 拒 — 一致。
  - `ext_nullptr_tmpl.cpp`（重载 `g(T)` 模板 vs `g(char*)`，`g(nullptr)`）：三方 cc=0 run=0，均输出 `1`（模板 `g(T)` 以 T=std::nullptr_t 精确匹配，优于 `char*` 所需转换，选模板重载）— 一致。
  - `ext_nt_member.cpp`（成员指针 = nullptr 比较）三方 cc=0 run=0 输出 1 — 一致。
  - **DIFF**：`repro_nullptr_arith.cpp` / `ext_nullptr_arith.cpp` — `nullptr + 1`：gcc `error: invalid operands of types 'std::nullptr_t' and 'int' to binary 'operator+'`（cc=1），clang `invalid operands to binary expression`（cc=1），**ftlc 0.5.5 cc=0** 编译通过且运行 rc=0。`ext_nullptr_type.cpp` 显示 ftlc 下 `decltype(nullptr + 1)` 仍是 `std::nullptr_t`，其值为 1（输出 `1` / `1`）。`[expr.type]` 中 nullptr_t 只能参与无内置算术运算符的指针字面量语义。
- **FTM**：N2431 无专属 `__cpp_` 宏。
- **查重**（GitHub API 2026-12-30）：`nullptr arithmetic` → 0；`nullptr operator` → 28 hits，前 8 条（#1226/#1194/#1091/#830/#990/#993/#1123/#1100）均与 nullptr 运算无关；`nullptr operator+` 查询撞限流。无重复 issue。
- **判定：DIFF**。
