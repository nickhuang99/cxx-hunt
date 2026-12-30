# p0806r2-deprecate-implicit-this-capture — 判定: 支持

**feature**: Deprecate implicit capture of this via [=]
**paper**: P0806R2

**特性**：P0806R2「Deprecate implicit capture of this via [=]」（C++20）。**为什么引入**：`[=]` 隐式捕获 this 被弃用（C++20 起需写 `[=, this]` 或 `[=, *this]`）；弃用是诊断不是错误（cppreference `language/lambda.html`）。

**case.cpp**：`[=]`（弃用）、`[=, this]`、`[=, *this]` 三种捕获均返回值 21 — 三方 cc=0 run=0，输出 `21 21 21`（md5 49818037d98f66085bae9477453f760f）一致。

**判定：支持**。
