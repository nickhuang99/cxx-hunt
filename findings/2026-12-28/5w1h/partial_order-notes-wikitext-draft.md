# cpp/utility/compare/partial_order —— Notes 段 2 句 wikitext 草稿（未提交，先给 PM 过目）

现页面（Cubbi 193308）无 Notes 段。拟在 `{{example}}` 之后、`===See also===` 之前插入：

```
===Notes===
{{tt|std::partial_order}} requires both arguments to have the same type after
[[cpp/language/decay|decay]] ({{tt|std::partial_order(1, 1.0)}} and
{{tt|std::partial_order(derived, base)}} are ill-formed), even when {{tt|operator<=>}}
itself accepts the pair; to compare different types, use {{tt|operator<=>}} or
{{tt|std::compare_three_way}} directly. For a type that only provides the six
two-way comparison operators and no {{tt|operator<=>}}, the customization points
are ill-formed at compile time, and {{tt|std::compare_partial_order_fallback}} is
the explicit fallback.
```

两点都实测过（findings/2026-12-28/partial-order-core/e3_cpo_decay_rule.cpp：
`partial_order(d,b) well-formed false`、`d <=> b true`、`partial_order(big,f) false`；SixWay 报错原文在 ex33）。
含 WikiText 链接，提交前要用 API parse 预览确认渲染（无 {{ }} 冲突）。
