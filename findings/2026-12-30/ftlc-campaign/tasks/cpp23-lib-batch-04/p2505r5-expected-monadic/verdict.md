# p2505r5-expected-monadic — 判定: 支持

**特性**：P2505R5「Monadic operations for std::expected」（C++23）
**为什么引入**：给 `std::expected` 增加 `and_then/or_else/transform/transform_error`，让错误传播写成链式调用而非嵌套 if（与 optional 的 monadic 操作对齐）。cppreference `utility/expected/and_then.html` 等，[expected.object.monadic]。

## 实测
env: ftlc 0.5.5 (x64-linux) / g++ (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
mode `-std=c++23 -O0`；完整矩阵见 result.txt。

**正例 case.cpp**：`f(5).and_then(g).transform(+1)` = 11；`f(-1).or_else(...)` = 0；`f(-1).transform_error(e-10)` = -11；`f(0).has_value()`=0；类型保持 `expected<int,int>`=1；输出 `11 0 -11 0 1`；三方 cc=0、run_rc=0、输出 md5 89f74649e40e1291648e84f7e34954ca。

FTM 探针：ftlc `__cpp_lib_expected 202202L`，gcc=clang=202211L → 值旧，属已知 #701。
**判定：支持**（功能三方一致；宏值记 #701）。
