# n2657-local-unnamed-types — 支持

**Feature**: Local and unnamed types as template parameters — N2657 — ISO C++11 [temp.arg.type]/2（局部类型、无名类型现已可有外部链接的模板参数）
**Why introduced**: C++98 局部/无名类型不能作模板实参（C++11 解除），支持 lambda、局部 struct、匿名 enum 直接配合 `std::vector`/模板函数使用。
**Local sources**: `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/template_parameters.html`；cxx-2026-12-02 [temp.arg.type]。

## 用例（穿透）
- `case.cpp`：局部 struct 作模板参数（`Holder<Local>`、`use(l)`）、匿名 struct（`decltype(anon)`）、匿名 enum 值、巢状局部类型 struct、`sizeof(Holder<Local>)`。三方 cc=0 run=0，stdout 逐字节相同 md5 `beb1ed44ccc13aaa761653e40591b47d`（`h=4 use=8 / anon=9 / enum=3 / nested=22 / size=4`）。
- `e_local_lambda.cpp`（lambda 闭包类型作为模板实参）：三方 md5 `ca2b5716c136493d670c362a7a2b3c2c`（`1 1 1`）。
- `e_local_alias.cpp`（局部类型用于 alias template 实例化）：三方一致 cc0 rc0。
- `n_local_partial_spec.cpp`（局部类型 `L*` 匹配偏特化 `A<T*>`）：三方一致 cc0 rc0（运行 rc=0，输出 `1-1=0`）。

## 判定：支持
