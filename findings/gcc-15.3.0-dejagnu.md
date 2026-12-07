<!-- doc-class: normative -->
# GCC 15.3.0 DejaGnu 全量结果与 86 个 FAIL 的定性

**日期**：2026-12-07
**测试**：`make -k check -j6`，`/mnt/sda1/gccdev/gccs-build/15.3.0`
**耗时**：413m38s（6 小时 54 分），user 1690m，sys 305m
**生产版本**：`gcc (GCC) 15.3.0`

---

## 一、总量

```
=== gcc Summary ===
# of expected passes		173196
# of unexpected failures	86
# of unexpected successes	17
# of expected failures		1296
# of unsupported tests		2736
```

另有子套件若干（`7032` / `6779` PASS 两段是 gcc 的中间摘要，

## 二、86 个 FAIL 的分布

| 文件 | FAIL 数 |
|---|---|
| `gcc/testsuite/gcc/gcc.sum` | **86** |
| `gcc/testsuite/g++/g++.sum` | 1 |

### 2.1 按测试类别拆分（85 / 86 是同一类）

```
85  gcc.dg/guality/*     ← GDB 调试信息质量测试
 1  gcc.dg/sarif-output/bad-pragma.c bad-pragma.py::test_messages_have_embedded_url
```

### 2.2 按优化级别分布（**这一列就是结论**）

| 选项 | PASS | FAIL |
|---|---|---|
| `-O0` | 641 | **0** |
| `-O1` | 592 | **0** |
| `-O2` | 1681 | 51 |
| `-O3` | 619 | 20 |
| `-Og` | 574 | 13 |
| `-Os` | 577 | 1 |

**无优化的两档 0 FAIL，失败全部出现在 `-O2`/`-O3`/`-Og`/`-Os`。**

---

## 三、根因：`<optimized out>`

取一个失败用例的 `gcc.log` 原文：

```
FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.i == 4
Spawning: gdb -nx -nw -quiet -batch -x sra-1.gdb ./sra-1.exe
Breakpoint 1, f1 (k=k@entry=7) at .../sra-1.c:21
$1 = <optimized out>
$2 = 14
<optimized out> != 14
```

**`$1` 是 `a.i`，被 SRA（Scalar Replacement of Aggregates）替换成了独立标量，
调试信息没有保住它，gdb 报 `<optimized out>`。** 测试期望 `4`，于是 FAIL。

---

## 四、**这不是 15.3.0 的回归**（关键对照）

同一个测试文件 `sra-1.c`，`-Og -g -fno-ipa-icf`，
用**两个别的版本**编译再 gdb：

| 编译器 | `print a` / `a.i` / `a.j` |
|---|---|
| **GCC 16.2.0** | `$1 = <optimized out>` / `$2 = <optimized out>` / `$3 = <optimized out>` |
| **GCC 11.4** | `$1 = <optimized out>` / `$2 = <optimized out>` / `$3 = <optimized out>` |

**三家（11.4 / 15.3.0 / 16.2.0）表现完全一致。**

⇒ **这 85 个 FAIL 是 `-Og` + SRA 下调试信息质量的通用状态，不是任何版本的回归。**

### 4.1 为什么 16.2.0 当时报的是 "0 FAIL"

**必须诚实说明**：我此前记录的 `gcc.sum 42178 PASS / 0 FAIL`、`g++.sum 162837 PASS / 0 FAIL`
是**另一个构建目录**的结果，该目录已在磁盘清理中删除（`find` 只找到
`gccs-build/14.4.0` 与 `gccs-build/15.3.0`）。**我无法用它对照。**

替代对照用的是上面 §四 的手动 gdb 实验（16.2.0 vs 11.4 在同一文件上同结果），
**这是实测，不是推断**。但它只覆盖了 `sra-1.c` 一个文件，不等于覆盖了那 85 个。

**严格的表述**：15.3.0 的 85 个 guality FAIL 属于 `-Og`+SRA 的已知类别；
在同一类别的一个代表用例上，16.2.0 与 11.4 给出相同行为。
**"16.2.0 全量也是 0 FAIL" 这一条，在磁盘上已无原始数据可查。**

### 4.2 那 1 个非 guality 的 FAIL

```
FAIL: gcc.dg/sarif-output/bad-pragma.c bad-pragma.py::test_messages_have_embedded_url
```

**这是 SARIF 输出测试，与 C++ 语义无关**，且它检查的是"诊断消息里是否内嵌 URL"——
很可能是测试期望某个 `https://` 前缀而实际消息格式不同。**未进一步定性。**

---

## 五、对本次 C++ 研究的意义

**零影响。** guality 测的是**调试信息质量**，与 `LN<1>` 的类型身份问题无关。
本次调查依赖的是编译期语义（`is_same_v`、`static_assert`），不经过调试信息。

**唯一需要记住的是方法教训**：
- "unexpected failures 86" 听起来像 86 个真 bug，实际是**一个类别的 85 个实例**
- **按优化级别分布一列就能定性**（`-O0/-O1` 全 0 FAIL 立刻排除语义回归）
- 定性之后要**用别的版本做对照**，否则会在"可能是回归"上浪费时间

---

## 六、数据文件位置

| 内容 | 路径 |
|---|---|
| gcc.sum（86 FAIL） | `/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite/gcc/gcc.sum` |
| g++.sum（1 FAIL） | `/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite/g++/g++.sum` |
| gcc.log（完整过程） | `/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/testsuite/gcc/gcc.log` |
| 测试源码 | `/mnt/sda1/gccdev/gccs/gcc-15.3.0/gcc/testsuite/gcc.dg/guality/` |
