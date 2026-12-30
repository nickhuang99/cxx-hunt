# issue-draft — std::forward<const T&>(x) in unevaluated context yields `const T` (reference dropped)

**状态：候选 DIFF（HP 复核后再提）** · feature: std::forward ([forward], P0323?) · ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8

## 最小复现 `repro_min.cpp`

```cpp
#include <utility>
#include <type_traits>
int main() {
    const int ci = 5;
    static_assert(std::is_same_v<decltype(std::forward<const int&>(ci)), const int&>);
}
```

## 实测结果

| 编译器 | compile rc |
|---|---|
| gcc 16.2.0 | 0 |
| clang 23.1.7 | 0 |
| ftlc 0.5.5 | 1（`static assertion failed` — decltype 为 `const int` 而非 `const int&`） |

补充探针（三方同跑，ftlc 仅此一例失败）：
`ftlc: fwd<const int&>(ci) is const int&: 0 / is int&: 0 / is const int: 1 / is_ref=0 is_const=1`；gcc: `1 / 0 / 0 / is_ref=1`。
`forward<const int&>` 丢引用，而 `forward<int&>`、`forward<const int>`、`forward<int*&>` 正常；`forward<S&>(s).f()` 对 class 类型也正常（`const S&` 保留）。仅标量 const& 在 `decltype(...)`（unevaluated）下出错。
正例 case.cpp（不含该断言）三方一致 md5 0ed86d3349ca490e89226309c78841ac。

## 规范依据

- ISO N4950 `[forward]`：`template<class T> constexpr T&& forward(remove_reference_t<T>& t) noexcept;` 返回 `static_cast<T&&>(t)`；`forward<const int&>(ci)` 必须为 `const int&`。
- 本地 cppreference：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/forward.html`

## 源码定位（ftlc 源码树 /tmp/rysana-os-ftlc-04df8fc）

- `src/front/sema_library.cpp:3565`：`lib_forward` hook 走 `std_move_call(/*fwd=*/true, ...)` → `finish_move(...)`。
- `finish_move` 的 `lvalue_fwd` 分支（刚 grep 到的行）只在 `(unevaluated() && (x->kind==Var || x->kind==Member)) || (fwd_cv && x->is_lvalue() && !obj_const(x) && !bit_width)` 且 `x->ty->kind != Func` 且 `fwd_to->kind != Func` 时构造 `Deref(addr_of(x))`；其余情况直接 `return x;`（x 的 ty 为 `const int` 无引用），于是 unevaluated 下 decltype 得到 const int 而非 const int&。看起来是 `fwd_to->kind != Func` 过滤对 scalar（非 class）走了 fallthrough 丢失引用。

## GitHub 查重记录（repo:rysana-os/ftlc，2026-12-30）

| 关键词 | total_count | 命中 |
|---|---|---|
| `std::forward` | 46 | #1104 #990 #557 #1261 #805 #1050 #1175 #1117 #1056 #38 — 均非 forward<T&&> 返回类型 |
| `forward%3CT` | 40 | 同上 |
| `forward_like+reference` | 0 | — |
| `std::forward<const+int%26>` | 4 | #1128（ranges::move）、#833、#701、#13 — 无关 |
| `forward+const+int%26` | 30 | 无一条讲 forward<const T&> 丢引用 |

结论：无已报 issue 覆盖此缺陷。
