# FTLC 0.5.8 源码级架构与编译流程研究（2026-12-31）

> 对象：`/home/nick/work/ftlc-upstream`，tag `0.5.8`，commit `5028e2f`（只读，未改动）。
> 二进制实验：官方 `/mnt/sda2/clangdev/ftlc-0.5.8/official/ftlc-x64-linux`（`ftlc 0.5.8 (x64-linux)`，30,288,192 B）。
> 标注约定：**【实测】**= 本机运行官方二进制/命令的真实输出；**【读码】**= 直接读源码得出（给出 `文件:行号`）；**【推断】**= 由前两者推导，未单独验证。
> 全部命令与原始输出在 `/home/nick/.gopi/sessions/01a2c8e4-fae8-7d7d-97c0-f3e1c8abaa4d/exp/`。

---

## 0. 一句话结论

FTLC 是**单进程、整程序（whole-program）、源码即接口**的 C23/C++23 编译器：没有外部预处理器、没有汇编器、没有链接器；每个源文件不产出 `.o`（`-c` 的对象是「源码+参数」的容器 `.ftlc.tu`），最终在**一次 `compile()` 调用内**把命令行列出的全部源文件+内嵌的 C/C++ 库（预词法化的 `libimage.bin`）合成一个内存 `Module`，逐函数 lowering→优化→寄存器分配→x86-64/AArch64/Wasm 机器码，最后由自写的 ELF/PE/Mach-O/Wasm 写出器直接拼出可执行文件（Linux 下静态、无节头除非 `-g`）。

---

## 1. 「废除流水线」的准确定义

### 1.1 官方口径【实测，web】

`https://rysana.com/ftlc` 原文：

> “FTLC does the same to a build: it removes the pipeline. No headers read again and again, no object files, no
> assembler, no linker. One process turns source into a finished program.”

页面对照的**传统流水线阶段**是：`Source → Preprocess → Compile → Assemble → Object files → Link → Program`（RocksDB 动画）。
第三方报道（App Developer Magazine，deepseeksearch 命中）复述：「object file is closer to a packaged copy of the
source plus the settings … The real compilation work happens at link time, when all of the pieces are available together」。

### 1.2 源码上的对应事实

| 传统阶段 | FTLC 里的对应物 | 源码位置 | 实测 |
|---|---|---|---|
| 外部预处理器 `cc1 -E` | **没有外部进程**：`Preprocessor` 结构体在 lexer 内部、对同一份拼接文本就地展开 | `src/front/preprocess.cpp:1913`（`struct Preprocessor`），`src/front/lexer.cpp:944`（`Preprocessor pp(in, out.tokens, out)`） | `ftlc -E a.c` 仍可用，只是同一条内部路径的「只输出文本」模式（`src/driver/main.cpp:3312-3336`） |
| 逐文件编译为 `.o` | 没有机器码 `.o`：`-c` 写出一个 **ELFs 容器，只有 `.ftlc.tu` 段**，内容是 `ftlc-unit 1\n` 的源码+参数文本 | `src/os/linux/elf.cpp:579`（`object_file`）、`:604`（`object_unit_section`）、`src/driver/main.cpp:2164`（`serialize_unit`） | 见 §6.2 的 `readelf -S a.o`：3 个节头，`.ftlc.tu` 0x867 字节 |
| 汇编器 `as` | **没有**：x64 机器码由 C++ 直接按位拼出的 `Asm` 编码器发出（`arch/x64/codegen.cpp` 9491 行 + `att_asm.cpp` 只用于解析手写 `asm` 块） | `src/arch/x64/codegen.cpp:8361`（`generate`）、`src/arch/x64/att_asm.cpp:432`（`struct Assembler`，供内联 asm 用） | `-S` 只是事后用 `objdump -d` 反汇编（`src/driver/asm_listing.cpp:70`） |
| 链接器 `ld` | **没有**：符号解析在 parser 端（同一个 `Program`，全部函数可见），最终地址在 `write_executable` 一次成型；无外部重定位表（除 `-pie` 的 relr/rela） | `src/os/linux/elf.cpp:231`（`write_executable`），`src/driver/main.cpp:3520` 起 `IR::lower(prog, lo)` 一次拿全程序 | `nm prog` → `no symbols`；`file prog` → `statically linked, no section header` |

**边界（不是废除了一切）**：
- **优化 pass 流水线没有废除**：`src/ir/passes.h` 声明 171 个函数，`ir/pipeline.cpp:958` `optimize()` 逐函数跑 41 处 `GATED(...)` 守卫的 pass 序列（见 §4）。所以「废除流水线」**只指构建流水线（预处理→编译→汇编→链接的外部阶段与文件边界）**，不是「编译器内部无 pass」。
- **`-O0` 也走同一流程**：`ir/optimize(mod, 0, &exe)` 仍被调用（`main.cpp:3552`），只是 level 0 只做 cleanup + codegen。
- **`--cache`/`rtmemo` 引入的是函数级代码缓存**，不是分阶段流水线：`src/driver/cache.cpp`、`src/arch/x64/codegen.cpp:9192`（`Executable::memo`）。

---

## 2. 模块清单与代码量【实测：`wc -l` + find】

总量：`src/` 下 **269 个 .cpp/.h/.hpp（250,685 行）+ 54 个 .c（30,817 行）**，合计约 28.1 万行。
`src/unity.cpp`（142 行）按**固定顺序** `#include` 全部 .cpp —— 单编译单元（unity build）是官方构建流程的基础（`docs/build.md:8-14`）。

| 模块 | 文件数 | 行数 | 职责 | 关键文件（行数） |
|---|---:|---:|---|---|
| `src/front` | 51 | 105,937 | 词法、预处理、`IncludePlan`、parser+语义合一、模板/重载/类/异常/coroutine、库镜像载入、诊断 | `parse_decls.cpp` 10209、`sema_templates.cpp` 12355、`sema_classes.cpp` 9632、`preprocess.cpp` 6204、`parse_exprs.cpp` 6037、`parser_impl.h` 6323、`libimage.cpp` 2736、`include_expand.cpp` 1375 |
| `src/ir` | 58 | 51,919 | 自有 SSA-ish IR 定义、lowering、46 个 .cpp 的优化 pass、pipeline 编排、`--emit-ir` 打印 | `vectorize.cpp` 6053、`lower.cpp` 3543、`simplify.cpp` 3198、`inline.cpp` 3002、`pipeline.cpp` 1168、`ir.h` 959、`builder.h` |
| `src/arch` | 25 | 21,249 | 三套后端 codegen：x64（Haswell 默认+AVX512）、a64、wasm；x64 自带 AT&T asm 解析（内联 asm） | `arch/x64/codegen.cpp` 9491、`arch/a64/codegen.cpp` 4766、`arch/x64/att_asm.cpp` 2036、`arch/x64/isa.h` 285 |
| `src/backend` | 8 | 3,781 | 后端公共设施：流图/支配树、活跃度分析、线性扫描寄存器分配、调用约定、重定位种类、`FunctionSink` 接口 | `backend.h` 204、`flowgraph.cpp` 89/`flowgraph.h`、`regalloc.cpp` 1663、`liveness.h` |
| `src/os` | 6 | 2,076 | 目标格式写出器：ELF+符号表/relr/rela、DWARF、PE、Mach-O、Wasm、glibc bridge | `linux/elf.cpp` 625、`macos/macho.cpp` 503、`wasi/wasm.cpp` 387、`dwarf.cpp` 357 |
| `src/driver` | 9 | 7,155 | 命令行解析、响应文件、`compile()` 主流程、`Run::main`（`ftlc run`）、`--cache`、`--facts`、`--fix` 输出、`-S` 列表、`upgrade`、VS Code 支持 | `main.cpp` 4418、`cache.cpp` 617、`include_report.cpp` 459、`facts.cpp` 398、`run.cpp` 338 |
| `src/rt` | 45+ | 46,765 + 77,000（prelude 41 文件 46,132 行 + runtime 29 文件 23,101 行 + os 6,818 行 + arch 1,008 行 + 头文件） | 内置 C 运行时（syscall 直调、malloc、printf、正则、线程、math）、C++ prelude（头文件实现，按 `order.txt` 拼接） | `prelude/` 41 个头文件；`runtime/posix.c` 1757、`malloc.c` 1060、`stdio_out.c` 1097、`math.c` 1181、`os/linux.c` |
| `src/plugin` | 10 | 4,354 | 编译器内插件（编译期读数据文件/grammar 生成 C++ AST） | `derive.cpp`、`emit.cpp`、`view.cpp`、`load.cpp` |
| `src/support` | 16 | 5,735 | 自有容器、哈希、SHA256、并行 for、诊断状态、格式化 | `containers.h`、`parallel.h`、`diag.cpp`、`hash.h` |
| `src/tools` | 56 | 1,882（+ `train/` 训练源） | 构建期工具：`mkembed.cpp`（把 `rt/` 拼成 `runtime_embed.cpp`）、`mkimage.cpp`（生成 `libimage.bin`）、`train/*.c|cpp`（rtmemo 录制程序） | `embed.h`、`mkembed.cpp`、`mkimage.cpp` |
| `src/unity.cpp` / `targets.h` / `version.h` | 3 | 142+ | 单一编译单元汇编点 | `unity.cpp:10-137` |
| `plugins/` | 7 目录 | — | 示例插件（csv/json/toml/regex/si/soa/sql/layout） | `plugins/build.sh`、`plugins/data/csv.cpp` |
| `build/gen/` | 生成物 | — | `libimage.bin` 14 MB、`libimage_embed_literal.inc` 29 MB、`runtime_embed.cpp` 3.7 MB | `src/unity.cpp:139-141` |

---

## 3. 预处理 与 Parser 的关系（头文件只读一次机制）

### 3.1 同一进程内的三阶段（但**不是**三个独立进程/文件边界）

`src/driver/main.cpp:3041 compile()` 顺序：
1. **`pull_units` / `plan.build_units`**：`src/driver/main.cpp:2494`（`pull_units`）调用 `src/front/include_expand.cpp:777`（`IncludePlan::build_units`）。把「命令行 predefs + 每个源文件」拼成一份 **单文本 `text`**，同时建一张**全局文件图**（`IncludePlan::paths/begin/id/id_file`）。**头文件的物理读取只在这里发生**（`read_included` / `prefetch` / `read_pending`），且用 `canon_ids` 按规范路径去重（`include_expand.cpp:658-670 file_of()`；`:1083-1088` 命中 `canon_ids` 就走 `other_reads`）。
2. **`lex(src, lx, ...)`**：`main.cpp:3288-3289`，`src/front/lexer.cpp:830`。内部 `Preprocessor pp(in, out.tokens, out); pp.run();`（`lexer.cpp:944-950`）。**预处理器不是独立阶段，是 lexer 的一个成员**：`src/front/preprocess.cpp:1913 struct Preprocessor`，源文本已经内联了全部头文件（由 `IncludePlan` 拼好、插入 `# 行标记`），lexer 顺序扫 token，遇到 `#` / 预定义宏才进 `Preprocessor`（`lexer.cpp:896-899`：`has_directives` 检测）。
3. **`parse(lx, user_start, cxx)`**：`main.cpp:3372`，`src/front/parser.cpp:2036`。Parser 见的**已经是展开后的扁平 token 流**（含 `<ftlc runtime>`/prelude 的 token 前缀 + 用户 token），**不是** AST 再喂给下一个 preprocessor。语义检查（sema）**内嵌在 parser 里**：没有独立 `Sema` 类，`sema_exprs.cpp`/`sema_classes.cpp`/`sema_templates.cpp` 里全是 `Parser::…` 成员（实测 `grep -c "Parser::"` → 122/238/328）；`Parser::run()`（`parser.cpp:8`）从 token 循环里直接建 AST 并解析类型/重载/模板。

### 3.2 头文件「只读一次」的两层含义

**(a) 物理读一次（`IncludePlan`）**【读码+实测】
- `include_expand.cpp:658 file_of()`：`ids.try_emplace(key(found, s), paths.size())` —— 同一规范路径只入 `paths` 一次；`canon_ids` 再按 `files->identity()` 去重符号链接/等价路径。
- 实测：一份 20,502 行的头文件被两个 `#include` 的翻译单元共同引用时，`--time` 的 `lex + preprocess` 是 34,025 µs（1 个 TU 时 33,264 µs）；把第二个 TU 换成**另一份内容相同的头文件副本** `bigcopy.h` 后跳到 **51,010 µs**（+50%）。→ 同头文件被共享；不同路径的同一内容不共享。 【实测】

**(b) 预处理语义上「共享读」（`Preprocessor::shared_include`）**【读码+实测】
- `preprocess.cpp:5984 bool shared_include(u32 file, u32 twin)`：同一「规范文件 id」在**当前嵌套栈中已打开**或**本 TU 已读过**时，走 `reuse(n, guard)` 重放宏变更日志（`preprocess.cpp:5480`），而不是重新展开；只有 `#define/#undef` 等宏状态变更被重放。
- 触发条件：`bool sharing() const { return share && (!unit_langs || (*unit_langs)[unit]); }`（`preprocess.cpp:6139`），其中 `share = plan.share = cxx_units > 1`（`main.cpp:2524`）——**只对 C++ 且多 TU 时启用**（C 多 TU 不共享语义，避免 C 的 `static`/宏上下文坑）。
- 头文件 guard 识别：`include_expand.cpp:638 read_guard_in`（`guard_of` 识别 `#ifndef X … #define X` 与纯 `#pragma once`，`:1030-1040`），`preprocess.cpp:5954 read_guards` + `:6030 closing_rest` 特判。
- 实测 2：`-E a.c b.c` 输出 8 行，两个 TU 各自展开（`-E` 模式下 `share` 未生效？见 §3.3 注意）；但「同头文件不同路径」实测已经证明物理共享，不是宏共享。 【实测】
- 历史纠错：报告用的 100+ issue 体裁里，#2（`findings/2026-12-30/ftlc-issue-quality/issues-2026-12-30.json`）正是 **0.4.22 的「跨 TU 共享 header 跳过 `#else`」正确性 bug**（`shared_include` 的 `closing_rest` 捷径把 `#else` 后的 `#define` 跳了）。0.5.8 的 `closing_rest` 逻辑仍在（`preprocess.cpp:6030`），但增加了 `unit_files.contains(id)` 守卫——**共享读的边界条件是该架构最易出错的点**（见 §7 潜在问题 P3）。

### 3.3 一个容易误读的点：`-E` 不共享

`main.cpp:3312 opt.preprocess` 分支在 `lex()` 之后直接写出 `pp_text.out` 并 `return`（`main.cpp:3312-3336`）；`-E` 走 `compile(opt, nullptr, nullptr)`（`main.cpp:4118-4119`），即**单文件、无 `units`、`share=false`**。所以 `-E` 永远是「每文件独立展开」，不能拿 `-E` 输出的行数去推断 whole-program 构建的共享行为。 【读码】

---

## 4. 全链路：driver → 预处理 → lexer/parser+sema → IR → pass → 后端 → codegen → 镜像

### 4.1 ASCII 流程图（标行号）

```
 argv ──▶ main_on_large_stack                src/driver/main.cpp:3836
            ├─ expand_response_files / expand_wp_options     main.cpp:133,160
            ├─ parse_args (Options)                          main.cpp:873
            ├─ BuildCache::lookup (--cache)                  driver/cache.cpp:263
            └─ compile_main → compile                        main.cpp:4028 / 3041
                 │
                 ├─[A] front-end 输入整形
                 │   units 来自 .o（.ftlc.tu 反序列化）或源文件   main.cpp:2386 read_objects / 2164 deserialize_unit
                 │   pull_units → IncludePlan::build_units     main.cpp:2494 / front/include_expand.cpp:777
                 │     └─ scan(): 读全部头文件（一次）、建图、guard 探测、预处理条件剪枝   include_expand.cpp:1346
                 │
                 ├─[B] lexer + Preprocessor（内嵌）
                 │   lex(src, lx, ...)                         front/lexer.cpp:830
                 │     ├─ RawLexer（分块 lex）                  lexer.cpp:428/830
                 │     ├─ 若 has_directives: Preprocessor pp(in, out.tokens, out);
                 │     │     pp.run();                         front/preprocess.cpp:1913/5094
                 │     │     ├─ include_file → shared_include → reuse/open_read   :5054/5984/5480
                 │     │     ├─ 宏展开/MacroTable（惰性 decode）  preprocess.cpp:52
                 │     │     └─ 已预词法化的库镜像 load_library_image  front/libimage.cpp:2018
                 │     └─ finish_tokens / link_brackets（括号配对）
                 │
                 ├─[C] parse + sema 合一
                 │   Program parse(lx, user_start, cxx)         front/parser.cpp:2036
                 │     Parser::run()                             parser.cpp:8
                 │       ├─ top_level → parse_decls/parse_exprs/parse_stmts/parse_init
                 │       ├─ Parser::expression / name lookup → sema_exprs / sema_classes / sema_templates
                 │       └─ 每 TU 结束: end_translation_unit()   parser.cpp:1640（weak/link/模板实例归并）
                 │   产物: Program{ funcs[], globals[], roots[], fn_ids ... }  front/ast.h:767
                 │
                 ├─[D] IR lowering
                 │   IR::Module mod = IR::lower(prog, lo)       main.cpp:3480 / ir/lower.cpp:3520
                 │   产物: Module{ Vec<Function*> funcs; Vec<Global> globals; strings; ... } ir/ir.h:865
                 │         指令集 = 94 个 op（ir/ir.h:23 FTL_IR_OPS）
                 │
                 ├─[E] 优化 pass 编排
                 │   IR::optimize(mod, opt.opt_level, &exe)     main.cpp:3552 / ir/pipeline.cpp:958
                 │     ├─ 模块级: infer_noreturn, 常量参数传播, inline_calls, pass_in_registers, return_in_registers
                 │     ├─ 逐函数 optimize_function()（41 处 GATED 守卫）pipeline.cpp:273
                 │     ├─ sink = Backend::Executable（FunctionSink 接口）backend/backend.h:50
                 │     └─ memo_lookup（函数代码缓存/rtmemo）     codegen.cpp:9192
                 │
                 ├─[F] 后端 codegen（逐函数）
                 │   Executable::take(f) → code_of → generate()   arch/x64/codegen.cpp:9389/8361
                 │     ├─ FlowGraph::build/analyze（RPO/支配树）   backend/flowgraph.cpp:8/23
                 │     ├─ liveness（位集数据流）                  backend/liveness.h
                 │     ├─ allocate() → linear_scan/local_scan    backend/regalloc.cpp:1454/1458
                 │     ├─ layout_frame / shrink_wrap / emit
                 │     └─ reloc 记录在 FuncCode{calls, abs, pool}
                 │
                 ├─[G] 镜像/可执行输出
                 │   Executable::write(path)                     arch/x64/codegen.cpp:9442
                 │     ├─ emit_start（_start 入口、stack protector）   :8711
                 │     ├─ img.append(f) 汇总全部函数机器码
                 │     ├─ emit_relocate                            arch/x64/codegen.cpp:8654
                 │     └─ write_executable                       os/linux/elf.cpp:231
                 │           ├─ mark_live（只保留用到的 globals/strings）
                 │           ├─ ro / relro(data) / bss 分段
                 │           ├─ patch relocs（CallRel32/Abs32/Rel32/TpOff32/ImageMark/TableRel32）
                 │           ├─ append_symbols（仅 -g/--symbols） elf.cpp:48
                 │           └─ 写 ELF 头 + program headers + 追加 section（可选）
                 │
                 └─[H] 收尾：--facts / --deps / 插件输出 / --time 统计   main.cpp:3617-3690
```

### 4.2 关键环节逐条（源码证据）

**driver**：`main.cpp:4028 compile_main` 负责把命令行拆成 `Vec<Unit>`（源文本 + 每个 unit 的 `-D/-I/opt/isa/lang`），在 `-c` 或 `-S`/`-E` 时分流（`main.cpp:4114-4140`）；正常构建走 `compile(opt, &units, nullptr)`（`main.cpp:4216`）。`run`/`upgrade`/`--diff-opt` 在 `main_on_large_stack` 开头截流（`main.cpp:3841-3846`）。

**预处理**：见 §3。另外有几个独立子机制：
- **系统头白名单**：`preprocess.cpp:404 known_system_header` / `:436 linux_header` / `:517 builtin_header` —— FTLC 不解析 glibc 的 `<sys/...>`，未提供的头按空文件读（`docs/differences.md:17`）。
- **库 prelude 镜像是预词法化的**：`front/libimage.cpp:2018 load_library_image` 校验 `magic="FTLIMG09"` + `source_hash()`（= `layout_hash ^ lib_source_hash`，`:28-45`），失败则回退源码词法（`main.cpp:3222-3236` 报 "stale or corrupt"）；`src/unity.cpp:141 static_assert(lib_image_layout == layout_hash)` 把镜像与编译器的 token/layout 绑死。
- **插件/`__import` 提供者**：`main.cpp:2538 ProviderPass::run`，在 lex 后、parse 前把 `__import`/`__import_type` 调用替换为生成的 C++ token（`lexer.cpp:978-980`）。

**lexer**：`RawLexer` 先做纯 token 化（`src/front/lexer_raw.cpp` 2499 行），`finish_tokens` 建括号配对（`lexer.cpp` `link_brackets`）。字符串/标识符驻留于 `interner()`。

**parser+sema**：`Parser::run()` 逐 token 驱动，`top_level()`（`parse_decls.cpp:5854`）处理声明；表达式解析（`parse_exprs.cpp`）内部直接调 `call_overload_set/pick_overload`（如 `parse_exprs.cpp:2650,3425`）等 sema 函数；模板实例化惰性（`parse_lazy` → `drain_lazy`，`parser.cpp:2103-2129`）。

**IR lowering**：`ir/lower.cpp:3520 Module lower(Program&, const LowerOptions&) { return Lowerer::run(...); }`。IR 是**带类型的 SSA-ish 三地址码**，函数分 `Block`，指令为 `Inst*`，含 `Phi/Br/CondBr/Switch/Ret/Call/Syscall/Alloca/GlobalAddr/StrAddr/...`（`ir/ir.h:23-36`）。`ir/builder.h:11 IRBuilder` 是 lowering/pass 期造指令的句柄。

---

## 5. 优化 pass 列表与后端

### 5.1 pass 清单（按 `ir/passes.h` + `ir/pipeline.cpp` 的实际调用顺序）

`ir/passes.h` 声明 **171 个函数**；`ir/pipeline.cpp:958 optimize()` 分两段：

**(1) 模块级（`pipeline.cpp:995-1080` 区）**【读码】**
`infer_noreturn` → 写摘要 `compute_write_summaries` → `hoist_loop_invariants` → `inline_calls`（2 次：先小函数、后全量）→ `propagate_constant_arguments` → `pass_in_registers` → `return_in_registers` → `compute_no_capture` → `identical_functions`（合并相同函数）→ `memo_lookup` → `for_each_function(phase)`。

**(2) 逐函数 `optimize_function()`（`pipeline.cpp:273`，41 处 `GATED` 守卫）** 主要 pass（按源码出现顺序节选）：
- 常量与 CFG：`resolve_constant_p`、`simplify`、`simplify_cfg`、`eliminate_dead_code`、`local_value_numbering`（LVN）、`fold_constant_branches`、`compute_rpo`
- 标量清道：`sroa`、`promote_allocas`/`mem2reg`、`load_through_alloca_phis`、`split_copy_words`、`combine_byte_loads/stores`、`drop_dead`
- 循环：`fold_counting_loops`、`hoist_loop_invariants`（LICM）、`unswitch_loops`、`promote_loop_loads` / `promote_loop_memory`、`unroll_loops`、`unroll_and_jam`、`collapse_nests`、`evaluate_constant_loops`、`remove_empty_counted_loops`、`reduce_counter_products`、`rebase_latch_counters`
- 分支/控制流：`fold_branch_conditions`、`thread_decided_branches`、`jumpthread`（jump threading）、`if_convert`（条件传送/if 转换）、`condchain`、`fold_dominated_branches`、`merge_equality_chains`、`thread_state_machines`、`tailrec`（`eliminate_tail_recursion`）、`coroutines`
- 内存/别名：`compute_write_summaries`、`eliminate_dead_stores`（DSE）、`drop_stores_of_loaded_values`、`forward_stores_through_joins`、`storemerge`（`merge_zero_fills`、`split_combined_stores`）
- 整数/位运算：`recognize_bit_loops`、`fold_three_way_compares`、`fold_load_extensions`、`widen_sign_extensions`、`narrow_low_half_arith`、`zero_extend_unread_signs`、`reassociate_by_height`、`reciprocal_invariant_divisions`（除法→乘法倒数）
- 向量化：`vectorize_loops`（`vectorize.cpp` 6053 行）、`vectorize_permutations`、`vectorize_lanes`（`vectorize_lanes.cpp` 2657 行）、`slp_vectorize` / `slp_vectorize_f32x4` / `slp_vectorize_int`（`slp.cpp` 1348）、`lane_candidates`、`vector_shift_immediates`
- 事前/事后收尾：`optimize_function` 末尾 `remat_spilled_consts` 属 codegen；`end_noreturn_blocks`/`fold_unreachable`/`cleanup_function` 在模块级先跑。

`--facts` 里的 `inlined/calls/loops` 数据即来自 pass 记录的 `IR::Facts`（`driver/facts.cpp`，实测输出见 §6.5）。

### 5.2 后端

- **接口**：`src/backend/backend.h:50 class Executable final : public IR::FunctionSink`，`FunctionSink::take(Function&)` 是「优化完一个函数就码出它」的流式接口（`pipeline.cpp` 的 `sink->take(f)` 调用），**这是 whole-program 却不必把全部机器码同时驻留的另一半原因**：每个函数优化后立即 codegen 并 `release_body(f)`（`pipeline.cpp` `phase` lambda）。
- **flowgraph**：`backend/flowgraph.cpp:8 build`（succ 压平）→ `:23 analyze`（RPO、立即支配者 idom 迭代、支配树孩子、dom_pre）。
- **活跃度**：`backend/liveness.h` 模板 `solve_liveness`，位集迭代到不动点（`cross_block_uses` 处理 Phi）。
- **register alloc**：`backend/regalloc.cpp:1454 linear_scan`（基数/区间扫描）、`:1458 local_scan`，`regalloc.h:177/179`；`LiveInterval` 分裂/合并（`regalloc.cpp:8-90`）、spill 成本 `:2428`；x64 codegen 侧 `allocate()`（`codegen.cpp:376`）+ `spill_off_/remat_spilled_loads`（`:2513`）与 `layout_frame`（`:384`）。
- **调用约定/寄存器文件**：`backend/backend.h:76 RegisterFile`（Int/Float/Wide 三类）、`:90 CallConv`、`:97 RelocKind`（x64/A64/table/image 各类重定位）。
- **codegen**：
  - x64：`arch/x64/codegen.cpp:8361 generate()` → 逐块 `emit`；`9466 Executable::write` 拼装；`8711 emit_start` 生成入口。自带 x64 机器码编码器（`arch/x64/x64_asm.h` 里 `Asm` 类）；手写 `asm` 语句经 `att_asm.cpp:432 Assembler` 解析（AT&T 语法，`arch/x64/att_asm.cpp:1735 att_register`）。
  - a64：`arch/a64/codegen.cpp`（同形状）；wasm：`arch/wasm/codegen.cpp` + `arch/wasm/structure.cpp`（`FTL_STRUCTURE`）。
  - 内联 `asm` 与 `musttail`：`main.cpp:3563-3571` 后置检查，`report_missed_tail_calls`（`main.cpp:3012`）。

---

## 6. 无 `.o`/无链接器下多文件如何合并为单一静态可执行文件

### 6.1 合并的五个环节（源码证据）

1. **文本级合并（读一次）**：`pull_units` + `IncludePlan::build_units`（§3.1）；多 TU 在 `text` 中顺序拼接，插入 `# line` 标记和 `__ftl_tu_end` 哨兵（`preprocess.cpp` `start_units` 用 `unit_langs` 切换 C/C++，`:6162`）。
2. **单一 `Program`（符号表合并）**：`parse()` 一次建造整个 `Program`；重名/重复定义在 parser 报错（实测 `ftlc a.o a.c` → `multiple definition of 'main()'`）。符号在 `interner()`（全局字符串驻留）里按名比对；每 TU 结束 `end_translation_unit()`（`parser.cpp:1640`）做 weak/别名/模板实例的归并（`unit_weak_end`、`link_to`、`alias_thunks`、`asm_same_func_`）。静态内部链接通过 `static`/匿名命名空间重命名（`preprocess.cpp:5761-5790` `static_words` 判断）。
3. **单一 `Module`（IR 合并）**：`IR::lower(prog, lo)` 把 `Program` 的所有函数/全局一次性造成一个 `Module`（`ir/ir.h:865`：`Vec<Function*> funcs; Vec<Global> globals; Vec<String> strings; UnorderedMap<const Function*,Pair<String,String>> host_imports;`）。
4. **重定位内部化**：函数与全局在最终镜像里有确定偏移；调用/数据访问先记 `FuncCode.calls`/`abs`（`RelocKind`，`backend.h:97`），在 `Executable::write` 里先给所有函数排序并分配 `text_pos`（`codegen.cpp:9462-9470`），再由 `os/linux/elf.cpp:231 write_executable` 逐条 `patch_i32/patch32`（`elf.cpp:430-530`，如 `CallRel32`, `Rel32`, `Abs32`, `TpOff32`（TLS）, `TableRel32`, `ImageMark`（-pie 的 relr/rela 基准））。
5. **只保留活的对象**：`mark_live(img, m, glob_live, str_live)`（`elf.cpp:246`）遍历 reloc 与全局访问，未用的全局/字符串不写进镜像；`ro`（只读）、`relro`（-pie 的只读数）、`data`/`bss` 三段，`glob_addr[]`/`str_addr[]` 表在写出时确定最终地址。

### 6.2 `-c` 的 `.o` 是什么？【实测 + 读码】

- `ftlc -c a.c -o a.o` 产出的不是 ELF 可重定位目标：`file` 报 `ELF 64-bit LSB relocatable, x86-64, stripped`，但 **`readelf -S` 只有 3 个节头**：`.ftlc.tu`（PROGBITS，0x867 B）、`.shstrtab`（0x14 B）、空节；没有 `.text/.data/.symtab/.rela`。内容 `ftlc-unit 1\npath …\nfile …\ntarget x64-linux\nlang c\nopt 1\nisa …\ndefs …\npredefs …\nsource <源代码文本>`（`driver/main.cpp:2164 serialize_unit`，`elf.cpp:579 object_file` 用 `.shstrtab` 名 `".ftlc.tu"` 封装）。
- `strings a.o` 直接能看到源代码行 `int main(void){ printf("%s", GREET); return 0; }` 和头文件路径。`u1.o` 只有 1168 B（即便 `u1.c` include 了 20k 行的 big.h——**头文件不进 .o**，只记在 `headers` 的哈希清单里：`main.cpp:3412` 把 `deps`+`load_deps` 的 `fnv1a` 路径写进 `u.headers`，`read_objects`（`main.cpp:2406-2415`）在合入时校验头文件没变）。
- 链接 `.o` 时：`compile_main` 读入 `.o` 的 `.ftlc.tu` 反序列化成 `Unit`（`main.cpp:2386 read_objects` → `:2194 deserialize_unit`），于是多个 `.o` 就是多个 `Unit`，回到同一条 `compile()` 路径，**不是传统链接**。

### 6.3 内置运行时 / 库镜像 / 缓存

- **运行时源码内嵌**：`build/gen/runtime_embed.cpp`（3.7 MB，由 `tools/mkembed.cpp` 把 `rt/arch/*.c` + `rt/os/*.c` + `rt/runtime/order.txt` 列出的 29 个 .c 按序拼成 1,233,247 字符的字符串 `runtime_source`）；`prelude_source` 同法拼接 `rt/prelude/order.txt` 的 41 个头（`rt/prelude/order.txt:3-6` 说明「prelude 依赖声明顺序」）。
- **预词法化库镜像**：`build/gen/libimage.bin`（14,246,377 B）由 `tools/mkimage.cpp` 调用 `Ftl::build_library_image()` 生成；加载在 `front/libimage.cpp:2018`（`load_library_image`），校验 `magic[8]=='FTLIMG09'` + `source_hash()==layout_hash ^ lib_source_hash`；每段带 `(kind, cxx, strict, names)` 描述（`:2048-2080`），只解码所需 prelude 段。`unity.cpp:141 static_assert(lib_image_layout == layout_hash)` 是编译期锁。
- **rtmemo（预编译运行时函数缓存）**：`docs/build.md:18-30` 用 `src/tools/train/*.c|cpp` + `FTLC_RTMEMO_RECORD` 录制运行时函数机器码，`mkembed --rtmemo` 生成 `rtmemo.inc` 并编进编译器（`codegen.cpp:9094-9102`）；运行时查表 `Executable::memo`（`:9192`），key = 函数名+签名+callee facts（`:9153 key_callee_facts`）。
- **`--cache`（构建缓存）**：`driver/cache.cpp`（`lookup:263`/`store:392`），按命令行+源文件内容哈希命中整次编译结果（含输出 exe 字节），并做**函数级代码 pack 缓存**（`main.cpp:3882-3910` `session.funcs` + `Backend::func_code_cache`，`func_code_cache` 在 `codegen.cpp:9468` 记录新码）。
- **磁盘上的 `-S` 输出**：`-S` 是**事后**用 `objdump -d` 解码已生成的 exe（`driver/asm_listing.cpp:70-74`），不是独立汇编产物；实测 `ftlc -S t.c -o t.s` 头部写着 “decoded by objdump; not meant to be re-assembled”。

---

## 7. 强项 与 潜在问题

### 7.1 强项（≥5，附证据）

1. **构建阶段数少、且无文件边界**：不产生外部预处理、汇编、链接步骤（§1.2）。实测 `ftlc -O0 a.c b.c -o prog` 输出 2304 B 静态 ELF；`--time` 五段合计 4,606 µs（见 §8 输出）。
2. **头文件只读一次的物理+语义两层**：`IncludePlan` 按规范路径去重，`Preprocessor` 在多 C++ TU 间重放宏日志（§3.2）；实测同一 20k 行头文件两 TU 只翻一份（34 ms vs 两份 51 ms）。
3. **预词法化库镜像**：14 MB 的 `libimage.bin` 让 `std::`/C 头几乎零解析成本；实测 `--time` 显示 `library from image (embedded)`（§8），镜像 hash 不匹配会回退源码并有诊断（`main.cpp:3222`）。
4. **整程序可见 + 流式 per-function codegen**：`FunctionSink` 逐函数 `take/release_body`（`backend.h:50`、`pipeline.cpp`），既享受跨文件内联/常量传播（`--facts` 实测 `main` 内联 `__ftl_put_fmt_cstr`），又不像传统 LTO 那样一次性把全程序机器码堆内存。
5. **自写全链路后端，外部依赖为零**：x64/a64/wasm 机器码编码器 + ELF/PE/Mach-O/Wasm/DWARF 写出器都是仓库内 C++（`arch/*`+`os/*` 26k 行），`readme.md:6` “Zero dependencies”；二进制能自举（`docs/build.md` stage1→stage2→stage3）。
6. **错误/诊断与 `--facts` 的一等公民化**：`--diagnostics-format=json`、`--fix`、`--facts`（优化器为何不内联/不向量化，实测 §6.5）直接从 pass 内部产生；`driver/diagnose.cpp`/`warnings.cpp`/`lint.cpp`/`lifetime.cpp`（front 侧 ~8k 行）。
7. **可复现的确定性构建**：stage2/stage3 `cmp` 相同（`docs/build.md:31`；本机 work log `findings/2026-12-31/SUMMARY.md` 亦记录 stage2 sha == 官方 sha `7a42053f…`）。

### 7.2 潜在问题（≥5，按严重度/证据强度）

| # | 问题 | 证据 | 性质 |
|---|---|---|---|
| P1 | **`.o`/`.a` 是 FTLC 私有容器，与外部工具链完全不互通**：`readelf`/`nm` 看不到任何代码符号；`ld` 无法链接；`-lz`/`-lssl`/预编译 `.o/.a/.so` 直接报错（`docs/differences.md:16-17`、`docs/agents.md:40`） | 实测 `.ftlc.tu`；issue #384 正是「增加原生对象文件」的提案 | 设计取舍，但决定了迁移成本 |
| P2 | **无机器码 `.o` 导致构建系统层面无法做传统增量**：`-c` 存源码，所以任何 `-c` 的产物仍需最终链接时重编；issue #675「一行改动后 --cache 重建约等于冷构建」、#541（增量编译技术报告）、#394/#357（`--cache` 函数级缓存失效） | `issues-2026-12-30.json` 的 #675/#541/#357/#394；`driver/cache.cpp` 的整命令 key | 性能模型的核心弱点 |
| P3 | **跨 TU 共享读（`shared_include`/`closing_rest`）正确性风险最高**：0.4.22 已出过「跳过 `#else`」错（issue #2，hot 修复）；0.5.8 的 `closing_rest` 分支仍在（`preprocess.cpp:6030`），且 `share` 只对 C++ 多 TU 生效 | issue #2 全文（含 `guard.h` 三文件复现）、`preprocess.cpp:5984-6040` | 逻辑脆弱点；建议做 fuzz/差分（对照 clang）
| P4 | **`-S` 不是真汇编，`--emit-ir` 不是稳定接口**：`-S` 依赖外部 `objdump`（`asm_listing.cpp:70`）；`--emit-ir` 打印内部 IR 且含整份运行时（实测 t.c 一行 76 行 IR，含 `__ftl_exit/__ftl_flush_raw`） | 实测 §8；`docs/changes/` 无 IR 稳定性承诺 | 工具链可集成性差 |
| P5 | **`-pie` / 内联 asm 的地址模型限制**：绝对地址 asm 在 `-pie` 报错（`elf.cpp:511-516`）；`Rel32` 超 2GiB 有 fatal（`elf.cpp:518-523`）；小代码模型 | `docs/differences.md:23-25` | 大程序（>2GiB 代码/数据距离）硬限制 |
| P6 | **运行时/库语义与 glibc 的偏差成体系**：`rand()` PCG、`std::hash`/`<random>` 分布不同、`std::vector<bool>` 一字节/元素、`std::regex` 仅 ECMAScript、无 DNS（`getaddrinfo` 只接受数字/localhost）、无 `iconv`、locale 仅 4 个 | `docs/differences.md` 全文（Numbers/Libraries 两节 60+ 条） | 从 GCC/Clang 迁移会出现静默行为差 |
| P7 | **`--facts` 只在链接时写，`-c` 时被警告丢弃**（`main.cpp:4125`）；`-c` 对象里的头文件哈希校验使得「头文件被删/改」即 fatal 重编（`main.cpp:2406-2415`） | 实测 `ftlc a.o a.c` 报多重定义；读码 | 构建系统集成摩擦 |
| P8 | **`main.cpp` 单文件 4418 行 + unity 单编译单元**：任何改动重编整个编译器；构建时间/内存大（本机 stage0→stage3 记录 66.7 MB stage0、约 32 s style） | `findings/2026-12-31/SUMMARY.md` 的 bootstrap 记录；`docs/build.md:14` | 维护/CI 成本 |
| P9 | **多 TU 的 C/C++ 混编限制**：`share = cxx_units > 1`（C 不共享）；`unit_langs` 切换语言时预定义宏整表重建（`preprocess.cpp:6167 switch_language`）；`-funsigned-char`/`-fgnu89-inline` 必须所有 unit 一致否则 `Fatal`（`main.cpp:3105-3112`） | 读码 | 混编项目的边界条件 |
| P10 | **内置库/prelude 与编译器版本强绑定**：`libimage.bin` 的 `source_hash = layout_hash ^ lib_source_hash`，`unity.cpp:141 static_assert` —— 升级库必须重生成镜像并重编编译器；镜像陈旧时回退源码（变慢但有诊断） | `libimage.cpp:28-45`、`main.cpp:3222` | 发布工程负担 |

---

## 8. 实测输出（≥3 个真实命令）

> 目录 `/home/nick/.gopi/sessions/01a2c8e4-fae8-7d7d-97c0-f3e1c8abaa4d/exp/`。文件：`helper.h`（`#include <stdio.h>` + `#define GREET "hi from header\n"`）、`a.c`（`#include "helper.h"` + `main` 打印 GREET）、`b.c`（include 同头，定义 `helper2`）。

**(1) 多文件 → 单一静态可执行 + 无符号表**
```
$ ftlc -O0 a.c b.c -o prog && file prog && ./prog
prog: ELF 64-bit LSB executable, x86-64, version 1 (SYSV), statically linked, no section header
hi from header
$ ls -l prog            → 2304 字节
$ nm prog               → nm: prog: no symbols
$ readelf -S prog       → There are no sections in this file.
$ ftlc -g -O0 a.c b.c -o pg && nm pg | head
00000000004005e2 T __ftl_eq16
000000000040025a T __ftl_exit
00000000004002c7 T __ftl_flush
0000000000400325 T __ftl_flush_raw
...（-g 才有符号表，与 docs/differences.md:29 一致）
```

**(2) `-c` 的对象是 `.ftlc.tu` 容器（不是机器码）**
```
$ ftlc -O0 -c a.c -o a.o; file a.o; readelf -S a.o; strings a.o | head
a.o: ELF 64-bit LSB relocatable, x86-64, version 1 (SYSV), stripped
  [ 1] .ftlc.tu   PROGBITS   0000000000000000  000040  0000000000000867 ...
  [ 2] .shstrtab  STRTAB     0000000000000000  0008a7  0000000000000014 ...
ftlc-unit 1
path 70
/home/nick/.gopi/sessions/.../exp/a.c
target 9
x64-linux
lang 1
int main(void){ printf("%s", GREET); return 0; }   ← 源码在对象里
$ ftlc -O0 -c u1.c -o u1.o; ls -l u1.o     → 1168 B（u1.c include 了 20,502 行的 big.h，头文件不进对象）
$ ftlc a.o b.o -o prog3; ./prog3            → hi from header   （link 时复用同一 compile() 路径）
$ ftlc a.o a.c -o prog4
a.c:2:5: error: multiple definition of 'main()'   （符号合并发生在 parser，不在链接器）
```

**(3) `--time` 五段耗时（证明五段式流程在单进程内）**
```
$ ftlc --time -O3 a.c b.c -o prog2
ftlc --time  a.c, -O3, library from image (embedded)
  lex + preprocess      1338.8 us   29.1%  ███████
    2 parallel loops, 2 threaded: work 334.2 us, took 142.2 us
  parse + sema          1784.9 us   38.7%  █████████
  lower to IR            502.2 us   10.9%  ███
  optimize + codegen     817.2 us   17.7%  ████
  write object           163.6 us    3.6%  █
  total                 4606.7 us
```

**（4）头文件只读一次（同头共享 vs 不同路径副本）**
```
big.h = 20,000 个函数式宏 + 500 行 inline 函数（20,502 行，572 KB）
u1.c/u2.c 都 #include "big.h"；u3.c #include "bigcopy.h"（内容相同、不同路径）
$ ftlc --time -O0 u1.c -o q1        → lex+preprocess 33264.1 us, parse+sema 3112.4 us, total 38264.5 us
$ ftlc --time -O0 u1.c u2.c -o q2   → lex+preprocess 34025.5 us, parse+sema 2906.8 us, total 37886.1 us   （≈1 份）
$ ftlc --time -O0 u1.c u3.c -o q3   → lex+preprocess 51010.9 us, parse+sema 2803.0 us, total 55029.0 us   （≈2 份）
$ ftlc -E a.c b.c | wc -l → 8       （-E 每文件独立展开，不代表整程序构建的共享行为）
```

**（5）`--emit-ir` 与 `-S`**
```
$ ftlc --emit-ir t.c | head -12
func main() -> i32 {
b0:
  Ret 7            ← 常量折叠：main 直接返回 7（t.c: int f(int a,int b){return a*b+1;} main→f(2,3)）
}
func __ftl_exit(i32) -> void { ... }
$ ftlc -S t.c -o t.s; head -9 t.s
# t.c: FTLC 0.5.8 -O3, the machine code of the program's functions (decoded by objdump; not meant to be re-assembled)
main:
	movl	$0x7,%eax
	retq
```

**（6）`--facts`（优化器自述）**
```
$ ftlc --facts=/tmp/facts.json -O3 a.c b.c -o p3; head -c 400 /tmp/facts.json
{"ftlc_facts": 1, "opt": 3, "functions": [
{"name": "main", "shown": "main", "at": "a.c:2", "runtime": false, "ir_before": 20, "ir_after": 37, "code_bytes": 103, "frame_bytes": 8, "spill_slots": 0,
  "inlined": [{"callee": "__ftl_put_fmt_cstr", "at": "a.c:2"}],
  "calls": [{"callee": "__ftl_put_str", "at": "a.c:2", "why": "declared noinline"}],
  "loops": [{"vectorized": false, "why": "control flow in its body (2 blocks; ...)", "at": "a.c:2"}], ...
```

**（7）`--cache` 命中（整命令缓存，非阶段流水线）**
```
$ time ftlc --cache=on -O3 a.c b.c -o p2   → real 0m0.003s（第二次；首次 0.009s）
```

**（8）`ftlc --version`**：`ftlc 0.5.8 (x64-linux)`。

---

## 9. 「流水线」术语的最终界定（问答）

- **「废除流水线」= 废除 GCC/Clang 的构建流水线**：`预处理(cc1 -E) → 编译(cc1/cc1plus) → 汇编(as) → 目标文件(.o) → 链接(ld)` 这套**跨进程、以文件为边界、逐文件**的流水线。FTLC 用**一个进程 + 一次 `compile()` + 一份内存中的 `Program/Module`** 取代它（rysana.com/ftlc 原文：no headers read again and again, no object files, no assembler, no linker）。
- **不废除**：编译器**内部**的词法→语法/sema→IR→优化 pass→寄存器分配→codegen 的逻辑阶段（`--time` 仍把这五段计时，`ir/pipeline.cpp` 仍是 171 个 pass 函数的编排）。
- **「头文件只读一次」分两层**：物理层 `IncludePlan` 的 `paths/canon_ids` 去重（所有 C/C++ 都生效）；语义层 `Preprocessor::shared_include + reuse` 的宏状态重放（仅多 TU C++ 生效）。`-E`、单文件、C 多 TU 不共享语义。

---

### 附：本报告方法
- 源码：`git -C /home/nick/work/ftlc-upstream rev-parse HEAD` → `5028e2f…`；只读（未 add/commit/修改）。
- 二进制：`/mnt/sda2/clangdev/ftlc-0.5.8/official/ftlc-x64-linux`，sha256 `7a42053ffcecd6fb8678ac6d4de20aae0207e3a4b525f4bb9abcbdeaf09efe13`（与 `checksums.txt` 一致，见 `findings/2026-12-31/SUMMARY.md`）。
- 实验文件均在会话证据目录 `exp/`，不在 git 树内。
- 未验证项（明确标注为推断）：pass 的具体效果（未逐 pass 断点取证）、`-pie`/PE/Mach-O 路径（未在 Linux 上实测）、`shared_include` 宏重放的完整正确性边界。
