# issue-draft（std::as_const / `= delete` 函数在 static_assert 条件内被调用时不报错）

## 状态
**DO NOT FILE —— known #410（open），no new issue。**

## 查重结论
`repo:rysana-os/ftlc "static_assert not checked"` → **#410（open）**
「Some errors in a `static_assert` condition are ignored, so a false `static_assert` can pass」，
其 **Cause** 段逐字点名 `Parser::static_assertion()`（`src/front/parse_decls.cpp`）：
条件在 `softly(...)` 中解析（吞错），第二次带错重解析只在 `sure_fail_` 被置真时才发生，
`cond` 为 null 时连 "static assertion not checked" 警告也不发 → 程序静默通过。
本次实测是**同一根因的新实例**：被删除函数调用（`call to deleted function`，`sema_overload.cpp:4816`）
不置 `sure_fail_`，且 `cond` 非空（`decltype` 类型已算出），因此既不重解析也不发警告。
→ **known #410, no new issue**；仅作 batch-06 DIFF 记录与 #410 的 C++17 侧复现佐证。

## 最小复现（repro_deleted_unevaluated.cpp，与库无关）
```cpp
void f(int) = delete;
static_assert(sizeof(decltype(f(0))) == 1, "il-formed; never reached");
int main() { return 0; }
```
std::as_const 实例（repro_as_const_unevaluated.cpp）：
```cpp
#include <utility>
static_assert(sizeof(decltype(std::as_const(0))) == sizeof(int), "x");
int main() { return 0; }
```

## 三方实测（-std=c++17 -O0）
| 编译器 | repro_deleted_unevaluated.cpp | repro_as_const_unevaluated.cpp |
|---|---|---|
| gcc 16.2.0 | cc=1 `use of deleted function 'void f(int)'` | cc=1 `use of deleted function 'void std::as_const(const _Tp&&) [with _Tp = int]'` |
| clang 23.1.7 | cc=1 `call to deleted function 'f'` | cc=1 `call to deleted function 'as_const'` |
| ftlc 0.5.5 | **cc=0 run=0**（静默接受） | **cc=0 run=0** |

触发面（全部 gcc=clang=1 / ftlc=0）：`static_assert` 条件内的 `decltype(f(0))`、`noexcept(f(0))`、
`true || sizeof(decltype(f(0)))`、模板内 `static_assert`、`static_assert(sizeof(struct NoSuch) > 0)`（ftlc 仅警告）。

## 标准依据
- C++17 [dcl.fct.def.delete]/2：deleted definition 使函数被删除，调用（含未求值操作数）为 ill-formed。
- [expr.context]（C++17 为 [expr]/8 附近）：未求值操作数仍进行语义/重载检查。
- cppreference 本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/as_const.html`（"deleted for rvalues"）。

## 版本
ftlc 0.5.5 (x64-linux)，source snapshot `04df8fc49ed8`；`-std=c++17 -O0`。
