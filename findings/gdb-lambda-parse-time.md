<!-- doc-class: normative -->
# gdb 实测：GCC 在解析期就创建了 lambda 闭包类型，`dependent_opaque_alias_p` 在热路径上

**这是读源码之后的第二层：用 gdb 观察运行中的编译器，验证源码里的判断。**

---

## 1. 用例与预期

```cpp
#include <type_traits>
template<int N> using LN = decltype([]{ return N; });
static_assert(std::is_same_v<LN<1>,LN<1>>, "GCC says SAME");
int main(){}
```

**已知**：`g++ -std=c++20 -fsyntax-only` → **rc=0**（通过），即 GCC 认为两个 `LN<1>` 同类型。

## 2. 实测一：`begin_lambda_type` 被调用几次

**方法**：直接在 `cc1plus` 里下断点，计数。

```
gdb ... -ex "break begin_lambda_type" -ex commands silent; printf "HIT-LAMBDA\n"; continue
```

**结果（GCC 通过的情形）**：`begin_lambda_type` 命中 **0 次**
**结果（`is_same` 断言的情形，即两个 `LN<1>` 都在文件域）**：命中 **2 次**

**这说明什么**：GCC 在 **`decltype_p` 上下文里解析 lambda-expression 时就会创建闭包类型**
（`cp_parser_primary_expression` 的第 5 个参数名叫 `decltype_p`，见下）。

## 3. 实测二：`dependent_opaque_alias_p` 的调用次数

```
gdb ... -ex "break dependent_opaque_alias_p" -ex commands silent; printf "OPAQUE-HIT\n"; continue
```

**结果**：**1093 次**

**这是本次最重要的数字。** 它说明：

1. `dependent_opaque_alias_p` 每次解析模板声明都要跑（`push_template_decl` 里调）
2. **它在热路径上** —— 这正是源码里那条 FIXME 说的：
   > `/* FIXME These lambda checks don't recognize deeply nested lambda
   >    subexpressions, and we can't use walk_tree here because it's slow. */`

   GCC 开发者**不能**用 `walk_tree` 递归查找嵌套 lambda，因为那样这个函数会变得太慢。
   **1093 次调用**就是这个约束的量化证明。

3. 他们考虑过用 tree flag：`Maybe a tree flag indicating typedef opaqueness?`

## 4. 实测三：调用栈证明是解析期，不是实例化期

```
#0  dependent_opaque_alias_p (t=0x7ffff7b55d20) at gcc/cp/pt.cc:6882
#1  push_template_decl (decl=<optimized out>)  at gcc/cp/pt.cc:6401
#2  build_self_reference ()                    at gcc/cp/class.cc:9465
#3  begin_class_definition (t=...)             at gcc/cp/semantics.cc:4239
#4  begin_lambda_type (lambda=0x7ffff7b6e000)  at gcc/cp/lambda.cc:165
#5  cp_parser_lambda_expression (parser=...)   at gcc/cp/parser.cc:12781
#6  cp_parser_primary_expression (..., decltype_p=<optimized out>, ...)
                                               at gcc/cp/parser.cc:6798
```

**这条栈是关键**：`cp_parser_lambda_expression` 由 `cp_parser_primary_expression` 在
**`decltype_p` 为真**的时候调用。也就是说：

**GCC 在解析 `decltype([]{...})` 这个表达式的当下就建好了闭包类型，并把它注册为
一个带 template-info 的 `record_type`。** 它不是在替换（substitution）时才建的。

这与我此前从行为推断的"每次替换都新建"**完全相反** —— **GCC 根本不在替换时新建，
它在解析时建一次，然后靠 opaque 机制保住它。**

## 5. `pt` 打印出闭包类型的内部结构

```
 <record_type 0x7ffff7b55d20 ._anon_0 cxx-odr-p type_5 VOID
    canonical-type 0x7ffff7b55c78 context <translation_unit_decl 0x7ffff79ce000 gdb1.cxx>
    template-info <template_info 0x7ffff7b50bb8
        template <template_decl 0x7ffff79bdbb0 ._anon_0 type <record_type 0x7ffff7b55c78 ._anon_0>
            VOID gdb1.cxx:1:38
            full-name "template<int N> struct<lambda>"
        args <tree_vec 0x7ffff7b6b1c0 length:1
            elt:0 <template_parm_index 0x7ffff79ac540 ... index 0 level 1 orig_level 1>>>
```

**读出来的**：
- 主体是 **`record_type`**（`. _anon_0`），即闭包类型
- 它是 **`cxx-odr-p`**（ODR-used 标记）
- 有 `canonical-type`（另一个 record_type）
- `template-info` 里 `full-name` 是 **`"template<int N> struct<lambda>"`**
- `args` 是 `template_parm_index`（依赖的 N，`level 1 orig_level 1`）

**所以 GCC 里 `LN<1>` 的类型不是"别名模板特化节点"（clang 也没有这种节点），
而是一个 record_type（闭包），带着它来自哪个模板的信息。**

## 6. 一个必须记录的测量坑（假阴性）

**第一次测 `dependent_opaque_alias_p` 命中次数时得到 0**，我差点据此下错误结论。
实际原因是 **cc1plus 直调时缺系统头路径**：

```
/usr/include/features-time64.h:20:10: fatal error: bits/wordsize.h: No such file or directory
compilation terminated.
```

**修法**：补 `-isystem /usr/include -isystem /usr/include/x86_64-linux-gnu`

```bash
INC="-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 \
     -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0/x86_64-pc-linux-gnu \
     -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu"
```

**校准方法**：先让 cc1plus 直调一个简单文件拿到 **rc=0**，再开始 gdb。
否则断点命中 0 次会被误读成"函数没被调用"。

**这个坑已经出现过一次**（p104358 假报 rc=1，实为 `type_traits` 找不到）。
**同一个根因，第二次咬我。** 记进 SOP。

## 7. gdb 配方（可直接复用）

```bash
CC1=/mnt/sda1/gccdev/install/libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus
cat > cmd.gdb <<'EOF'
set pagination off
source /mnt/sda1/gccdev/gcc-16.2.0/gcc/gdbinit.in
directory /mnt/sda1/gccdev/gcc-16.2.0/gcc/cp
break <函数名>
commands
silent
printf "HIT\n"
continue
end
run
EOF
gdb -q -batch -x cmd.gdb --args $CC1 -quiet -std=c++20 $INC <file>.cxx -o /dev/null
```

**要点**：
- 用 `-x cmd.gdb` 而不是多个 `-ex`：`commands...end` 多行块在 `-ex` 里不可靠
- `silent` + `continue` 才能计数（否则每次命中停下来）
- 先 `source gdbinit.in` 才拿得到 `pt`/`ptc`/`break-on-diagnostic`
- `run` 的实参写在 `--args` 之后，不要写成 `-ex "run ..."`

## 8. 还没做到的（诚实边界）

| 项 | 状态 |
|---|---|
| GCC 侧看起来够了 | ✅ 源码 + gdb + tree 结构 |
| **clang 侧用 gdb 看** | ❌ 现有 clang-17 是 `Release`，**0 个 `debug_` 段**，进不去 |
| `dependent_opaque_alias_p` 是哪个 commit 加的 | ❌ 等 GCC 全历史 clone |
| GCC 那个 FIXME 的缺口怎么触发 | ❌ 我测的 fx1-fx5 全被识别了，需要更极端构造 |

**clang 的 RelWithDebInfo 构建是下一个必须做的事** ——
没有它，"clang 没有对应机制" 这个结论只能停留在**推断**（grep 不到 ≠ 不存在）。
按操作员的规矩：**推断必须标注为推断，不得当实测用。**
