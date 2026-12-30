# n2346-defaulted-deleted-functions — Defaulted and deleted functions (N2346) — DIFF

**判定：DIFF**（正例三方一致；ftlc 接受重复 `= delete` 声明不报重定义 → 候选 bug，见 issue-draft.md）

- **规范/文档**：N2346；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/function.html`（`Deleted functions` / `Explicitly-defaulted functions` 节）、`/language/default_comparisons.html`、`/language/member_functions.html`。
- **为什么引入**：C++03 禁止拷贝要写 private 未定义成员（编译期才报错，或链接期才失败）；`= delete` 让「调用即明确编译错误」在声明处可见，且参与重载决议。`= default` 让编译器生成的特殊成员（拷贝/移动/析构）在保持 trivial 属性的同时可显式声明/类外定义（用于 ABI、虚析构、pimpl）。
- **正面用例**：`case.cpp` 覆盖：`= delete` 拷贝构造/拷贝赋值 + 手写移动（NonCopyable 的移动后源值变化）、类外 `= default` 定义（DefOut）、首声明 `= default` 保持 trivially copyable / trivial（TRIV 与 TrivExplicit 的 is_trivially_copyable/is_trivial 断言）、`= delete` 自由函数在重载决议中被选中而报错（only_int(double) = delete）、虚析构 `= default`。
  三方 cc=0，run rc=0，输出逐字节相同（md5 aae3ea843e7dae0a95a1d549179fe0f7）：`a.v=-1 b.v=5` / `d=9 d2=9 triv_copyable=1,1 trivial=1,1` / `only_int(int)` / `kind=1`。
- **反例/边界**：
  - `ext_call_deleted.cpp`（调用 deleted 函数）三方 cc=1 拒 — 一致。
  - `ext_redefine_deleted.cpp`（`= delete` 后又给定义）三方 cc=1 拒 — 一致。
  - `ext_default_after_use.cpp`（`= default` 在已使用后于类外定义）三方 cc=0 — 一致（合法）。
  - **DIFF**：`repro_delete_twice.cpp` / `ext_delete_non_special.cpp` — `void g() = delete; void g() = delete;` gcc 16.2 `error: redefinition of 'void g()'`、clang 23.1.7 `error: redefinition of 'g'`（cc=1），**ftlc 0.5.5 cc=0**（静默接受，[dcl.fct.def.delete] 一个函数只能 delete 一次，重复声明是 redefinition）。
- **FTM**：`__cpp_deleted_function` 在 `-std=c++11` 下 gcc 未定义、clang 23.1.7 定义 202403L（C++26 值的 DR，C++11 模式也吐）、ftlc 未定义 — 属已知 #701 类（FTM 宏集合不齐），不单列。
- **查重**（GitHub API 2026-12-30）：`= delete redefinition` → 1 hit（#1092 using-declaration 相关，无关）；`deleted function` → 15 hits（#1171/#1192/#1229 等均 `= delete` 语义/性能题，无重复声明）。无重复 issue。
- **判定：DIFF**。
