# Guaranteed copy elision (FTM) — P0135R1 — 判定：支持

- feature: `Guaranteed copy elision (FTM)*`  paper: P0135R1
- 依据文档: cppreference `language/copy_elision.html`（本地 `.../en/cpp/language/copy_elision.html`："Since C++17, a prvalue is not materialized until needed, and then it is constructed directly into the storage of its final destination ... the type need not have an accessible copy/move constructor at all"）；ISO `[dcl.init]` / `[class.copy.elision]`
- 为什么引入: 强制省略 prvalue 的 copy/move，使不可移动类型可被返回、可绑定到引用，并使 `T x = T()` 零开销。

## 用例
- `Counter` 统计 ctor/copy/move：`Counter c = make();` 与 `Counter d = Counter();` —— 断言 copies=0, moves=0。
- 删除 copy/move 的 `NoCopy`：`NoCopy nc = make_nc();`、`const NoCopy& rc = make_nc();` —— C++17 前 ill-formed，C++17 合法。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `7806eb754b64ff2625dd064ab8d1e508`（`ctors=2 copies=0 moves=0 v=1 1`）→ **支持**。
边界: 三目 `b ? S() : S()` 返回、`take(S())` 绑定 const& 形参、`throw S()`、类成员 `W():s()`、默认实参 `void f(S = S())` —— 三方 rc=0/run=0。ftlc 宏 `__cpp_guaranteed_copy_elision 201606L` 三方一致。
