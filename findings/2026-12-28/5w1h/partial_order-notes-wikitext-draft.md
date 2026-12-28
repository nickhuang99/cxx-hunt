# cpp/utility/compare/partial_order —— Notes 段 wikitext 草稿 v2（12-28 18:20 按 PM 裁决改（1= / decay 链接），未提交）

页面现状：revid 193308（Cubbi 12-28 04:55Z，Measurement 双字段版）；小节顺序 `{{example}}` → `===See also===`（三级）。

## v2 正文（拟插在 {{example}} 之后、===See also=== 之前）

```
===Notes===
{{tt|1=std::partial_order}} requires both arguments to have the same type after
[[cpp/types/decay|decay]] ({{tt|1=std::partial_order(1, 1.0)}} and
{{tt|1=std::partial_order(derived, base)}} are ill-formed), even when {{tt|1=operator<=>}}
itself accepts the pair; to compare different types, use {{tt|1=operator<=>}} or
{{tt|1=std::compare_three_way}} directly. For a type that only provides the six
two-way comparison operators and no {{tt|1=operator<=>}}, the customization points
are ill-formed at compile time, and {{tt|1=std::compare_partial_order_fallback}} is
the explicit fallback.
```

## 两处按 PM 裁决改了什么

1. 全部 `{{tt|...}}` 改 `{{tt|1=...}}`：`{{tt|operator<=>}}` 的 `=` 被模板参数解析吃掉（渲染成空 `<code></code>`）。
   实测（cppref API action=parse，单条 `{{tt|1=operator<=>}} test`）→ `<code>operator&lt;=&gt;</code> test`（788B JSON）。
2. `[[cpp/language/decay|decay]]`（红链）→ `[[cpp/types/decay|decay]]`（PM 实测 200）。
3. 全文 8 处 {{tt}} 一律 `1=`，避免再踩非 `=` 号的参数歧义。

## 渲染复核

- 单条 `{{tt|1=operator<=>}}` 实测渲染 OK（见上）。
- 整段 parse 复核：2026-12-28 18:2x 一次 API 调用被 Cloudflare 403（我当天的读取频率偏高了，已停手不再重试）；
  按 PM 要求「我（PM）用 API parse 再复核一次渲染（redlink=0、empty code=0）才提交」——整段 parse 请 PM 复核，或等我冷却后补测。
- 事实依据（PM 已独立复测）：partial_order(d,b) 编译错、d<=>b 合法、partial_order(1,1.0) 编译错、compare_three_way{}(1,1.0) 合法。

## 提交结果（2026-12-28 19:59 CST）

- 提交：`cj_submit.py cpp/utility/compare/partial_order` → status 200 ok True（GATE1/GATE2 通过，--dry-run 先看 +10/-0 行）
  edit summary: "Notes: partial_order requires same type after decay; compare_three_way for other types; compare_partial_order_fallback for non-<=> types"
- **revid 193325**（Nickhuang99 2026-12-28T11:59:15Z，size 3356）
- 回读：wikitext 3356B，`===Notes===` 1 处，`{{tt|1=operator<=>}}` 3 处、`{{tt|operator` 0 处；
  API action=parse 渲染 47011 字符 → **empty_code 0、class="new" 0**；TOC 里 Notes 在 See also 之前。
- 这是按 12-28 PM 授权（复核通过）提交；未动 example 与其它页。
