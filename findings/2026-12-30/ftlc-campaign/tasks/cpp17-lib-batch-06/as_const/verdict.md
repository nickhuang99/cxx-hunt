# std::as_const (P0007R1) — 三方实测（C++17）

## 判定
**DIFF**（gcc=clang 一致，ftlc 接受 ill-formed 程序）— 根因命中 **known #410**，no new issue

## 为什么引入（[why]）
C++17 之前要拿一个对象的 const 视图只能写 `const T& r = x;` 或强转；P0007R1 提供 `std::as_const(T&)`（返回 `const T&`）并**删除**右值重载 `as_const(const T&&) = delete`，让误用右值在重载决议阶段即被拒绝。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/as_const.html`

## 用例
- `case.cpp`（正例，三方一致，md5 `eb5582a409e4`）：`decltype(as_const(x)) == const int&`、同一地址、const 重载选择（`ov(non-const)` / `ov(const)`、`s.get=1` vs `as_const(s).get()=10`）、大对象不拷贝（&rb==&big）、对 const 左值幂等（static_assert 编译期通过）、vector 元素遍历、`std::move(as_const(big))` 走拷贝语义。
- `neg_assign.cpp` / `neg_nonconst_ref.cpp`（负例）：`as_const(x) = 2` 与 `int& r = as_const(x)` 三方都 cc=1 拒绝 —— 一致。
- **`repro_deleted_unevaluated.cpp`（最小复现，DIFF 来源）**：`void f(int) = delete; static_assert(sizeof(decltype(f(0))) == 1, "");`
  - gcc cc=1 `error: use of deleted function 'void f(int)'`；clang cc=1 `call to deleted function 'f'`；**ftlc cc=0 run=0**（静默接受）
  - 与库无关：任何 `= delete` 函数都复现（成员函数 `A(int) = delete` 的 `decltype(A(0))` 同样）。
- `repro_as_const_unevaluated.cpp`（std::as_const 实例）：`static_assert(sizeof(decltype(std::as_const(0))) == sizeof(int), "x");`
  - gcc cc=1 `use of deleted function 'void std::as_const(const _Tp&&) [with _Tp = int]'`；clang cc=1 `call to deleted function 'as_const'`；**ftlc cc=0 run=0**
- 触发面（实测，均 gcc=clang=1、ftlc=0）：`static_assert` 条件内 `decltype(f(0))`、`noexcept(f(0))`、`true || sizeof(decltype(f(0)))`、模板内 `static_assert`（`template<class T> struct W{ static_assert(sizeof(decltype(f(0)))>0,""); };`）、`enum E { A = sizeof(decltype(f(0))) }` 则三方都拒（说明只在 `static_assert` 条件里被吞）。
  同一区域内的其他非法条件也一并被吞：`static_assert(sizeof(struct NoSuch) > 0)` ftlc 仅给 `-Wstatic-assert-unchecked` 警告 cc=0；`static_assert(sizeof(decltype(f("x"))) > 0)`（参数类型不匹配）ftlc cc=0。
- 根因（源码 `src/front/parse_decls.cpp:2350-2410` `Parser::static_assertion()`）：条件在 `softly(...)` 里解析（`softly` 吞掉 fatal），随后 `if (!known && sure_fail_ && !in_pattern_)` 才重解析。被删除函数调用走 `sema_overload.cpp:4816 fatal("call to deleted function")` 时 `sure_fail_` 未被置真，于是既不重解析也不再次报错；`cond` 非空（`decltype` 类型已算出）故连 "not checked" 警告也不发 → 整体静默通过。
- 标准依据：C++17 [dcl.fct.def.delete]/2（deleted definition → 函数被删除）、[dcl.init]/... 与 [expr.context]（未求值操作数仍须语义合法）；`static_assert` 条件必须为常量表达式且其子表达式受常规语义检查。cppreference 本地 `utility/as_const.html`（"deleted for rvalues"）。
- 查重：`repo:rysana-os/ftlc "static_assert not checked"` → **#410 (open)**「Some errors in a `static_assert` condition are ignored, so a false `static_assert` can pass」，其 Cause 段逐字点名 `Parser::static_assertion()` 的 `softly` 吞错 + `sure_fail_` 条件；本次是同一根因在 `= delete` 函数上的新实例（也属 C++17）。→ **known #410, no new issue**，详见 `issue-draft.md` / `dedup-search.txt`。
- 已知 FTM 差异：`__cpp_lib_raw_memory_algorithms` 未定义（gcc/clang 201606L）属 known #701，不计入本判定。

## 环境与复现
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- stdout 全文见 `result.txt`，逐命令见 `cmd.txt`；复现：`python3 ../run_batch.py <feature-id>`

