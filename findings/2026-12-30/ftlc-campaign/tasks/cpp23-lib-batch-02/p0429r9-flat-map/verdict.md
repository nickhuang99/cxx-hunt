# p0429r9-flat-map — <flat_map> / <flat_set> (P0429R9)

**判定：DIFF**

- **规范**：cppreference `container/flat_map.html`, `flat_set.html`；P0429R9。
- **为什么引入**：平坦连续存储的关联容器（基于两条容器分别存 key 和 value 或 pair），缓存友好。
- **正例**：case.cpp：flat_map 初始排序遍历 '1a 2b 3c'、insert_or_assign(2,"bee")、find、keys()、iterator::reference 是 pair<const int&, int&> 的 static_assert、flat_set{5,3,1}；三方 cc=0 run_rc=0 md5 df64c66ec1f959b75a1d128ccefc2724 一致。
- **边界/负例**：DIFF 点：neg_lvalue_ref_to_prvalue.cpp —— `auto& r = *fm.begin();` 绑定非 const 左值引用到迭代器解引用的 prvalue pair：gcc 16.2 error: cannot bind non-const lvalue reference … to an rvalue，clang 23.1.7 同（cc=1）；**ftlc cc=0 且运行输出 '1 2'**。已用 neg_general_class_prvalue.cpp 最小化到与 flat_map 无关的普通类（struct P + 返回 P 的函数 → `auto& r = make()`）：ftlc 同样 cc=0，gcc/clang cc=1 ⇒ 根因是 ftlc 的「类类型 prvalue 绑定到非 const 左值引用」检查缺失（标准 [dcl.init.ref] 禁止），flat_map 只是触发场景。
- **FTM**：`__cpp_lib_flat_map` / `__cpp_lib_flat_set`：ftlc 未定义，gcc/clang=202511L；`__cpp_lib_containers_ranges` 亦未定义 → 属已知 #701。
- **结论**：DIFF — 正例三方一致；ftlc 接受类类型 prvalue 绑定非 const 左值引用（泛化最小复现）→ DIFF，见 issue-draft.md。
