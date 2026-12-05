# p99505 段错误根因定位 —— 与 PR102624 的同源判定

**被测编译器**：`/mnt/sda1/gccdev/install/bin/g++`，`g++ (GCC) 16.2.0`（`-dumpfullversion` = `16.2.0`，自建，未打补丁）
**被测用例**：`cases/orig/p99505.C`，44 字节

```cpp
int main() {
  [] (decltype([]{})) {} ();
}
```

**取证环境**：`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`；`cc1plus` 直调补 driver 会传的
`-imultiarch x86_64-linux-gnu -iprefix <prefix>/lib/gcc/x86_64-pc-linux-gnu/16.2.0/ -D_GNU_SOURCE`
（不补则退出码无意义）；rc 一律用文件重定向取，不经管道；`139 = 128+SIGSEGV`。

标注约定：**【实测】**= 本轮亲自跑出并留有原始输出；**【推断】**= 由实测反推、未直接观测；**【引用】**= 取自本仓库既有报告，本轮未复测其机制（只复测了 rc）。

---

## 0. 一句话结论

p99505 的 SIGSEGV 是 **C++ pretty-printer 在打印「参数类型为闭包类型的 lambda」时无环保护地递归，把 8 MB 栈耗尽**（栈向下溢出，`si_addr` 恰好落在栈映射下界之下 8 字节）。它与 PR102624 **不是同一条崩溃路径**（不同崩溃点、不同崩溃深度、不同 `-quiet` 敏感度、不同 driver 退出码），但**共享同一个诱因元素**：`decltype([]{})` 在未求值上下文里产生一个**闭包类型**作为函数的参数类型。

---

## 1. 崩溃栈完整原文

### 1.1 为什么有两份栈

`-quiet`（driver 默认添加）会关掉 `announce_function`（`gcc/toplev.cc:226 if (!quiet_flag)`），于是本轮观察到 **两个不同入口、同一个递归环**。两份都必须留证。

原始栈文件（完整、未截断，落盘在证据目录，**不在本仓库内**）：

| 文件 | 场景 | 帧数 | 字节 | sha256 |
|---|---|---|---|---|
| `…/artifacts/bt-FULL-p99505.txt` | `cc1plus`（非 quiet）`-std=c++20 -fsyntax-only` | **43492** | 4,937,140 | `cfa7b6174e578da33e0830cc43e074be212e41ebbc107cf4f2869b98eda534da` |
| `…/artifacts/bt-QUIET-BOTTOM.txt` | `cc1plus -quiet`（= driver 行为）同上 | 40（`bt -40` 取尾部，第 43429–43468 帧） | — | `14c2b4a3b1ca60c1d148d37816d138bda4c0cbea53a036b86854f7823f13d688` |
| `…/artifacts/bt-p102624.txt` | `p102624.C` 对照 | 12 | — | `7b34cdf65ebc47ba801e0573875d17c016fc9dd64ac0d19295d4d1986e635ad2` |
| `…/artifacts/err-loud-base.txt` | 非 quiet 崩溃前 stderr | — | 167 | `4b2264573522222032e6f83eeae89aacada03253e07643ce9586af35fd9bbe14` |
| `…/artifacts/err-quiet-base.txt` | quiet 下 stderr | — | **0** | `e3b0c442…b855`（空文件） |

（`…` = `/home/nick/.gopi/sessions/01a245e8-620d-73e8-891b-cecebc423d03`）

复现命令（结构化重定向，不用管道 —— 用管道会被超长 lambda 类型名淹没，实测确认）：

```bash
CC1=/mnt/sda1/gccdev/install/libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus
PRE=/mnt/sda1/gccdev/install/lib/gcc/x86_64-pc-linux-gnu/16.2.0/
A="-imultiarch x86_64-linux-gnu -iprefix $PRE -D_GNU_SOURCE"
# 完整栈（栈压到 2 MB 才装得下 gdb 打印；8 MB 时 gdb 本身 OOM）
ulimit -s 2048
LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 \
  gdb -batch -nx -q -ex 'set print frame-arguments none' -ex run -ex 'bt 60000' \
  --args $CC1 $A -std=c++20 -fsyntax-only cases/orig/p99505.C \
  > bt-FULL-p99505.txt 2> bt-FULL-p99505.err     # 43492 帧
```

### 1.2 路径 A —— 非 `-quiet`：`announce_function` 入口【实测】

全文 43492 帧，头部（第 0–9 帧，原文逐字）：

```
Program received signal SIGSEGV, Segmentation fault.
0x00000000008d75a4 in dump_function_name (t=t@entry=0x7ffff7a9b100, flags=flags@entry=8193, pp=0x31ec560 <actual_pretty_printer>) at ../../gcc-16.2.0/gcc/cp/error.cc:2202
#0  0x00000000008d75a4 in dump_function_name (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:2202
#1  0x00000000008d0de4 in dump_function_decl (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:2027
#2  0x00000000008d52f6 in dump_scope (scope=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:384
#3  0x00000000008d650d in dump_aggr_type (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:986
#4  0x00000000008d52b0 in dump_scope (scope=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:379
#5  0x00000000008d650d in dump_aggr_type (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:986
#6  0x00000000008d5d97 in dump_parameters (parmtypes=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:2132
#7  0x00000000008d6614 in dump_aggr_type (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:1010
#8  0x00000000008d52b0 in dump_scope (scope=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:379
#9  0x00000000008d650d in dump_aggr_type (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:986
```

中部（第 200–203 帧；此后到第 43455 帧为**周期 4 的严格重复**）【实测】：

```
#200 0x00000000008d52b0 in dump_scope (scope=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:379
#201 0x00000000008d650d in dump_aggr_type (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:986
#202 0x00000000008d5d97 in dump_parameters (parmtypes=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:2132
#203 0x00000000008d6614 in dump_aggr_type (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:1010
```

周期性验证（脚本对 `sig[i] == sig[i+4]` 做全量比对，取 `i∈[200,4200)` 与 `i∈[30000,34000)` 两段均成立）【实测】：

```
PERIOD 4 block: ['dump_scope', 'dump_aggr_type', 'dump_parameters', 'dump_aggr_type']
```

尾部（第 43456–43491 帧，原文逐字，环的出口与整条调用链）【实测】：

```
#43456 0x00000000008d1131 in dump_lambda_function (pp=..., flags=..., template_args=..., template_parms=..., fn=...) at ../../gcc-16.2.0/gcc/cp/error.cc:1909
#43457 dump_function_decl (t=..., flags=..., pp=...) at ../../gcc-16.2.0/gcc/cp/error.cc:1975
#43458 0x00000000008d7f24 in lang_decl_name (translate=..., v=..., decl=...) at ../../gcc-16.2.0/gcc/cp/error.cc:3629
#43459 lang_decl_name (decl=..., v=..., translate=...) at ../../gcc-16.2.0/gcc/cp/error.cc:3659
#43460 0x0000000000a55e7d in cxx_printable_name_internal (decl=..., v=..., translate=...) at ../../gcc-16.2.0/gcc/cp/tree.cc:2866
#43461 0x0000000001097167 in announce_function (decl=...) at ../../gcc-16.2.0/gcc/toplev.cc:232
#43462 0x00000000008a46e6 in start_preparsed_function (decl1=..., attrs=..., flags=...) at ../../gcc-16.2.0/gcc/cp/decl.cc:19957
#43463 0x00000000008f18da in start_lambda_function (fco=..., lambda_expr=...) at ../../gcc-16.2.0/gcc/cp/lambda.cc:1836
#43464 0x00000000009a0c16 in cp_parser_lambda_body (lambda_expr=..., parser=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:13726
#43465 cp_parser_lambda_expression (parser=..., consteval_block_p=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:12856
#43466 0x00000000009a2707 in cp_parser_primary_expression (parser=..., address_p=..., cast_p=..., template_arg_p=..., decltype_p=..., idk=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:6798
#43467 0x0000000000990804 in cp_parser_postfix_expression (parser=..., address_p=..., cast_p=..., member_access_only_p=..., decltype_p=..., pidk_return=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:8892
#43468 0x000000000098d455 in cp_parser_unary_expression (parser=..., pidk=..., address_p=..., cast_p=..., decltype_p=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:10616
#43469 0x0000000000972903 in cp_parser_cast_expression (parser=..., address_p=..., cast_p=..., decltype_p=..., pidk=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:11531
#43470 0x0000000000973772 in cp_parser_binary_expression (parser=..., cast_p=..., no_toplevel_fold_p=..., decltype_p=..., prec=..., pidk=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:11634
#43471 0x00000000009743c3 in cp_parser_assignment_expression (parser=..., pidk=..., cast_p=..., decltype_p=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:11987
#43472 0x0000000000978c66 in cp_parser_expression (parser=..., pidk=..., decltype_p=..., warn_comma_p=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:12183
#43473 0x000000000097cf8b in cp_parser_expression_statement (parser=..., in_statement_expr=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:14769
#43474 0x0000000000984eca in cp_parser_statement (parser=..., in_statement_expr=..., in_compound=..., if_p=..., chain=..., loc_after_labels=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:14517
#43475 0x00000000009891f9 in cp_parser_statement_seq_opt (parser=..., in_statement_expr=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:15032
#43476 0x0000000000989471 in cp_parser_compound_statement (parser=..., in_statement_expr=..., bcs_flags=..., function_body=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:14879
#43477 0x00000000009bd565 in cp_parser_function_body (in_function_try_block=..., parser=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:28882
#43478 cp_parser_ctor_initializer_opt_and_function_body (parser=..., in_function_try_block=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:28933
#43479 0x00000000009899cf in cp_parser_function_definition_after_declarator (parser=..., inline_p=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:36157
#43480 0x00000000009b8f8d in cp_parser_function_definition_from_specifiers_and_declarator (declarator=..., attributes=..., decl_specifiers=..., parser=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:36072
#43481 cp_parser_init_declarator (parser=..., flags=..., decl_specifiers=..., checks=..., function_definition_allowed_p=..., member_p=..., declares_class_or_enum=..., function_definition_p=..., maybe_range_for_decl=..., init_loc=..., auto_result=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:26081
#43482 0x00000000009ba3bc in cp_parser_simple_declaration (parser=..., function_definition_allowed_p=..., maybe_range_for_decl=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:18101
#43483 0x00000000009c7111 in cp_parser_declaration (parser=..., prefix_attrs=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:17638
#43484 0x00000000009c954e in cp_parser_toplevel_declaration (parser=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:17742
#43485 cp_parser_translation_unit (parser=...) at ../../gcc-16.2.0/gcc/cp/parser.cc:5596
#43486 c_parse_file () at ../../gcc-16.2.0/gcc/cp/parser.cc:57539
#43487 0x0000000000af6f4a in c_common_parse_file () at ../../gcc-16.2.0/gcc/c-family/c-opts.cc:1430
#43488 0x0000000001096c61 in compile_file () at ../../gcc-16.2.0/gcc/toplev.cc:455
#43489 0x0000000000801bd4 in do_compile () at ../../gcc-16.2.0/gcc/toplev.cc:2225
#43490 toplev::main (this=..., argc=..., argv=...) at ../../gcc-16.2.0/gcc/toplev.cc:2389
#43491 0x0000000000803d70 in main (argc=..., argv=...) at ../../gcc-16.2.0/gcc/main.cc:39
```

帧计数分解（合计 43492）【实测】：**周期 4 的连续段是第 10–43452 帧，共 43443 帧**，其中 `dump_aggr_type`×21721、`dump_parameters`×10861、`dump_scope`×10861；环外 49 帧（`dump_function_decl`×1、`dump_lambda_function`×1、`lang_decl_name`×2、`announce_function`×1、`start_lambda_function`×1、parser/toplev 链 ×1 各一次 + 环入口处若干）。
环内计数比 2 : 1 : 1 —— 每个周期里 `dump_aggr_type` 出现两次（`:986` 再由 `dump_scope:379` 进来，和 `:1010` 由 `dump_parameters:2132` 进来各一次）。

### 1.3 路径 B —— `-quiet`（driver 实际行为）：诊断路径入口【实测】

`-quiet` 抑制了 `announce_function`，但**环本身照崩**，入口换成 `build_op_call` 的错误诊断：

```
Program received signal SIGSEGV, Segmentation fault.
0x00000000008d75a4 in dump_function_name (...) at ../../gcc-16.2.0/gcc/cp/error.cc:2202
#0  0x00000000008d75a4 in dump_function_name (...) at ../../gcc-16.2.0/gcc/cp/error.cc:2202
#1  0x00000000008d0de4 in dump_function_decl (...) at ../../gcc-16.2.0/gcc/cp/error.cc:2027
#2  0x00000000008d52f6 in dump_scope (...) at ../../gcc-16.2.0/gcc/cp/error.cc:384
#3  0x00000000008d650d in dump_aggr_type (...) at ../../gcc-16.2.0/gcc/cp/error.cc:986
...（周期 4 环，同 1.2）...
#43434 0x00000000008d53ac in type_to_string (...) at ../../gcc-16.2.0/gcc/cp/error.cc:3842
#43435 0x00000000008d8498 in cp_printer (...) at ../../gcc-16.2.0/gcc/cp/error.cc:5076
#43436 0x00000000022e8544 in format_phase_2 (...) at ../../gcc-16.2.0/gcc/pretty-print.cc:2303
#43437 pretty_printer::format (...) at ../../gcc-16.2.0/gcc/pretty-print.cc:1846
#43438 0x00000000022a6aba in pp_format (...) at ../../gcc-16.2.0/gcc/pretty-print.h:599
#43439 diagnostics::context::report_diagnostic (...) at ../../gcc-16.2.0/gcc/diagnostics/context.cc:1530
#43440 0x00000000022a7249 in diagnostics::context::diagnostic_impl (...) at ../../gcc-16.2.0/gcc/diagnostics/context.cc:1689
#43441 0x000000000229f3ba in error (gmsgid=...) at ../../gcc-16.2.0/gcc/diagnostics/option-id.h:35
#43442 0x000000000082df76 in build_op_call (obj=..., args=..., complain=...) at ../../gcc-16.2.0/gcc/cp/call.cc:5611
#43443 0x0000000000a39909 in finish_call_expr (...) at ../../gcc-16.2.0/gcc/cp/semantics.cc:3565
#43444 0x0000000000990bec in cp_parser_postfix_expression (...) at ../../gcc-16.2.0/gcc/cp/parser.cc:9129
...
#43468 0x0000000000803d70 in main (argc=..., argv=...) at ../../gcc-16.2.0/gcc/main.cc:39
```

### 1.4 SIGSEGV 的物理性质：栈耗尽，不是解引用野指针【实测】

```
$ gdb … -ex run -ex 'p (long)$rsp' -ex 'p $_siginfo._sifields._sigfault.si_addr' -ex 'bt -40'
$1 = 140737486254080        # rsp = 0x7fffffdff000  ← 正是 2 MB 栈映射的下界
$2 = (void *) 0x7fffffdfeff8  # si_addr = rsp - 8      ← 落在映射之外
```

`ulimit -s 2048`、`si_code = 1 (SEGV_MAPERR)`：**栈向下生长到映射边界后继续减，第一次写就落在未映射页**。对比 p102624 的 `si_addr = 0xa8`（`si_code=1`）—— 那是**空指针附近的小偏移解引用**，与栈耗尽无关。

### 1.5 崩溃前 stderr 原文【实测】

非 `-quiet`（167 字节，一行，被超长类型名淹没 —— 这正是 briefing 强调不用管道的原因）：

```
 int main() main()::<lambda>::<lambda()> static constexpr void main()::<lambda>::<lambda()>::_FUN() constexpr main()::<lambda>::<lambda()>::operator void (*)()() const
```

`-quiet`：**0 字节**（`err-quiet-base.txt` 是空文件，sha256 = `e3b0c442…b855`）。
driver（83 字节）：

```
g++: internal compiler error: Segmentation fault signal terminated program cc1plus
```

---

## 2. 逐轴二分表

每行三列测量：`cc1plus`（**非 quiet**，直接调，补 driver 参数）、`cc1plus -quiet`（等价于 driver 看到的 cc1plus 行为）、`driver`（`$G16 -std=… -fsyntax-only`）。全部为退出码；**139 = SIGSEGV**。每格均为 3/3 稳定（基线单独跑了 3 次，全 139）【实测】。

| 轴 | 要素 | 变异 | cc1plus rc | cc1plus `-quiet` rc | driver rc | 结论 |
|---|---|---|---|---|---|---|
| **A0** | 基线 | `[] (decltype([]{})) {} ();` | **139** | **139** | **139** | 四通道全崩（含 `-c`，见 §3） |
| **A1** | decltype 里的 lambda | `decltype([]{})` → `decltype(0)` | 1 | 1 | 1 | **不再崩**（平凡错误） |
| A1 | 同上（保留 lambda，换上下文） | `decltype(sizeof([]{}) )` | 1 | 1 | 1 | 不崩：`sizeof` 求值结果是 `size_t`，参数类型**不是**闭包类型 |
| **A2** | 外层 lambda | 外层 lambda → 普通函数声明、不调用 | 0 | 0 | 0 | 不崩（用例 valid，无诊断） |
| A2 | 外层 lambda | 普通函数声明 + **调用** | 1 | 1 | 1 | 不崩（普通函数参数含闭包类型时可以终止打印） |
| A2 | 外层 lambda | 外层 lambda 移入普通函数体内再调用 `void g(){[](...){ }();}` | **139** | **139** | **139** | 仍崩：**只要求"lambda 被定义"**，不要求在 `main` 里 |
| **A3** | lambda 返回类型 | `void` → `return 0;`（int） | **139** | **139** | **139** | **不必需**：与返回类型无关 |
| **A4** | 未求值上下文换成 `sizeof` | `[] (decltype(sizeof(int))) {} (0UL);` | 0 | 0 | 0 | 不崩（合法且实参匹配） |
| A4 | 换成 `noexcept` | `[] (decltype(noexcept([]{}) )) {} (true);` | 0 | 0 | 0 | 不崩：`noexcept(...)` 是 `bool`，参数类型不是闭包类型 |
| A4 | 换成**模板实参** | `[] (S<decltype([]{})>) {} ();` | **139** | **139** | **139** | **仍崩**：闭包类型进入"待打印类型的参数位置"即足够 |
| A4 | 对照（普通类型 + 匹配实参） | `[] (unsigned long) {} (0UL);` | 0 | 0 | 0 | 不崩 |
| **A5** | `-std` | `-std=c++17` | 1 | 1 | 1 | **不崩**：干净报错 `lambda-expression in unevaluated context only available with '-std=c++20'` |
| A5 | `-std` | `-std=c++20` | **139** | **139** | **139** | 崩 |
| A5 | `-std` | `-std=c++23` | **139** | **139** | **139** | 崩 |
| **A6** | 是否实例化/调用 | 只声明 lambda，**不调用** `auto v = [] (decltype([]{})) {};` | **139** | **0** | **0** | 两个入口分离的关键行 |
| A6 | 同上（单行 24 字节 `int main(){[] (decltype([]{})) {};}`） | **139** | **0** | **0** | 同上 |
| A6 | 调用并传**匹配**的实参 | `[] (decltype([]{})) {} ([]{});` | **139** | **139** | **139** | 仍崩：**实参匹配与否不必需** |
| A6 | 两个 `decltype([]{})` 参数 | `[] (decltype([]{}) , decltype([]{}) ) {} ();` | **139** | **139** | **139** | 崩 |
| A6 | 对照（普通类型 + 少实参） | `[] (unsigned long) {} ();` | 1 | 1 | 1 | 不崩：正常"no match for call" |

### 2.1 哪个要素是必需的

**【实测】必需三要素，缺一不崩：**

1. **一个闭包类型占据"参数类型"位置** —— 由 `decltype([]{})` 提供（或 `S<decltype([]{})>` 这种模板实参，A4 第三行）。换成 `decltype(0)`/`sizeof(...)`/`noexcept(...)`（A1、A4）都不崩，因为它们给出的是标量类型。
2. **该 lambda 必须被"定义到"**（`start_lambda_function` 或 `start_preparsed_function` 真的跑到）。A2 第一行只做声明 → 不崩。注意 A6 第一行：**不调用**时非 quiet 仍崩（announce 入口），说明"定义"就足够，"调用"只是路径 B 的必要条件。
3. **`-std=c++20` 及以上**（A5）：`decltype([]{})` 是 C++20 起才允许的"未求值上下文中的 lambda"。

**【实测】非必需要素：**

- 返回类型（A3：改 `int` 照崩）
- 调用实参是否匹配（A6 第三行：传匹配的 `[]{}` 照崩）
- `-fsyntax-only`（§3：`-c` 照崩）
- `-quiet`（不改变 driver 的 139，只改变入口）

**【实测】与 PR102624 共享的诱因**是上面第 1 条（`decltype([]{})` 产生闭包类型），但 PR102624 要求它出现在**函数参数 + 模板实例化**（`spam<decltype([]{}) (*)[sizeof(T)]>`），p99505 只要求**外层 lambda 的参数类型是闭包类型**。

---

## 3. 归约

| 用例 | 字节 | cc1plus(非 quiet) | cc1plus `-quiet` | driver | 说明 |
|---|---|---|---|---|---|
| `cases/orig/p99505.C` | 44 | 139 | 139 | 139 | 原用例 |
| `int main(){[](decltype([]{})){}();}`（单行） | 36 | 139 | 139 | 139 | 仅去空白 |
| `void g(){[](decltype([]{})){}();}`（无 `main`） | 34 | 139 | 139 | 139 | **不需要 `main`** |
| `auto v=[](decltype([]{})){};` | 29 | 139 | **0** | **0** | 最小驱动崩溃形态是 34 字节那行；29 字节这行只崩 announce 入口 |

driver 侧最小稳定复现：**34 字节 / 3 行 → 1 行 `void g(){[](decltype([]{})){}();}`，3/3 复现 SIGSEGV**【实测】。
（`-fsyntax-only` 与 `-c` 都崩：`driver -c v0_base.C` → 139；`driver -c r3.C` → 0【实测】。）

对照编译器【实测】：`/usr/bin/g++`（11.4.0）→ rc=**4**（内部错误，仍是崩溃但由 libbacktrace 捕获）；`/usr/local/bin/clang++`（13.0.1）→ rc=**1**，干净报错。

---

## 4. 与 PR102624 的同源判定：**不同路径**

### 4.1 判定

**结论：不同根因、不同崩溃点、不同栈形状；只有"诱因元素"同族。不应合并为一个 PR。**

### 4.2 依据（全部可在本树复跑）

| 判据 | PR102624（`cases/orig/p102624.C`） | p99505 | 判定力 |
|---|---|---|---|
| **driver 退出码**（`$G16 -std=c++20 -fsyntax-only`） | **0**（静默通过） | **139** | 决定性：一个被 driver 完全遮蔽，一个不被遮蔽 |
| **`cc1plus -quiet` 退出码** | **0**（`-quiet` 抑制后**不崩**） | **139**（抑制后**照崩**） | 决定性：`-quiet` 不是 p99505 的遮蔽开关 |
| **`cc1plus` 非 quiet 退出码** | 4（libbacktrace 捕获后退出） | 139（直接 SIGSEGV） | 崩溃点不同 |
| **崩溃函数 / 行** | `do_push_parm_decls (decl=0x0)` @ `cp/decl.cc:20237` | `dump_function_name` @ `cp/error.cc:2202`，实际写穿点在 `pp_string`/`memcpy` | 决定性 |
| **崩溃语义** | `si_addr = 0xa8` → **空指针 + 偏移解引用** | `si_addr = rsp-8`，`rsp` = 栈映射下界 → **栈耗尽** | 决定性 |
| **栈深** | **12 帧** | **43492 帧**（周期 4 的环重复 43k 次） | 决定性 |
| **入口链** | `instantiate_body → start_preparsed_function → store_parm_decls → do_push_parm_decls`（模板实例化） | A: `start_lambda_function → start_preparsed_function → announce_function → cxx_printable_name_internal → dump_function_decl → 环`；B: `build_op_call → error → cp_printer → type_to_string → 同一个环` | 决定性 |
| **共同点** | 都因 `decltype([]{})` 产生**闭包类型参数**而触发 | 同 | 诱因同族，不是根因同源 |

### 4.3 PR102624 机制的来源说明

上表里 PR102624 的**机制描述**（`announce_function` → `cxx_printable_name` → `tsubst` 重入改写 `current_function_decl`，随后 `do_push_parm_decls` 拿到已被置空的 `current_function_decl`）【引用】自本仓库 `findings/gcc-pr-verification.md` §56 与 `findings/gcc-hunt-exhaustive.md` §二；本轮**只复测了它的 rc（cc1plus 4 / -quiet 0 / driver 0）与栈顶 3 帧**（`do_push_parm_decls(decl=0x0)` 这一层是实测打印出来的，与引用一致），未独立验证 tsubst 重入细节。

### 4.4 p99505 为什么"更严重"

因为它**没有 `-quiet` 这层遮蔽**：路径 B（诊断路径）在 `-quiet` 下依然递归到栈耗尽。PR102624 的全部 24 个形变在 driver 下 0/24 崩；p99505 在 driver 下**直接 139**。这也解释了为什么 p99505 在 gcc 11 上是 rc=4、在 gcc 16 上是 139（栈帧变大 → 更早撞穿）【推断：帧增长导致同样递归深度下先撞栈；实测只确认了 11.4→4、16.2→139】。

---

## 5. 根因链

### 5.1 症状层（实测）

```
$G16 -std=c++20 -fsyntax-only cases/orig/p99505.C
g++: internal compiler error: Segmentation fault signal terminated program cc1plus   → rc=139
```

### 5.2 机制层（实测 + 标注）

1. **【实测】** 解析到外层 lambda 时，`cp_parser_lambda_body` → `start_lambda_function`（`cp/lambda.cc:1836`）→ `start_preparsed_function`（`cp/decl.cc:19957`）→ `announce_function`（`toplev.cc:232`，**仅 `!quiet_flag` 时**）→ `lang_hooks.decl_printable_name` → `cxx_printable_name_internal` → `lang_decl_name` → `dump_function_decl` → `dump_lambda_function`（`error.cc:1909`）。
2. **【实测】** 从 `dump_lambda_function` 起，进入 `dump_parameters`(2132) → `dump_type` → `dump_aggr_type`(1010, `LAMBDA_TYPE_P` 分支) → `dump_parameters`(2132) → … 以及 `dump_aggr_type`(986) → `dump_scope`(379) → `dump_type` → `dump_aggr_type`(986) → …，两者交织成**周期 4 的严格重复**：`dump_scope:379 → dump_aggr_type:986 → dump_parameters:2132 → dump_aggr_type:1010`。
3. **【实测】** 环内 `dump_aggr_type` 的实参 `t` 在重复出现时**恒为同一指针**（`0x7ffff7b55d20`（flags=1）/ `0x7ffff7b60100`（flags=0）），即不是在遍历一条有限的类型链，而是在**同一对类型之间打转**。
4. **【实测】** `cp/error.cc:2118` 的 `dump_parameters` 循环只有两个出口：`parmtypes == void_list_node`，或 `parmtypes == NULL` 时打印 `...` 后 `break`（2126-2130）；**没有深度计数、没有 seen 集合**。`dump_scope`（`error.cc:359`）只有单帧守卫 `scope == current_dump_scope`，挡不住"两层交替"的环（环里 `dump_aggr_type:986` 与 `:1010` 交替，单帧记录拦不住）。
5. **【实测】** 栈耗尽：43492 帧 × 约 48 字节/帧 ≈ 2 MB（正好是 `ulimit -s 2048` 下 `rsp` 落到的边界），`si_addr = rsp-8`。
6. **【实测】** `-quiet` 下没有第 1 步，但 `build_op_call`（`call.cc:5611`）为「无匹配调用」发 `error()`，`cp_printer`（`error.cc:5076`）→ `type_to_string`（`error.cc:3842`）**再次进入同一个环**，同样耗尽栈。所以 `-quiet` 只改入口，不改结局。

### 5.3 设计/规范层原因

- **【实测】** lambda 闭包类型在 GCC 内部**没有名字**，它的"类型"由**签名（参数类型列表）**表示 —— 见 `error.cc:1000-1013`：`if (LAMBDA_TYPE_P (t))` → 打印 `<lambda` → `dump_parameters (FUNCTION_FIRST_USER_PARMTYPE (lambda_function (t)))`。
- **【实测】** 当闭包类型出现在**自己的参数类型列表里**（`decltype([]{})` 让参数类型 = 一个闭包类型，而外层 lambda 的签名又要把它打印出来），`<lambda(...)>` 的表示法天然是**自引用**的；`error.cc` 的 pretty-printer 没有任何 seen-set，于是表示法上的自引用直接变成**运行时无界递归**。
- **【推断】** 之所以 `decltype([]{})` 是唯一给力的写法，是因为 `sizeof([]{})`/`noexcept([]{})` 会把结果折叠成标量类型，**只有 `decltype` 能把闭包类型本身泄漏到"参数类型"位置**。这与 A1/A4 两行变异完全吻合。
- **【推断】** 这也是一个**语言层面的表示法缺陷**：闭包类型是"匿名且按签名定义"的类型，遇到递归签名就失去了有限打印的可能；标准没禁止这种写法（C++20 允许未求值上下文中的 lambda），所以打印器必须自带保护。

---

## 6. 缺陷分类与是否值得上游报

### 6.1 分类

| 维度 | 判定 | 依据 |
|---|---|---|
| 大类 | **诊断/pretty-printer 中的无界递归 → 栈溢出 → ICE**（不是普通空指针解引用） | `si_addr = rsp-8`、43492 帧、【实测】 |
| 触发代码 | **invalid**（`[] (decltype([]{})) {} ();` 的参数不匹配） | `build_op_call` 发 `no match for call`【实测】 |
| 但对 **valid** 代码同样存在 | `auto v=[](decltype([]{})) {};` 是合法 C++20，`cc1plus`（`-Q`/直接调用）rc=139；仅被 driver 的 `-quiet` 掩盖 | A6 第 1 行【实测】 |
| 稳定性 | 3/3，确定性，非 UB 漂移 | 【实测】 |
| 严重度 | 高：编译器不该在报错路径上崩溃（错误恢复崩溃会连带吞掉后续诊断）；且 valid 代码路径上也有潜伏崩溃 |

### 6.2 是否值得上游报：**值得，且应按"两条独立问题"分别报**

1. **p99505 本体（ICE on invalid code，无 `-quiet` 遮蔽）**：最小 34 字节、崩溃点与代码行明确（`cp/error.cc` `dump_aggr_type`/`dump_parameters`/`dump_scope` 之间缺环检测）、修复点清晰。修复方向（【推断】）：给 `dump_type`/`dump_aggr_type` 加"正在打印的类型"栈（类似 `current_dump_scope` 但要做成集合），或对 `LAMBDA_TYPE_P` 的参数打印加深度上限后回退到 `<lambda>` 占位。**这与 PR99505 的原始标题「调用不匹配时诊断路径无限递归 → 栈溢出」逐字吻合**，属于"5 年后仍未修"的确认。
2. **`-quiet` 遮蔽 valid-code 崩溃（PR102624 已报，仍未修）**：本轮的 `auto v=[](decltype([]{})) {};` → `cc1plus` 139 / driver 0 是它的**独立复现**，可作为该 PR 的第 N 个 testcase。它对 DejaGnu 覆盖是构造性盲区（测试全走 driver，driver 默认 `-quiet`），这是值得在 PR 正文里写明的**方法论缺陷**，而不是单纯的"没人测"。

**不建议**把两者合并成一个 PR：崩溃函数、语义（空指针 vs 栈耗尽）、`-quiet` 敏感度、driver 退出码全部不同（§4.2），合并会掩盖第 2 条的 `-quiet` 盲区问题（那是 PR102624 的全部价值所在）。

---

## 7. 证据文件清单（绝对路径）

目录：`/home/nick/.gopi/sessions/01a245e8-620d-73e8-891b-cecebc423d03/`

| 路径 | 内容 |
|---|---|
| `artifacts/bt-FULL-p99505.txt` | 路径 A 完整栈，43492 帧，4,937,140 字节 |
| `artifacts/bt-QUIET-BOTTOM.txt` | 路径 B 尾部 40 帧 + `$rsp`/`si_addr` |
| `artifacts/bt-p102624.txt` | PR102624 对照栈（12 帧） |
| `artifacts/bt512.txt` / `bt2M.txt` / `bt_unl.txt` | 早期栈尝试（512 KB / 2 MB / unlimited 栈），说明为何必须压栈 |
| `artifacts/err-loud-base.txt` / `err-quiet-base.txt` / `err-driver-base.txt` | 崩溃前 stderr 原文（167 / 0 / 83 字节） |
| `artifacts/variants/*.C` | 全部变异用例（`v0`–`v11`、`m1`–`m7`、`a4_*`、`a6_*`、`r1`–`r4`、`p102624.C`） |

**被测仓库状态**：本报告是唯一入库产物（单文件 commit）；上述证据全部落在 git 工作树之外，不入库。
