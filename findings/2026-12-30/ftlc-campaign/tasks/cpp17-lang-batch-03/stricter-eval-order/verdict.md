# Stricter expression evaluation order — P0145R3 — 判定：支持

- feature: `Stricter expression evaluation order`  paper: P0145R3
- 依据文档: cppreference `language/eval_order.html`（本地 `.../en/cpp/language/eval_order.html`：规则 8 赋值右结合左值序列化、`a << b << c` 的左到右、函数实参 `f(a,b)` 的 indeterminately sequenced —— C++17 起；`[over.match.oper]` 重载运算符遵内置的求值顺序）；ISO `[expr.call]` / `[over.match.oper]`（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/expr.call.html`、`over.match.oper.html`；该草案目录无 expr.ass.html）
- 为什么引入: 消除未指定求值顺序造成的可移植性陷阱（`a << b << c`、`a = b`、`f(a, b)`、`a[i] = i++`）。

## 用例
- 重载 `operator<<` 链：`r << a() << b() << c()` 应得 `1 20 300`（C++17 起重载运算符调用内建求值顺序）。
- 内建赋值：`arr[i] = i++;`（i=0）RHS `i++` 的副作用先于 LHS，得 `arr[1]=0`，输出 `7 0 1`。
三方 `-std=c++17 -O0`：gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 一致 `19096ced00e7611f46bc7cfc603072c6`（`1 20 300|7 0 1`）→ **支持**。
边界: 内置逗号、`&&`/`||`、三目、列表初始化 `{f(), f(), f()}`、函数实参 `f(bump(), bump())`、`a[i]=++i`、`(a=1)=(b=2)`、重载逗号 —— 三方 rc=0/run=0。
（注：`a[i] = i++` 在 C++17 以前是 UB；已复测本 case.cpp 三方编译均无 warning、rc=0、输出一致。）
