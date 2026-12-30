# 09-nodiscard-constructor — 判定: 支持

**Feature 论文**: P1771R1

**引入动机与本地文档**: cppreference language/attributes/nodiscard.html「appears in a declaration of a class or an enumeration ... constructor」；ISO [dcl.attr.nodiscard]（DR17, P1771R1）。引入动机：构造函数的「返回值」（临时对象）被丢弃时也能用 `[[nodiscard]]` 警告。

case.cpp：`struct T { [[nodiscard]] T(int) {} };` 与带消息 `[[nodiscard("U(int) must be used")]] U(int) {}`，丢弃临时对象 `T(1); U(2);` 只应警告不应报错；返回值形式 `T make(){ return T(1); }` 无警告。
三方 cc=0、run_rc=0、stdout `ok` md5 `eff5bc1ef8ec9d03e640fc4370f5eacd`。
诊断侧（探针 nd_ctor_diag.cpp，只含 `T(1);`）：gcc 警告 `ignoring return value of 'T::T(int)', declared with attribute 'nodiscard'`、clang 警告 `ignoring temporary created by a constructor declared with 'nodiscard'`；**ftlc 0 条警告**（`-Wall` 加 `-Wunused-result` 也无输出）。标准对 [[nodiscard]] 的诊断要求是 "recommended practice"（鼓励），非 mandatory，因此是诊断差异而非编译语义差异。

**判定：支持**（编译/运行一致；ftlc 未实现 nodiscard 构造函数的丢弃警告，记入 note）。
