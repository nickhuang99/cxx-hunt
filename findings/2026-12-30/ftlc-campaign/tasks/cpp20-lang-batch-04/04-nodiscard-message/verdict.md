# 04-nodiscard-message — 判定: 支持

**Feature 论文**: P1301R4

**引入动机与本地文档**: cppreference language/attributes/nodiscard.html；ISO [dcl.attr.nodiscard]。引入动机：`[[nodiscard]]` 允许附带 string-literal 提示语，在丢弃返回值时把原因告诉调用方。

case.cpp：`[[nodiscard("use the return value!")]] int compute(int)`、`[[nodiscard]] int plain`、构造函数与成员函数上的带消息 nodiscard；丢弃返回值的调用只应警告不应报错。
三方 cc=0、run_rc=0、stdout `42` md5 `50a2fabfdd276f573ff97ace8b11c5f4`。
stderr：gcc `warning: ignoring return value of 'int compute(int)', declared with attribute 'nodiscard': 'use the return value!'`；clang 同 message；ftlc `warning: ignoring return value of 'compute', declared with attribute 'nodiscard': 'use the return value!'` —— 三方都把消息打了出来。

**判定：支持**（三方均带消息警告并成功编译，输出一致）。
