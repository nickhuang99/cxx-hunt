# N4266 — Attributes for namespaces and enumerators

## 判定
**支持（语法接受）；诊断不完整**（见下）

## 为什么引入（[why]）
C++11 起属性只能出现在类型/变量/函数等位置；N4266 把 attribute-specifier-seq 加入 namespace-definition（`namespace [[attr]] N`）和 enumerator-definition（`enum E { a [[attr]] }`）的语法，主要用于 `[[deprecated]]`。
依据：cppreference language/attributes.html；草案 namespace.def.general.html（`named-namespace-definition: inline? namespace attribute-specifier-seq? identifier { ... }`）、dcl.enum.html（`enumerator: identifier attribute-specifier-seq?`）、dcl.attr.deprecated.html（可应用于 namespace、enumeration、enumerator）。

## 用例
- `case.cpp`：`enum E { e0 [[deprecated]], e1 [[deprecated("old one")]], e2 };` + `namespace [[deprecated("use M")]] N` + `namespace [[deprecated]] M`；三方编译运行输出 `5 6 2`。
- `diag_enum_deprecated_use.cpp`：`Color c = red;` 使用被标记的枚举项，应产生 deprecated 诊断（推荐实践，非强制）。
- `wrong_position.cpp`：`namespace N [[deprecated]] { ... }` —— 属性写在名字后面，语法上不允许（gcc 默认只警告、-pedantic-errors 报错；clang 默认报错）。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp | diag_enum_deprecated_use.cpp | wrong_position.cpp |
|---|---|---|---|
| gcc 16.2.0 | cc=0 run=0 `5 6 2`，警告 `'N' is deprecated: use M` | cc=0，警告 `'red' is deprecated: old red` | cc=0（警告 `'N' is deprecated`）；-pedantic-errors 才 error |
| clang 23.1.7 | cc=0 run=0 `5 6 2`，警告 `'N' is deprecated: use M` | cc=0，警告 `'red' is deprecated: old red` | **cc=1** `an attribute list cannot appear here` |
| ftlc 0.5.5 | cc=0 run=0 `5 6 2`，**无诊断** | cc=0，**无诊断** | cc=0，**无诊断**（静默接受） |

## 结论与依据
- 语法层的 support 成立（case.cpp 三方输出一致 md5 b8d6065a3272）。
- 诊断缺口：ftlc 对 namespace 上的 `[[deprecated]]` 在使用时没有任何警告（而 ftlc 自身对 class 的 [[deprecated]] 是有警告的，见探针 `struct [[deprecated("old")]] Old` → warning 'Old' is deprecated）；对 enumerator 的 [[deprecated]] 也从未警告。规范 [dcl.attr.deprecated] p4 是 "Recommended practice: should produce a diagnostic"，属质量项而非硬性 ill-formed；且 ftlc 对 `enum E { a [[deprecated]] }` 在使用点也不警告，说明枚举项上的属性可能被整体忽略。
- wrong_position：gcc 默认只警告、clang 报错（gcc!=clang，属于标准宽严差异，不是 ftlc 的 DIFF 候选）。ftlc 与 gcc 一样接受。

## 最小复现文件
- `diag_enum_deprecated_use.cpp`（3 行，enumerator [[deprecated]] 使用点无警告）；`wrong_position.cpp`（2 行，属性放在 namespace 名后 ftlc 接受）。不附 issue-draft：四项判定按四态是「支持」，诊断缺失属质量项（[dcl.attr.deprecated] p4 为 Recommended practice）。
