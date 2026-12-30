# 07-using-enum — 判定: 支持

**Feature 论文**: P1099R5

**引入动机与本地文档**: cppreference language/enum.html（`using enum`）+ feature_test（`__cpp_using_enum` 201907L）；ISO [enum.udecl]。引入动机：把 scoped enum 的枚举项引入当前作用域，免去到处写 `Color::Red`。

case.cpp：`using enum Color;` 在命名空间/函数体/switch 的 case 块、类作用域内 `using enum E;`、带底层类型的 enum —— 三方 cc=0、run_rc=0、stdout `1 2 10|green|` md5 `2ef3c6c0d689f871b48d098df8538924`；`__cpp_using_enum` 三方一致 201907L。
负例 neg_using_enum_non_enum.cpp（`using enum X;` X 不是枚举）：三方 cc=1，ftlc 报「'using enum' of non-enumeration type 'X'」与 gcc 同词。

**判定：支持**（正例+FMT 三方一致；非枚举类型负例三方一致拒绝）。
