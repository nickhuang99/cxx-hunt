# n2634-expression-sfinae — 支持

**Feature**: Expression SFINAE — N2634 — ISO C++11 [temp.deduct]/8（decltype 表达式替换失败不进硬错）
**Why introduced**: C++11 前 SFINAE 只能依赖类型/模板结构；N2634 把「decltype 内的表达式替换失败」也归为 SFINAE 替换失败，使 `decltype(t.foo())` 探针成为标准惯用法（enable_if、类型特征探测）。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/sfinae.html`（"Expression SFINAE"）。cxx-2026-12-02 [temp.deduct]。

## 用例（穿透）
- `case.cpp`：`auto h(T&,int)->decltype(t.foo(),int())` vs fallback `int h(T&,long)`；`has_size` 用 `decltype(c.size(),bool())` 与 long 重载区分（`std::string` vs `int`）；`deref` 推断 `*p` 有效性（`int*` vs `int`）。三方 cc=0 run=0，stdout 逐字节相同 md5 `33a17ee13d3b043013e4ad787ea15664`（`h=1,0 / size=1,0 / deref=1,0`）。
- `esf_op.cpp`（`decltype(a+b)` 对无 `+` 的类型 SFINAE 回退到 long 重载）：三方 md5 `4c9d654b3eecb1ef5d9d3c52f763f4aa`（`3 -1`）。
- `e_esf_ps.cpp`（partial specialization 的 void_t 变体 `has_foo<T, decltype((void)declval<T>().foo())>`）：三方 md5 `fa1c53cfad89089136b377113339ff82`（`1 0`）。
- `n_esf_nondependent.cpp`（非依赖模板形参的 decltype 不触发 SFINAE，只有实例化才会 → main 不实例化即通过）：三方 cc=0 一致（正确，替换只在实例化时发生）。

## 判定：支持
