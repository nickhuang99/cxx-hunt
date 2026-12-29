# N3928 — static_assert with no message

## 判定
**支持**

## 为什么引入（[why]）
C++11 的 static_assert 必须带字符串消息，常被写成占位 `""`；N3928 允许单参数形式 `static_assert(expr);`。
依据：cppreference language/static_assert.html（(2) static_assert(bool-constexpr); since C++17）；草案 `dcl.pre` 中的 static_assert-declaration。

## 用例
- `case.cpp`：命名空间作用域、类内、块作用域三种无消息 static_assert + 模板内 static_assert；打印 `ok 2`。
- `neg_failing.cpp`：`static_assert(1 == 2);` 必须报错（验证无消息形式仍真的检查）。
- 补充探针：带消息 `static_assert(1==2, "custom message here")` 三方都输出该消息（ftlc：`error: static assertion failed: custom message here`）。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp | neg_failing.cpp |
|---|---|---|
| gcc 16.2.0 | cc=0 run=0 `ok 2` | cc=1 `static assertion failed` |
| clang 23.1.7 | cc=0 run=0 `ok 2` | cc=1 `static assertion failed due to requirement '1 == 2'` |
| ftlc 0.5.5 | cc=0 run=0 `ok 2` | cc=1 `static assertion failed` |

md5 一致：af3de4da8683。
