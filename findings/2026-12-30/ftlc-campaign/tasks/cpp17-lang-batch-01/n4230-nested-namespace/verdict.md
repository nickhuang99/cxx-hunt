# N4230 — Nested namespace definition

## 判定
**支持**

## 为什么引入（[why]）
深层库常写 `namespace a { namespace b { ... } }`，冗长；N4230 允许 `namespace a::b::c { ... }` 等价写法（含重新打开已有嵌套命名空间）。
依据：cppreference language/namespace.html（(8) nested namespace definition，since C++17）；草案 namespace.def.html（nested-namespace-definition）。

## 用例
`case.cpp`：`namespace A::B::C { int x=1; namespace D { int y=2; } }`、`namespace A::B { int z = C::x + C::D::y; }`、再次打开 `namespace A::B::C { int w=10; }`、经典三层写法共存 `A::B::E::q`。

## 实测（-std=c++17 -O0）
| 编译器 | cc | run | stdout |
|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `1 2 3 110` |
| clang 23.1.7 | 0 | 0 | `1 2 3 110` |
| ftlc 0.5.5 | 0 | 0 | `1 2 3 110` |

md5 三方一致：baad242d3291。
