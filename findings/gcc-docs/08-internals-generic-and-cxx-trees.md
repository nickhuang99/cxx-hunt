<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — Internals: GENERIC / C and C++ Trees / Types for C++

来源：
- https://gcc.gnu.org/onlinedocs/gccint/GENERIC.html
- https://gcc.gnu.org/onlinedocs/gccint/C-and-C_002b_002b-Trees.html
- https://gcc.gnu.org/onlinedocs/gccint/Types-for-C_002b_002b.html
读取时间：2026-12-08

## 1. GENERIC（11 章首页）
- 目的：提供**语言无关**的方式在 tree 里表示整个函数。
- 若要表达的東西能用 `gcc/tree.def` 里的 tree code 表示，那就是 GENERIC。
- **statement 定义**：值被忽略的 expression；statement 总有 `TREE_SIDE_EFFECTS`（否则被丢弃），
  但非 statement 的 expression 也可能有副作用（如 CALL_EXPR）。
- 当前编译器在 lowering 到 GIMPLE 后才做 inlining（front end 在交给 `tree_rest_of_compilation` 前就 lowering 了）。
- 子节：Deficiencies / Overview / Types / Declarations / Attributes in trees / Expressions /
  Statements / Functions / Language-dependent trees / C and C++ Trees。

## 2. C and C++ Trees（11.10）
- 描述 GCC 表示 C/C++ 源程序的内部表示：解析 → 语义分析（含报错）→ 生成 IR。
- IR 完整表示整个 translation unit；可被代码生成器用来生成机器码，也可用于源码浏览器/智能编辑器/自动文档生成器/解释器。
- **C++ 表示基本是 C 表示的超集**；唯一 C 有而 C++ 没有的构造是 GNU "nested function" 扩展。
- C/C++ 前端生成 GENERIC tree 与语言特定 tree 的混合；语言特定 tree 比 GENERIC 更高层，为方便 parser。
- 后端开发者若发现文档没记的接口，**gcc 很可能已支持该功能只是没写文档**，应发邮件 gcc@gcc.gnu.org 要求补文档。

## 3. Types for C++（11.10.1，最相关）
### cv-qualification
- C++ 里数组类型本身不带限定，限定在元素类型上；IR 里宏会自动检查底层元素类型的限定。
  例：`CP_TYPE_CONST_P` 对 `const int ()[7]`（七个 int 的数组）成立。
- `cp_type_quals()` → 返回 `cv_qualifier` 集合；当前 C++ 前端不支持 address space 限定。
- `CP_TYPE_CONST_P` / `CP_TYPE_VOLATILE_P` / `CP_TYPE_RESTRICT_P` / `CP_TYPE_CONST_NON_VOLATILE_P`。

### 通用 type 宏
- `TYPE_SIZE`：表示类型所需位数（INTEGER_CST），不完整类型为 NULL_TREE。
- `TYPE_ALIGN`：对齐位数（int）。
- `TYPE_NAME`：返回类型的 **TYPE_DECL**（不是 IDENTIFIER_NODE！）；用 `DECL_NAME` 取真名；
  对非内建/typedef/命名类类型返回 NULL_TREE。
- `CP_INTEGRAL_TYPE`（注意：C++ 里枚举不是 integral）、`ARITHMETIC_TYPE_P`、`CLASS_TYPE_P`、
  `TYPE_BUILT_IN`、`TYPE_PTRDATAMEM_P`、`TYPE_PTR_P`、`TYPE_PTRFN_P`、`TYPE_PTROB_P`
  （不含 `void*`，用 `TYPE_PTROBV_P`）。

### 具体 tree node
- `POINTER_TYPE`：指针与指向数据成员的指针；`T X::*` 时 `TYPE_PTRMEM_CLASS_TYPE`=X、
  `TYPE_PTRMEM_POINTED_TO_TYPE`=T。
- `RECORD_TYPE`：struct/class；若 `TYPE_PTRMEMFUNC_P` 则是指向成员函数的指针
  （`TYPE_PTRMEMFUNC_FN_TYPE` 是指向 METHOD_TYPE 的 POINTER_TYPE）；否则是类类型。
- `UNKNOWN_TYPE`：**"a type the knowledge of which is insufficient for a sound processing"**。
- `TYPENAME_TYPE`：`typename T::A`；`TYPE_CONTEXT`=T、`TYPE_NAME`=A 的 IDENTIFIER_NODE；
  template-id 形式时 `TYPENAME_TYPE_FULLNAME` 是 TEMPLATE_ID_EXPR。
- `TYPEOF_TYPE`：`__typeof__` 扩展；`TYPE_FIELDS` 是要求类型的表达式。

## 与 PR102624 的关联
我的崩溃是 pretty-print（`dump_aggr_type`）打印闭包类型时自引用递归。闭包类型是 class 类型 →
在 IR 里是 `RECORD_TYPE`。`decltype([]{})` 是 `TYPEOF_TYPE`？——**这是推断，尚未实测**，
需要 gdb 打印崩溃时的 `TREE_CODE (t)` 才能确认。文档本身没有描述 lambda 闭包类型的特殊 tree code，
说明它复用普通 class 类型表示（RECORD_TYPE），这与"打印时递归进 operator() 签名再回到自身"一致，
但是否有专门的 lambda 标记字段仍需查 `gcc/cp/` 源码。

## 补充阅读（Working with declarations / Functions for C++）

### Working with declarations（11.4.1）
- 通用 declaration 宏：`DECL_NAME`（IDENTIFIER_NODE）、`TREE_TYPE`、`EXPR_FILENAME`（隐式声明为 `"<internal>"`）、
  `EXPR_LINENO`、`DECL_ARTIFICIAL`（编译器隐式生成的声明，如隐式成员函数、类的 TYPE_DECL）。
- `PARM_DECL`：函数参数；**只出现在 FUNCTION_DECL 的 `DECL_ARGUMENTS` 里**。
  **`DECL_ARG_TYPE` 是实际传参用的类型，可能比 `TREE_TYPE` 宽**（如 short→int）。
  → 与 PR102624 相关：pretty-print `operator()` 参数签名时可能取 `DECL_ARG_TYPE`，
  而 `decltype([]{})` 参数的类型求值回到闭包类型自身，形成递归。**这是推断，需 gdb 实证**。
- `FIELD_DECL`：非静态数据成员；位置由 `DECL_FIELD_OFFSET` + `DECL_FIELD_BIT_OFFSET` + `DECL_OFFSET_ALIGN` 三者决定。
- `TYPE_DECL`、`VAR_DECL`（用 `DECL_SIZE`/`DECL_ALIGN` 而非 TREE_TYPE 的）、`RESULT_DECL`、`CONST_DECL`、
  `LABEL_DECL`、`DEBUG_EXPR_DECL`、`NAMESPACE_DECL`。

### Functions for C++（11.10.4）
- 函数 = `FUNCTION_DECL`；重载集 = `OVERLOAD`（不是 declaration，不能用 DECL_ 宏；
  用 `OVL_CURRENT`/`OVL_NEXT`，它们对 FUNCTION_DECL 也多态）。
- `DECL_CONTEXT` = 函数所属的类（RECORD_TYPE/UNION_TYPE）或 namespace（NAMESPACE_DECL）；
  虚函数返回实际定义它的类；友元用 `DECL_FRIEND_CONTEXT`。
- 类成员谓词：`DECL_FUNCTION_MEMBER_P` / `DECL_STATIC_FUNCTION_P` / `DECL_NONSTATIC_MEMBER_FUNCTION_P` /
  `DECL_CONST_MEMFUNC_P` / `DECL_VOLATILE_MEMFUNC_P` / `DECL_CONSTRUCTOR_P` / `DECL_COPY_CONSTRUCTOR_P` /
  `DECL_DESTRUCTOR_P` / `DECL_OVERLOADED_OPERATOR_P` / `DECL_CONV_FN_P`。
- thunk：`this += THUNK_DELTA; if (THUNK_VCALL_OFFSET) this += ...;` 然后跳 `DECL_INITIAL`。
- `DECL_LINKONCE_P`（模板实例化，链接器去重）标 FIXME 尚未实现。

### Classes（11.10.3，与闭包类型递归直接相关）
- 类类型 = `RECORD_TYPE`（struct/class）或 `UNION_TYPE`（union）；
  `CLASSTYPE_DECLARED_CLASS` 区分 class tag vs struct tag。
- 成员都在 `TYPE_FIELDS` 链表（`TREE_CHAIN` 串联），**不要依赖字段顺序**；
  `FIELD_DECL`=非静态数据成员、`VAR_DECL`=静态成员、`TYPE_DECL`=类型。
  **重载函数各自出现（无 OVERLOAD 节点）**；隐式声明的构造函数/赋值/析构也在此列。
- `TYPE_VFIELD` = 编译器生成的 vtable 指针字段。
- 每个类有 `TYPE_BINFO`；`BINFO_TYPE (TYPE_BINFO (x))` 未必等于 x（typedef/限定类型所致）。
- 关键谓词：
  - **`LOCAL_CLASS_P`**：类在函数体内声明（lambda 闭包类型正是这种）。
  - **`TYPE_OVERLOADS_CALL_EXPR`**：类重载了 `operator()`（**闭包类型的定义特征**）。
  - `TYPE_POLYMORPHIC_P`（有虚函数）、`TYPE_HAS_DEFAULT_CONSTRUCTOR`、
    `CLASSTYPE_NON_POD_P`、`TYPE_HAS_NEW_OPERATOR` / `TYPE_HAS_ARRAY_NEW_OPERATOR`、
    `TYPE_OVERLOADS_ARRAY_REF` / `TYPE_OVERLOADS_ARROW`。
- **PR102624 的 IR 机制（推断，需 gdb 实证）**：闭包类型是 `RECORD_TYPE` + `LOCAL_CLASS_P` +
  `TYPE_OVERLOADS_CALL_EXPR`；pretty-print 打印它时遍历 `TYPE_FIELDS` 里的 `operator()`，
  其参数类型 `decltype([]{})` 求回闭包类型自身 → `dump_aggr_type → dump_scope → dump_parameters →
  dump_aggr_type` 4 帧循环（与 p99505-root-cause.md 实测栈一致）。

### Namespaces（11.10.2）
- IR 根是 `global_namespace` 变量（对应 `::`）；其它 namespace/type/var/func 都从这里可达。
- namespace = `NAMESPACE_DECL`；`DECL_NAME`（global 是 `::`，未命名是 `anonymous_namespace_name`）、
  `DECL_CONTEXT`（global 为 NULL_TREE）、`DECL_NAMESPACE_ALIAS`（别名链）、`DECL_NAMESPACE_STD_P`。
- `cp_namespace_decls()` 返回 namespace 内的声明（TREE_CHAIN 串联）；**别名 namespace 不能调用它**，
  要先跟 `DECL_NAMESPACE_ALIAS` 链到非别名。无 `FIELD_DECL`/`LABEL_DECL`/`PARM_DECL`。

## 阅读状态
- 已读首页与 Types for C++、Declarations/Working with declarations、Functions for C++、
  C++ Expressions、Classes、Namespaces；**Types 首页 / Expressions / Statements 子页尚未读**。
- 官方手册对 C++ testsuite 明确标 FIXME（见 05 笔记），故实际写 testcase 要看 `gcc/testsuite/g++.dg/README` 与现有用例。
