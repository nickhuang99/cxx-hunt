# issue-draft — ftlc rejects direct-initialization of a template-id type with a qualified template-id functional cast

状态：**候选新 bug（查重未见同形状）**，HP 复核后再决定是否提 issue。实测版本 ftlc 0.5.5 (x64-linux, HEAD 04df8fc49ed8)。

## 最小复现（`min_repro.cpp`）

```cpp
template<class T> struct S { typedef int T2; };
int main() {
    S<int>::T2 x(S<int>::T2(3));
    return x == 3 ? 0 : 1;
}
```

命令与结果（-std=c++11 -O0，三方）：
- gcc 16.2.0 / clang 23.1.7：cc=0，run=0（x 被初始化为 3）
- ftlc 0.5.5：cc=1
  `min_repro.cpp:6:28: error: expected ')' but found '('`

## 真实世界形状（分布类 param_type 构造）

```cpp
#include <random>
std::normal_distribution<double> d(std::normal_distribution<double>::param_type(1.5, 2.5));
```

gcc/clang cc=0，运行 `mean=1.5 stddev=2.5`；ftlc cc=1 `error: expected ')' but found '('`。
本批次 9 个分布 feature 的 `probe_param_type.cpp` 都以此形状复现（normal / lognormal / chi_squared / cauchy / fisher_f / student_t / discrete / piecewise_constant / piecewise_linear）；
std 形状的最小版：`std::vector<int> v(std::vector<int>::size_type(3));` 同样 ftlc cc=1。

## 触发条件（实测缩小）

| 写法 | ftlc | gcc/clang |
|---|---|---|
| `S::T2 x(S::T2(3));`（非模板嵌套 typedef） | OK | OK |
| `S<int>::T2 x(S<int>::T2(3));` | **拒** | OK |
| `S<int>::T2 x = S<int>::T2(3);` | OK | OK |
| `S<int>::T2 x{S<int>::T2(3)};` | OK | OK |
| `S<int> s(S<int>::P(1.0));`（P 为嵌套类） | **拒** | OK |
| `std::vector<int> v(std::vector<int>::size_type(3));` | **拒** | OK |
| 同代码 -std=c++17/c++20/c++23 | 同样拒 | OK |

即：声明的类型说明符是 template-id（`S<int>` / `S<int>::T2`），而声明符括号里的初始化以**同一个 qualified template-id** 的函数式转型开头时，
ftlc 把 `x(...)` 解析成函数声明，在 `(` 处报错。改用花括号或 `=` 均可绕过。

## 标准依据

C++11 [dcl.init]/16（直接初始化）+ [expr.type.conv]（函数式转型 `T(expr)`）+ [dcl.ambig.res]/1：`T x(T(3));` 中 `T(3)` 不能是参数声明，因此是对象声明。
gcc 16.2.0 / clang 23.1.7 均接受（实测）。

## 源码线索（只读，未改）

`src/front/parse_decls.cpp` 的 `Parser::starts_with_functional_cast`（HEAD 04df8fc 第 2979 行起）与声明/函数二义消解路径：
非模板 `S::T2` 走得到正确路径，template-id `S<int>::T2` 的 `qual_chain` 之后未把 qualified template-id 识别为类型，声明被当成函数声明。
（此为定位线索，未提交补丁。）

## 查重

见 `dedup-search.txt`。与 closed #688（函数式转型实参含调用被解析为声明）形状不同；与 open #1186（`d::M<T> result(d::M<T>::null)` 报 `expected ')' but found '::'`）是相邻问题但报错 token 与构造不同。建议作为新 issue，正文交叉引用 #1186。

## Known 关系

- 非 FTM 问题，与 known #701（feature-test 宏）无关。
- 与 known #1002/#1080/#1141 无关。
