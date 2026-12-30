# n2346-defaulted-deleted-functions — Defaulted and deleted functions (N2346) — DIFF

**判定：DIFF**

- **规范/文档**：N2346；本地 cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/function.html`（Deleted functions / Explicitly-defaulted functions 节）、`/language/member_functions.html`。
- **为什么引入**：C++03 禁拷贝要靠 private 未定义成员（编译期/链接期才报错）；`= delete` 让「调用即明确编译错误」在声明处可见，且参与重载决议。`= default` 让编译器生成特殊成员的同时保持 trivial 属性，可显式声明/类外定义（ABI、虚析构、pimpl）。
- **正面用例**：`case.cpp` 覆盖：`= delete` 拷贝 + 手写移动（NonCopyable）、类外 `= default`（DefOut）、首声明 `= default` 保持 trivially copyable/trivial（TrivExplicit）、`= delete` 自由函数在重载决议被选中（only_int(double)=delete）、虚析构 `= default`。
  三方 cc=0，run rc=0，输出逐字节相同（md5 aae3ea843e7dae0a95a1d549179fe0f7）：`a.v=-1 b.v=5` / `d=9 d2=9 triv_copyable=1,1 trivial=1,1` / `only_int(int)` / `kind=1`。
- **反例/边界**：
  - `ext_call_deleted.cpp`（调用 deleted 函数）三方 cc=1 拒 — 一致。
  - `ext_redefine_deleted.cpp`（`= delete` 后再给定义）三方 cc=1 拒 — 一致。
  - `ext_default_after_use.cpp`（`= default` 类外定义）三方 cc=0 — 一致。
  - **DIFF**：`repro_delete_twice.cpp` — `void g() = delete; void g() = delete;`：gcc `redefinition of 'void g()'`、clang `redefinition of 'g'`（cc=1），**ftlc cc=0** 静默接受。`[dcl.fct.def.delete]`：同一函数不能重复 deleted 定义。
- **FTM**：`__cpp_deleted_function` 在 `-std=c++11` 下 clang 23.1.7 定义 202403L（C++26 DR 值）、gcc 未定义、ftlc 未定义 — 属已知 #701 类（FTM 宏集合/值差异），不另报。
- **查重**：见 `dedup-search.txt`（`= delete redefinition` 1 条无关、`deleted function` 15 条无关）→ 无重复；草案 `issue-draft.md`。
- **判定：DIFF**。
