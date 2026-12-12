<!-- doc-class: normative -->
# Bible 学习补篇 2026-12-12：模板与名字查找（L2 补 10 条目 + ISO clause）

> 主持人 2026-12-12 进度检查要求补一份 L2 精读。本份是当日第三份 KPI（bible-notes-2026-12-12.md，闭包类型 + decltype 族）的续篇，主题转向**模板与名字查找**，与在追的 DR458/ex11、CWG2794 直接相关。所有条目与 clause 页面均实测存在（路径见下），原文摘录可回查。

## L2 — cppreference 10 个条目（全部实测路径存在）

| # | 条目 | 路径（HP `/mnt/sda3/diabloforum/cpp/en/cpp/`） | 与 ISO clause 对照 |
|---|---|---|---|
| 1 | templates | `language/templates.html` | `[temp.pre]` / `[temp]` 总纲 |
| 2 | function template | `language/function_template.html` | `[temp.fct]` / `[temp.deduct]` |
| 3 | overload resolution | `language/overload_resolution.html` | `[over.match]` |
| 4 | ADL (argument-dependent lookup) | `language/adl.html` | `[basic.lookup.argdep]` |
| 5 | dependent name | `language/dependent_name.html` | `[temp.dep]` / `[temp.dep.candidate]` |
| 6 | typename (keyword) | `keyword/typename.html` | `[temp.res]`（依赖类型的 typename 消歧） |
| 7 | reference | `language/reference.html` | `[dcl.ref]` |
| 8 | operators | `language/operators.html` | `[over]` |
| 9 | classes | `language/classes.html` | `[class]` |
| 10 | derived class | `language/derived_class.html` | `[class.derived]` |

## L1 — 对应 ISO clause 原文摘录（HP `/mnt/sda3/diabloforum/cxx/`）

### `[temp.param]/1` 逐字原文

> "The syntax for template-parameters is: template-parameter: type-parameter | parameter-declaration ..."

### `[temp.deduct.general]/1` 逐字原文

> "When a function template specialization is referenced, **all of the template arguments shall have values**. The values can be explicitly specified or, in ..."

### `[temp.dep.general]/1` 逐字原文

> "Inside a template, some constructs have semantics which may differ from one instantiation to another. **Such a construct depends on the template parameter** ..."

### `[temp.inst]/5` 逐字原文

> "Unless a function template specialization is a declared specialization, the function template specialization is **implicitly instantiated when the specialization is referenced in a context that requires a function definition to exist** ..."

### `[temp.local]/6` 逐字原文（DR458 依据，早先分析误记 /8 已纠正）

> "The name of a template-parameter shall not be bound to any following declaration whose locus is contained by the scope to which the template-parameter belongs."

## 交叉印证（今天的工作直接受益）

- **`[temp.local]/6` → ex11/DR458**：cppreference 的 "templates" 条目讲模板参数作用域，与 ISO `/6` 的"参数名不得被遮蔽"直接对应；这正是 ex11 判 gcc 错的条文依据（见 `ex11-full-analysis-2026-12-12.md`）。
- **`[temp.dep]/1` + `[temp.deduct]/1` → CWG2794**：dependent name 的"语义随实例化而变"解释了 `[temp.alias]/5` 为何只规定"between instantiations"不同——同一实例内多次出现是否相同，标准沉默（CWG 2794 open）。
- **`[temp.inst]/5` → PR102624**：函数模板在"需要函数定义存在"时隐式实例化，正是 `spam<int>()` 触发 ICE 的合法机制（见 `pr102624-clause-analysis-2026-12-12.md`）。

## 诚实边界

这 10 个条目是今天新增的第二批（第一批 10 条在 `bible-notes-2026-12-12.md`）；未覆盖 cppreference 全站，仅在模板/名字查找主题内挑选与在追 bug 直接相关的条目。`[temp.pre]` 页面开头用词与摘录关键词不完全对齐（本份未引用它的原文，只列作条目对照），不编造原文。

## 回查命令（实测）

```bash
cd /mnt/sda3/diabloforum/cxx
grep -c 'shall not be bound to any following declaration' temp.local.html    # [temp.local]/6 → 1
grep -c 'template arguments shall have values' temp.deduct.html            # [temp.deduct]/1（整句被标签分割，实测短串→1）
grep -c 'semantics which may differ' temp.dep.html                        # [temp.dep]/1（→1）
grep -c 'function template specialization is implicitly instantiated' temp.inst.html  # /5 → 1
cd /mnt/sda3/diabloforum/cpp/en/cpp
for f in language/templates.html language/function_template.html language/overload_resolution.html \
         language/adl.html language/dependent_name.html keyword/typename.html \
         language/reference.html language/operators.html language/classes.html language/derived_class.html; do
  test -f "$f" && echo "OK $f"
done
```
