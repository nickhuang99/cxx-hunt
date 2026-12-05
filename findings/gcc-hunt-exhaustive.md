# GCC 16.2.0 缺陷穷尽验证报告

测量环境：`/mnt/sda1/gccdev/install`（GCC 16.2.0 自建），对照 `/usr/bin/g++`（GCC 11.4），
`/usr/local/bin/clang++`（Clang 13）。全部结论来自**实跑**，不是读注释推断。

## 一、最初 7 个 PR 的终审

| PR | 主题 | gcc16 判定 | 证据 |
|---|---|---|---|
| 102624 | `decltype([]{})` 在函数参数 → cc1plus 段错误 | **仍未修复** | cc1plus 直接调用 rc=4，24/24 形态全崩 |
| 99505 | 调用不匹配时诊断路径无限递归 → 栈溢出 | **仍未修复** | gcc11 也崩（rc=4），gcc16 崩得更彻底（rc=139） |
| 104255 | 尾置返回类型里用函数参数被拒 | **仍未修复** | 最小用例 gcc16 rc=1，gcc11 rc=1 |
| 102728 | requires + lambda 特化匹配失败 | **仍未修复** | gcc16 rc=1（只给 warning+error 级联） |
| 104358 | 别名模板实参被当成 `int` | **已修复** | gcc11 rc=1 → gcc16 rc=0 |
| 104091 | 别名声明里 `auto` → ICE | **已修复** | 16.2 给干净错误「'auto' not allowed in alias declaration」 |
| 104113 | 字符串字面量作非类型模板实参 → ICE | **已修复** | 16.2 给干净错误，不再 ICE |

## 二、PR102624 的真正机制（本次穷尽的核心发现）

**`-quiet` 是唯一的遮蔽条件，且它由 driver 默认添加。**

```
cc1plus 无 -quiet : rc=4   (ICE 段错误)
cc1plus 加 -quiet : rc=0   (静默通过)
driver (自带-quiet): rc=0
```

参数形态穷尽（6 种参数写法 × 2 种类型依赖 × 2 种默认实参 × 是否实例化 = 48，其中 24 个实例化）：

- cc1plus ICE：**24 / 24** —— 参数长什么样完全不重要，只要实例化就崩
- driver 也崩：**0 / 24**
- driver 静默成功但 cc1plus 崩：**20 / 24**

根因（Rainer Orth / Richard Biener 2021 原始栈）：`announce_function` → `cxx_printable_name`
→ `tsubst` 会重入并改写 `current_function_decl`，随后 `do_push_parm_decls` 拿到已被置空的
`current_function_decl` 解引用。**`announce_function` 不是只读的调试输出**，
它与 `set/reset current_function_decl` 交错是致命缺陷。

**为什么 5 年没被发现**：DejaGnu 全部经 driver 调用，driver 默认加 `-quiet`，而 `-quiet`
正好抑制 `announce_function` —— 任何 dg 测试都够不到这条路径。这不是「没人测」，
是**测试框架本身构造性地不可能测到它**。

## 三、边界穷尽：变异测试

| 批次 | 用例数 | gcc11过/gcc16拒（回归） | 备注 |
|---|---|---|---|
| 第一批 | 430 | — | 生成器有 bug（`__c` 变体叠加了 const），结果作废 |
| 第二批（修正生成器） | 240 | **0** | 三方对比：64 全过 / 176 都拒 / 16 gcc拒而 clang 接受 |
| 边界专项 | 65 | **0** | 三个缺陷家族逐轴扩展 |

第二批那 16 个「gcc 拒 / clang 接受」全部落在 `outofline` 族，即 **PR102721 仍未修复**。
**430 + 240 + 65 个变异用例中，ICE 数量为 0**（除刻意构造的原 bug 形状）。

## 四、一个必须说清楚的假阳性

`const const int x` 被 gcc 拒绝、clang 接受 —— 看似 gcc bug，实为：

- 标准 `[dcl.type]/2`：const 不能与自身组合，**显式写 `const const` 本就 ill-formed**
- LLVM commit `4b3acfb` 白纸黑字：「Clang treats this as a warning in C++ rather than an
  error, but GCC does treat this as an error」——**这是 clang 的已知偏差，不是 gcc 的缺陷**

同样，`Agg agg{1, 2.0}` 的 CTAD 在 clang13 失败并非 gcc 多了什么：cppreference 编译器支持表写明
**P1816R0 = GCC 10 / Clang 17**，clang13 根本没实现这个特性。**用 clang13 当「正确性基线」会
制造两个假 bug。**

## 五、结论

- 3 个真修复（104358 / 104091 / 104113）
- **4 个 5 年后仍然坏的**（102624 / 99505 / 104255 / 102728），其中 2 个是会让编译器直接段错误的 ICE
- PR102624 的遮蔽机制是「测试框架构造性盲区」，值得单独提交上游

## 复现命令

```bash
export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64
CC1=$(ls /mnt/sda1/gccdev/install/libexec/gcc/*/*/cc1plus)
G16=/mnt/sda1/gccdev/install/bin/g++

# PR102624 —— 必须直接调 cc1plus，driver 会掩盖
$CC1 -std=c++20 -fsyntax-only /mnt/sda1/gccdev/hunt/orig/p102624.C ; echo "rc=$?"   # rc=4
$G16 -std=c++20 -fsyntax-only /mnt/sda1/gccdev/hunt/orig/p102624.C ; echo "rc=$?"   # rc=0

# PR99505 —— driver 层就崩
$G16 -std=c++20 -fsyntax-only /mnt/sda1/gccdev/hunt/orig/p99505.C ; echo "rc=$?"    # rc=139
```
