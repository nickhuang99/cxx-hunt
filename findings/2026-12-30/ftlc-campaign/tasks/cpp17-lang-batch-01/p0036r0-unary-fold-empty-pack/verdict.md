# P0036R0 — Unary fold expressions and empty parameter packs

## 判定
**支持**

## 为什么引入（[why]）
N4295 的折叠表达式在参数包为空时未定义语义（`(... && pack)` 对空包如何？）；P0036R0 规定空包下只允许 `&&`→true、`||`→false、`,`→void()。
依据：cppreference language/fold.html（"When a unary fold is used with a pack expansion of length zero, only the following operators are allowed: && true, || false, , void()"）；草案 expr.prim.fold.html。

## 用例
- `case.cpp`：空包调用 `all_and()` / `any_or()` / `ignore()`（, 折叠）以及 `right_and()` / `right_or()` 右折叠，并用非空调用探测；打印 `r=0` 表示 8 项全符合。
- `neg_empty_plus.cpp`：`(... + t)` 空包必须被拒（P0036R0 只允许 && || ,）。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp | neg_empty_plus.cpp |
|---|---|---|
| gcc 16.2.0 | cc=0 run=0 `r=0` | cc=1 `fold of empty expansion over operator+` |
| clang 23.1.7 | cc=0 run=0 `r=0` | cc=1 `unary fold expression has empty expansion for operator '+' with no fallback value` |
| ftlc 0.5.5 | cc=0 run=0 `r=0` | cc=1 `empty fold expression` |

md5 一致：d54daabdb6c3。
