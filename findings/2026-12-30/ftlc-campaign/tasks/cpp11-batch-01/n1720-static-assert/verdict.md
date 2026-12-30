# N1720 — static_assert（C++11）

## 判定
**支持** —— case.cpp 三方一致（cc=0 run=0，md5 `ccc5ad7ffdea`）；neg_fail.cpp 三方都拒（cc=1，`static assertion failed`）。

## 为什么引入（[why]）
编译期断言，无运行时成本，可用在命名空间、类、模板作用域；[dcl.dcl] static_assert-declaration。

## 用例
- `case.cpp`：模板递归阶乘 + `static_assert(Fact<5>::v == 120)` + 类内/命名空间/函数内断言 + 失败消息字符串。
- `neg_fail.cpp`：`static_assert(sizeof(int) == 8, "int is not 8 bytes")` 必须编译失败。

## 实测（-std=c++11 -O0）
| 编译器 | case.cpp | neg_fail.cpp |
|---|---|---|
| gcc 16.2.0 | cc=0 run=0 md5 ccc5ad7ffdea | cc=1 static assertion failed |
| clang 23.1.7 | cc=0 run=0 md5 ccc5ad7ffdea | cc=1 static assertion failed |
| ftlc 0.5.5 | cc=0 run=0 md5 ccc5ad7ffdea | cc=1 static assertion failed: int is not 8 bytes |

## FTM（known #701，不重复报）
`__cpp_static_assert`：ftlc 201411L vs gcc 200410L（ftlc 报更新值，属已知 #701 类宏差异，不影响功能）。

## 文献
- `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/static_assert.html`；`11.html` N1720（gcc 4.3 / clang 2.9）。
