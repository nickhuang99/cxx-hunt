<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — GCC Coding Conventions

来源：https://gcc.gnu.org/codingconventions.html
读取时间：2026-12-08

## 关键要点

### 1. 总纲
- 除 GNU Coding Standards 外的额外约定；新代码必须遵守。
- 改现有代码以符合约定时，最好与其它改动分开提交。

### 2. Documentation
- 所有命令行选项（含 `--param`）必须写进 GCC manual。
- 任何有文档的行为改变必须同步改 manual。
- tree / RTL 数据结构与接口的文档必须保持完整最新。

### 3. ChangeLogs
- ChangeLog 条目是 git commit message 的一部分，自动进对应 ChangeLog 文件。
- 生成模板：`./contrib/mklog.py`；检查脚本：`git gcc-verify` alias。
- 格式组件：git_description / committer_timestamp / additional_author / changelog_location /
  pr_entry / changelog_file / changelog_file_comment / co_authored_by。
- **ChangeLog files, DATESTAMP, BASE-VER and DEV-PHASE 只能单独修改，不能与其它文件一起。**
- 表格里变更的文件若没在 ChangeLog 提及 → error；反之亦然。

### 4. Portability（与我的补丁直接相关）
- **GCC 15 及以后**：`gcc`、`libcpp`、`fixincludes` 目录可用 C++14；可用 `long long`（若 host 支持）。
- `libiberty` / `libdecnumber` 必须用 C，至少 ANSI C89 / ISO C90 host 编译器。
- C 代码避免 pre-standard 函数定义、不必要的原型、已弃用的 PARAMS 宏。
- 优先 ISO C string 函数（memcmp/memcpy/memmove/memset/strchr/strrchr），旧函数（bcmp/bcopy/bzero/index/rindex）禁用且部分被 poison。
- extern 函数原型只应在头文件里；函数定义排在使用前以减少原型。

### 5. Makefiles
- 不用 `touch`，用 `$(STAMP) foo`。

### 6. Testsuite Conventions（重要）
- 每个语言/库特性、每个 warning 都应有 testcase 全面覆盖。
- **每个修复的 bug 都应有一个 testcase 检测回归。**
- 运行时失败用 `abort()`、成功用 `exit (0)`。
- 编译期测试可用 autoconf 技巧：`extern char x[(EXPR) ? 1 : -1];`（EXPR 非零才编译过）。
- testcase 注释里应给出来源（提交者 / bug 报告 / PR 引用）。
- 若 testcase 本身错误但改进后可能在某些平台暴露新失败：删旧的、加新名字的（帮回归检查器区分真回归与测试改进）。

### 7. Diagnostics Conventions
- 弃用全局 `input_location` 和隐式用它诊断函数；优先传递源自明确 token 的 location。
- 用 GCC 特有格式：`%qs`、`%< %>` 引用、`%m` errno、`%qE`/`%E` 标识符。
- `error`=用户代码缺陷；`sorry`=正确输入但未实现功能；`warning`=建议性；`inform`=附加说明；
  `internal_error`=任何用户输入都不应触发的条件（ICE）。Assertion 失败不应由无效输入触发。
- 所有诊断应是完整句子，不含英语片段替换，便于翻译。

### 8. 拼写/术语（摘录最易错的）
- American spelling（-ize/-or），非 British（-ise/-our）
- "back end"(名词) / "back-end"(形容词)；"frontend" 拼作 "front end"/"front-end"
- "testcase"/"testsuite" 一个词，非 "test case"/"test suite"
- "bug fix"(名词)/"bug-fix"(形容词)，非 "bugfix"
- "filename" 一个词；"file name" 是错的
- "nonzero" 非 "non-zero"
- GCC=Gnu Compiler Collection；G++；命令行用小写 gcc/g++（Texinfo 用 @command）

### 9. C/C++ / Python 约定（本轮 web_fetch 全文补读，35832 chars 完整）

#### C and C++ Language Conventions
- 编译器必须能用 `-Wall -Wextra` 干净构建。
- **Assertions**：用 `gcc_assert (EXPR)` 检查 invariant；用 `gcc_unreachable ()` 标记不可达处（不要 `gcc_assert (0)`）；
  **用户输入绝不能用 gcc_assert/gcc_unreachable 校验**（昂贵检查用 `gcc_checking_assert`，受 `--enable-checking` 控制）；不要 `abort`。
- **Character Testing**：用 `safe-ctype.h` 的 `ISALPHA` 等宏，不用 `<ctype.h>` 的 `isalpha`（避免 locale 依赖）。
- **Error Node Testing**：比较 `error_mark_node`，不要比 `TREE_CODE == ERROR_MARK`。
- **Parameters Affecting Generated Code**：内部数值参数用 `--param` 控制，不要硬编码。
- **Line Length**：最多 80 列。
- **Names**：宏在需要辨识时用 ALL_CAPS、包装函数的宏用小写；其它名字小写 + 下划线。
- **表达式格式**：`!x`/`~x`/`-x`（无空格）、`(type) x`（cast 后有空格）、`type *f (void)`（指针返回类型空格在 * 后）。

#### C++ Language Conventions（与我的 aggr_printing_guard struct 直接相关）
- 总纲："be reasonable"，非常规用法须求社区 review。
- **Variable Definitions**：变量在首次使用处定义（现有代码可在函数顶部定义）。
- **Struct/Class 选择**：能在 C 中不变使用的用 `struct`，其余用 `class`；同一 class-key 贯穿所有声明。
- **Class**：单继承允许、public 继承表 is-a、避免复杂层次、虚析构（有虚函数/虚基类时）、数据成员尽量 private。
- **Constructors**：所有构造函数在数据成员初始化列表里初始化成员，而非函数体；有虚函数/虚基类须虚析构。
- **Conversions**：单参数构造函数几乎总要 `explicit`；避免转换运算符。
- **Default Arguments**：必须是 POD 值（不跑构造函数）；虚函数不要默认参数。
- **Templates**：非平凡模板考虑放到以 `void*` 为参数的非模板基类上，避免编译器膨胀。
- **RTTI**：默认禁止，编译器必须能用 `-fno-rtti` 干净构建。
- **Exceptions**：**异常与 throw 规格禁止**，编译器必须能用 `-fno-exceptions` 干净构建。
- **Standard Library**：允许使用，但不能用于 GC 数据 i18n；长期代码继续用 printf 风格 I/O 而非 `<iostream>`。
- **Formatting**：成员函数数据成员前缀 `m_`、静态成员 `s_`；模板参数名 CamelCase；成员在类外定义；
  lambda-introducer 与参数列表间有空格（`auto l = [&] (tree arg) { ... };`）。
- **Python**：PEP 8，flake8 校验。

#### 对我那个补丁的直接影响（重要）
我的 `aggr_printing_guard` 是 struct + 构造函数 `: ty (t), slot (-1)`（初始化列表，符合约定），
但成员 `ty` 是**死字段**（全文件零读取）→ 违反"be reasonable"与 Struct 定义规范；
`tree ty` 成员名没有 `m_` 前缀（虽 struct 不受 class 的 m_ 规则约束，但死字段本身应删除）。
违反 80 列 / cast 空格等需 check_GNU_style.sh 实测。
- 若要提交：必须写 testcase（当前只有最小用例，没进 gcc/testsuite/），
  且诊断若改动需符合 Diagnostics Conventions。
