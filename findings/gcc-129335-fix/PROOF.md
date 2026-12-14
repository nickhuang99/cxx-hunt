<!-- doc-class: normative -->
# GCC c++/129335 严格红绿取证（用操作员/报者的 godbolt 原始例子）

操作员质疑（2026-12-14）："我不懂你的 fix，我用 godbolt 测；先向我证明它真的 ICE，证据在哪？你修好的 gcc 真的能把报者的例子编译成功吗？" 本文用**操作员给的两个原始例子**重新取证，不依赖我之前的简化或上游 patch 附的测试。

## 一、两个例子的关键差别（解释操作员的困惑）

| 例子 | 形式 | 是否 ICE（未修 gcc15.3） |
|---|---|---|
| https://www.godbolt.org/z/sM7njsvK4 （操作员第一个） | `Outer<1>::Io<int,2> x{Span<int,2>{}};` —— 显式指定模板实参的直接初始化 | **否**，rc=0，无 ICE |
| https://www.godbolt.org/z/vqKhr13Mx （报者原始 + 操作员第二个） | `template<class T,int N> auto make(){ return Outer<0>::Io(Span<T,N>{}); }` —— 在模板里用**函数式 CTAD**推导实参 | **是**，rc=1，ICE |

我之前的报告用上游 patch 附的 80 行测试触发 ICE，但没讲清操作员的第一个例子本就不崩——表述不清，本文件纠正。

## 二、ICE 铁证（未修 gcc 15.3.0 + 报者例子 vqKhr13Mx）

```
$I=/mnt/sda1/gccdev/gccs-install/15.3.0/bin/g++   # 未修的官方安装版
$I -std=c++23 /tmp/op-vq.cpp -o /tmp/op-vq-red.bin
rc=1
/tmp/op-vq.cpp: In instantiation of 'auto make() [with T = int; int N = 4]':
/tmp/op-vq.cpp:9:25:   required from here
/tmp/op-vq.cpp:3:42: internal compiler error: in tsubst, at cp/pt.cc:16714
```

## 三、修好的 gcc 完整成功（同一例子 vqKhr13Mx）

补丁 = Richard Qin 上游 patch（gcc-patches 2026-12-05），应用到 `/mnt/sda1/gccdev/gccs/gcc-15.3.0/gcc/cp/pt.cc`，`patch -p1` 4 hunk 全中，重编 cc1plus（`/mnt/sda1/gccdev/gccs-build/15.3.0/gcc/cc1plus`，mtime Dec14 18:13）。

```
$B=/mnt/sda1/gccdev/gccs-build/15.3.0/gcc
# 1) cc1plus 语法编译
$B/cc1plus -std=c++23 /tmp/op-vq.cpp -o /tmp/op-vq.s
   → rc=0, ICE=0, error=0
# 2) 完整编译+链接+运行（-B 让系统 g++ 用新 cc1plus）
g++ -std=c++23 -B$B -c /tmp/op-vq.cpp -o /tmp/op-vq.o   → rc=0
g++ /tmp/op-vq.o -o /tmp/op-vq.bin                       → rc=0
/tmp/op-vq.bin                                            → rc=0
```

**结论：修好的 gcc 能把报者的例子编译、链接、运行全部成功。** 这是操作员要的证据。

## 四、无回归（操作员第一个例子 sM7njsvK4）

```
未修 rc=0 ICE=0 error=0
修好 rc=0 ICE=0 error=0
```
两者一致——补丁不改变本就合法/可得的用例。

## 五、我修的是什么（一句话讲清）

`inherited_ctad_tweaks()`（gcc/cp/pt.cc）处理"派生类继承基类构造函数 +  deduction guide"时，没把外层模板实参 `outer_args` 代入被继承构造函数的 `USING_DECL_SCOPE`。当这个类模板嵌套在外层模板里、又用函数式 CTAD 在模板上下文中推导时，作用域仍带外层模板参数，与内层 deduction guide 的参数层级不匹配 → `tsubst` ICE。补丁把 `outer_args` 代入 scope 后再配对，消除层级错配。

**状态**：本地源码树已修、已重编、已红绿验证、已能完整编译运行报者例子。**未提交 upstream**（需操作员授权、人类身份、逐字复核）。备份 `pt.cc.pre-129335-fix.bak` 可还原。
