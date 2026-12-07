<!-- doc-class: normative -->
# 开发方式转变：从「跑二进制」到「读源码 + gdb 进编译器内部」

**这份文档记录操作员指出我方法错误的全部内容，以及我实测验证的结果。**

---

## 0. 操作员的原话与它的含义

> "you are developer and no binary is useful for you, you have to git clone all version of
> gcc/clang source and build from scratch. study my diary and official website to learn how
> to do development."

**我此前的做法（错的）**：
- 下载预编译二进制（clang 20/21/22/23 官方 release）
- 下载 release tarball，`configure && make`
- 构造用例 → 编译 → 看 `rc` → 比较输出 → 下结论
- 版本矩阵：几十个编译器 × 几个用例 = "行为一致/不一致"

**这个做法的三个死穴**：
1. **没有 git 历史** → 无法 `git log` 查「这个函数是哪个 commit 加的、为什么加」
2. **无法 bisect** → 只知道"哪个版本变了"，不知道"哪次提交、因为什么"
3. **不能进入编译器内部** → 只能看输入输出，不能看中间状态

**我永远只能回答"是什么"，不能回答"为什么"。**

---

## 1. 操作员的方法，在日记里有明确记录

**来源**：`/mnt/sda3/diabloforum/public_html/2021.htm`，第 1221-1226 行（正文）

```
../gcc-11-20210221/configure CFLAGS='-ggdb3 -O0' CXXFLAGS='-ggdb3 -O0' LDFLAGS=-ggdb3 \
  --prefix=/home/nick/tmp/gcc-11-20210221_install \
  --disable-bootstrap --disable-multilib \
  --enable-languages=c++ --enable-gcc-debug

../gcc-10.2.0/configure CFLAGS='-ggdb3 -O0' CXXFLAGS='-ggdb3 -O0' LDFLAGS=-ggdb3 \
  --prefix=/home/nick/Downloads/gcc-10.2.0/gcc-10.2.0-install \
  --disable-bootstrap --disable-multilib \
  --enable-languages=c++ --enable-gcc-debug
```

**操作员自己写的理由（原文）**：

> "这个时候我才意识到**如果我编译 gcc 的时候配置恰当我是可以用 gdb 来看这些信息的**，
> 可是我似乎编译的时候配置有些问题吧？"

> "配置的时候因为是 native build，我不想使用 bootstrap，这个不是推荐的做法，
> 但是**我的目的是为了能够使用 gdb 运行 gcc**，所以，这个不是大问题，而且速度要快很多。
> 同时禁止优化方便 debug with gdb"

**关键三行**：
- `CFLAGS='-ggdb3 -O0'` —— 带完整调试信息、禁优化
- `--enable-gcc-debug` —— GCC 自己的调试支持
- `--disable-bootstrap` —— 为了快，代价是少了三阶段自检（操作员明确知道这个 trade-off）

**然后他遇到了真实困难，也是他记下来的**：

> "使用 gdb gcc 遇到了一个大的困难：**怎么 debug vfork 的子进程呢？** 应该是一个常见的问题吧？
> 还没有 google，我猜想是 gdb attach pid 之类的吗？但是另一个问题是 cpp 呼叫的子进程代码似乎不在
> cpp 里，似乎是用 pipe 传递结果。我从 makefile 里看到 **incpath.c 被编入了一个 libbackend.a 的静态库**，
> gcc 的架构相当的复杂。明天再看吧。今天忙了半天就忙了一个编译"

**这段话精确描述了 GCC 的进程架构**：driver (`gcc`) → vfork → `cc1plus`。
`incpath.c` 在 `libbackend.a` 里，被链进 `cc1plus`，不在 driver 里。
**这正是我要 gdb 时必须直接跑 `cc1plus` 而不是 `g++` 的原因** —— 而这是操作员 2021 年就遇到的问题。

---

## 2. 官方文档给出的工具：`gcc/gdbinit.in`

GCC 源码自带 `gcc/gdbinit.in`（本地 `/mnt/sda1/gccdev/gcc-16.2.0/gcc/gdbinit.in`，9592 字节）。
它定义了**进入编译器内部的专用命令**：

| 命令 | 作用 |
|---|---|
| `pt` | 打印 tree 节点的完整结构 |
| `ptc` | 打印 tree 的 code |
| `pct` | 用 C 语法打印 tree |
| `pbs` | 在 cc1plus 里打印**绑定栈**（binding stack） |
| `pcfun` | 打印当前函数 |
| `pel` | 打印 expanded location |
| `break-on-diagnostic` | 在 `diagnostic_show_locus` 下断点 —— **每次发诊断时中断** |
| `b fancy_abort` | **ICE 时中断** |
| `b internal_error` | `internal_error` 时中断 |

**这套工具就是我此前完全没有的"眼睛"。**

---

## 3. 我实测：用 gdb 进入 GCC 内部（已成功）

### 3.1 环境

| 项 | 值 |
|---|---|
| cc1plus | `/mnt/sda1/gccdev/install/libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus` |
| 调试段 | `readelf -S` 有 **8 个 `debug_` 段** ✅ |
| gdb | GNU gdb 10.1 |
| gdbinit | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/gdbinit.in` |

### 3.2 第一次命中：`dependent_opaque_alias_p`

```bash
gdb -q -batch \
  -ex "set pagination off" \
  -ex "source /mnt/sda1/gccdev/gcc-16.2.0/gcc/gdbinit.in" \
  -ex "directory /mnt/sda1/gccdev/gcc-16.2.0/gcc/cp" \
  -ex "break dependent_opaque_alias_p" \
  -ex "run -quiet -std=c++20 <INC> gdb1.cxx -o /dev/null" \
  -ex "bt 6" \
  --args /mnt/sda1/gccdev/install/libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus
```

**输出**（实测）：

```
Breakpoint 1, dependent_opaque_alias_p (t=0x7ffff7b55d20) at ../../gcc-16.2.0/gcc/cp/pt.cc:6882
#0  dependent_opaque_alias_p (t=0x7ffff7b55d20) at gcc/cp/pt.cc:6882
#1  push_template_decl (decl=<optimized out>, ...) at gcc/cp/pt.cc:6401
#2  build_self_reference () at gcc/cp/class.cc:9465
#3  begin_class_definition (t=...) at gcc/cp/semantics.cc:4239
#4  begin_lambda_type (lambda=...) at gcc/cp/lambda.cc:165
#5  cp_parser_lambda_expression (parser=...) at gcc/cp/parser.cc:12781
```

**这条调用栈是纯行为方法永远拿不到的信息**：它告诉我 `dependent_opaque_alias_p`
**在解析 lambda 的时候就已被调用**（`cp_parser_lambda_expression` → `begin_lambda_type` →
`build_self_reference` → `push_template_decl` → `dependent_opaque_alias_p`），
而不是等到实例化阶段。

### 3.3 `pt` 命令：打印 tree 内部结构

```bash
-ex "pt t"
```

**输出（实测，节选）**：

```
 <record_type 0x7ffff7b55d20 ._anon_0 cxx-odr-p type_5 VOID
    align:8 warn_if_not_align:0 symtab:0 alias-set -1
    canonical-type 0x7ffff7b55c78 context <translation_unit_decl 0x7ffff79ce000 gdb1.cxx>
    template-info <template_info 0x7ffff7b50bb8
        template <template_decl 0x7ffff79bdbb0 ._anon_0 type <record_type 0x7ffff7b55c78 ._anon_0>
            VOID gdb1.cxx:1:38
            parms <tree_list ... purpose <integer_cst 0x7ffff79c83d8 constant 1>
                value <tree_vec 0x7ffff7b6b1a0 length:1
                    elt:0 <tree_list 0x7ffff7b50b68 value <parm_decl 0x7ffff79bdb28 N>>>>
            full-name "template<int N> struct<lambda>"
        args <tree_vec 0x7ffff7b6b1c0 length:1
            elt:0 <template_parm_index 0x7ffff79ac540 ... index 0 level 1 orig_level 1>>>
```

**读出来的关键信息**：
- 被查的 `t` 是一个 **`record_type`**（`. _anon_0`）—— 即 lambda 的**闭包类型**，而不是"别名模板类型"
- 它的 `canonical-type` 是**另一个** `record_type`（`0x7ffff7b55c78`）
- `template-info` 里记住了它属于 `template<int N> struct<lambda>`
- 而 `args` 是 `template_parm_index`（依赖的 N），`purpose` 是 `integer_cst constant 1`

**这解释了 GCC 的 opaque 判断为什么能生效**：闭包类型作为 `record_type` 被**保留下来**
（`0x...5d20`），并且 linked 到它的 template-info。同一个 `LN<1>` 第二次出现时，
GCC 找到的是**同一个** `record_type`，于是 `is_same` 为 true。

---

## 4. 方法转变带来的直接成果：找到了 GCC 那句注释

用「读源码」的方式（不是跑二进制），我在 `gcc/cp/pt.cc` 找到了：

```c
/* Treat a dependent decltype(lambda) alias as opaque so that we
   don't prematurely strip it when used as a template argument.
   Otherwise substitution into each occurrence of the (stripped)
   alias would incorrectly yield a distinct lambda type.  */
```

**这句话直接回答了我用几十个编译器矩阵都回答不了的问题**：
GCC 认为「产生不同的 lambda 类型」是 **incorrectly**，所以专门做了 opaque 处理。
**这与 CWG 2794 委员会「ought to be well-formed」的立场一致。**

**而我此前的方法是：跑 GCC 和 clang，看到行为不同，说"GCC 对 clang 错"。**
**那是在没有读实现的情况下猜谁对。**

---

## 5. 已经启动 / 待完成的基础设施

| 项 | 状态 |
|---|---|
| GCC 全历史 clone `github.com/gcc-mirror/gcc` | **进行中**（`/mnt/sda1/gccdev/src-git/gcc`） |
| LLVM 全历史 clone `github.com/llvm/llvm-project` | **进行中**（`/mnt/sda1/gccdev/src-git/llvm-project`） |
| GCC 带调试信息构建 | 已有（`cc1plus` 有 8 个 debug 段） |
| clang 带调试信息构建 | **缺** —— 现有是 `Release`，**0 个 debug 段**，gdb 进不去 |

**`--filter=blob:none` 的理由**：保留**完整 commit 历史**（`git log`/`bisect` 可用），
但按需下载文件内容。这样既拿到我缺的东西（历史），又不吃光磁盘。
`sda1` 当前剩 113G。

**clang 的 debug 构建是下一个必须做的事** —— 没有它，我就无法看到 clang 那一侧的内部状态，
只能继续用"clang 没有那个节点"这种**间接推断**（我在
`clang-source-alias-template.md` 里已标注那是推断，不是实测）。

---

## 6. 我此前工作的处置

**保留（方法正确、结论有效）**：
- `cwg-2794-standard-defect.md` —— 查 CWG open issue 的做法是对的，标准条文引用有效
- `standard-analysis-temp-alias-5.md` —— 条文分析有效
- 全部最小用例（a1-a8、s1-s4、fx1-fx5、b1-b2）—— 用例本身可复用

**降级（结论需重做）**：
- `lambda-closure-type-alias.md` 里「clang 有 bug」的定性 —— 已由 CWG 2794 推翻
- 9 个 clang 版本的矩阵 —— **它证明的是"行为跨版本一致"，不是"哪一方正确"**。
  作为证据它有效，作为结论依据它不够。

**新增（本轮）**：
- `clang-source-alias-template.md` —— clang AST 无 alias 节点（实测）
- `gcc-opaque-alias-lambda.md` —— GCC 的 opaque 机制与注释（实测源码）

---

## 7. 下一步：按操作员的方法补齐

1. **等 GCC / LLVM 全历史 clone 完成** → `git log -S dependent_opaque_alias_p` 查这个函数何时加入、commit message 说了什么
2. **构建 clang RelWithDebInfo + assertions** → 用 gdb 进 clang 内部，看 `TransformType` 对 `DecltypeType`+`LambdaExpr` 的实际路径
3. **用 `git bisect`** 定位 GCC 是哪个版本开始做 opaque 处理 —— 这才是"哪一次提交改变了行为"
4. **验证 GCC 的 FIXME**：`/* FIXME These lambda checks don't recognize deeply nested lambda subexpressions */`
   —— 我测的 fx1-fx5 全部 GCC 都识别了，**说明 FIXME 描述的缺口需要更极端的构造才能触发**，这是从源码读出来的、可验证的假设
5. **用 `break-on-diagnostic`** 在 clang 报 `no known conversion` 的那一刻中断，看它比较的两个类型到底是什么

---

## 8. 一句话总结这次转变

**我之前是在"测试编译器"，现在开始"开发编译器"**——前者只能得到差异，后者才能得到原因。
操作员说的 "no binary is useful" 不是字面意思（二进制当然要用），
而是：**只靠二进制，你永远是个黑盒用户，不是开发者。**
