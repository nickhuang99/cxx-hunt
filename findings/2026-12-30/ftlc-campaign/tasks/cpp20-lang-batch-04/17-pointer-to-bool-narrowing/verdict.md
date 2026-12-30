# 17-pointer-to-bool-narrowing — 判定: 支持

**Feature 论文**: P1957R2

**引入动机与本地文档**: cppreference language/list_initialization.html「Narrowing conversions」+ compiler_support/20.html（P1957R2）；ISO [dcl.init.list]/7。引入动机：`T*` 到 `bool` 在列表初始化里算收窄转换（C++20 起）。

case.cpp：`bool b(p);` 直接初始化与 `bool c = p;` 拷贝初始化（非列表初始化，均合法）—— 三方 cc=0、run_rc=0、stdout `1 1` md5 `4439a7a296ee24e78e402d0cd534fa27`。
负例 neg_pointer_bool_narrow.cpp（`bool b{p};`）：clang 23.1.7 cc=1（错误：type 'int *' cannot be narrowed to 'bool' in initializer list）；gcc 16.2.0 只发 `warning: narrowing conversion of 'p' from 'int*' to 'bool' [-Wnarrowing]`、cc=0；ftlc 0.5.5 同样 warning「narrowing conversion from 'int*' to 'bool' in a braced initializer」 cc=0。**gcc 与 clang 不一致（gcc 未按 P1957R2 升级为 error），按判据不计 ftlc DIFF**；ftlc 与 gcc 同档（警告）。

**判定：支持**（合法用例三方一致；收窄负例因 gcc≠clang 不能归为 ftlc 候选，ftlc 与 gcc 同发 warning）。
