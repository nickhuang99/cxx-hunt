# FTLC Agent-Surface 实测（2027-01-01 05:0x CST）

二进制：`ftlc 0.5.10 (x64-linux)`（官方 `ftlc-x64-linux`，sha256 `855dd1b0cedc05b9b3780219dd28a95a7ead1ddfec97196647e11a4c7832ebc0`，与 checksums.txt 一致）。
所有命令在 `findings/2027-01-01/agent-surface/work/` 下实测（本机 HP），文件都在 `work/`。

## 1. `docs/agents.md` 承诺逐条实测

| 文档承诺 | 实测 | 结果 |
|---|---|---|
| `ftlc -o app x.cpp` → static executable, 默认 -O3 | `ftlc -O3 -o hello hello.cpp`；`file hello` → `ELF 64-bit LSB executable, x86-64, statically linked`；`ldd hello` → `not a dynamic executable`；8832 B | **符合** |
| `ftlc run -O0 prog.cpp args...` 传参并运行 | `ftlc run -O0 prog.cpp first second` → `argc=3 argv1=first`；`rc=0` | **符合** |
| `run` 未变跳过（缓存） | 首次 0.01 s、第二次 0.00 s；编辑后再 0.01 s；缓存目录 `/home/nick/.cache/ftlc/run/<hash>` 存在 | **符合** |
| shebang `#!/usr/bin/env -S ftlc run` | `tool.ftlc` 加 shebang + chmod +x，PATH 前置后 `./tool.ftlc a b` → `tool args=3`；第二次 0.006 s | **符合** |
| `run` 返回程序自身 exit code | `return 7` → rc=7；`return 300` → rc=44（=300&255） | **符合** |
| `--diagnostics-format=json` 每行一个 JSON：kind/severity/file/line/col/message/notes/fixits | `err.cpp`/`e2.cpp` 实测三条：`kind=generic`+`fixits=[{edit,file,line,col,len,text,applies}]`；`kind=no-such-member`+`label="did you mean 'val'?"`+`applies:false` fixit；`kind=failed-conversion`；warning 带 `flag:"-Warray-bounds"`；`notes` 数组带子对象 {kind,file,line,col,message} | **字段齐全**（与文档一致；`file`/`line` 对无文件诊断可为 null/0 未在本次测到） |
| `--fix` 实际成功率 | 见 §2 | **部分**：语法类 fixit 1/1 成功，拼写类 fixit `applies:false` 不应用 |
| `--fix-dry-run` | `fx2` → `ftlc --fix-dry-run: no fixes to apply`（此时 fx2 已修好）；`-Wparentheses` fixit 的 `applies:false` | **符合（无 fix 时明说）** |
| `--fix` 末行 fix_summary | `{"kind":"fix_summary","text":"fixed: fx2.cpp:4: insert ';'\nfixed: fx2.cpp:5: insert ';'\nftlc --fix: 2 fixes applied in 1 file\n"}` | **符合** |
| exit code 0/1/2/4 | 成功 0；程序错误 1；`--bogus` → 2；ICE 4（另测：`using namespace boost::parser; auto p=string("a")` → 4） | **符合** |
| C 默认 gnu23、C++ 恒 C++23 | `--version` 的 `-h` 页写明（未逐字节测 gnu23 宏集） | 文档 |
| `ftlc install` / FTL TS | `ftlc install` 列出 `ts`；`ftlc install ts` 成功（`ftl-ts of release 0.5.10 installed`，sha256 与 checksums.txt 的 `ftl-ts-x64-linux` 一致 `e8d9807b…`，22.7MB 静态 ELF）；**但本机执行 `ftl-ts --version` 失败**：`ftl-ts: cannot start a thread: there is a limit on threads or memory`（exit 70）。`strace` 见它先 `mmap` 12817793024 B（11.94 GiB, MAP_NORESERVE）再 `mmap` 536903680 B（512 MiB MAP_STACK）失败 ENOMEM；本机 `ulimit -Hv`=12582912 KiB（12 GiB 硬上限，不能提）。`--threads 1`、`taskset -c 0,1` 均同 | **安装成功、本机不能运行（环境限制，RPATH/arena 预留 vs RLIMIT_AS）**；与 ftlc 本体无关 |
| plugins 真能跑通 | 从 0.5.10 源码 `sh plugins/build.sh`（FTLC=0.5.10 二进制，本机）成功产出 `ftlc-plugins` 30.9MB 静态 ELF，`--plugins` 列出 8 个插件（csv/json/layout/re/toml/si/soa/sql）；8 个 example 全跑通：data→`shop on port 8080…`、sql→`1 Ada…`、regex→`GET /index.html took 12 ms…`、si→`1.5 kg needs 73.6 W…`、soa→`boid 2 at (2.5, 1.0)…`、layout→`Trade 40 bytes, PackedTrade 24, Node 64, Ring 128` | **8/8 实跑通过** |

## 2. `--fix` 成功率小样本（4 个文件）
| 文件 | 错误类 | fixit | --fix 后 | 再编译 |
|---|---|---|---|---|
| fx1.cpp（漏 `;` ×2 + `s.vale` 拼写） | 语法 + 拼写 | 语法：insert `;` `applies:true`；拼写：replace-span `val` `applies:false` | 应用 1 处（`int x = 1;`），拼写未改 | 仍 1 error（`no member named 'vale'`） |
| fx2.cpp（`printf(...)` 少 2 个 `;`） | 语法 | insert `;` ×2 `applies:true` | 应用 2 处 | 0 error |
| fx4.cpp（`if (x = 2)` `-Wparentheses`） | 警告 | replace `=`→`==` `applies:false` | 不应用（fix_summary: no fixes to apply） | — |
| fx5.cpp（`-Wunused-variable`） | 警告 | 无 fixit | — | — |
结论：**语法类修好率 2/2（3 处）；拼写/警告类 fixit 默认 `applies:false`，`--fix` 不应用**（文档也写明 `applies` = "whether --fix makes it"，行为与文档一致）。Agent 不能指望 `--fix` 修拼写。

## 3. Agent 小工具（single binary）
源码 `work/logtool.cpp`（日志汇总工具：`--top N` / `--level L` / `-h`，读文件、按级别计数、ERROR 去重排序取 top）。编译一条命令：
```
ftlc -O3 -o logtool logtool.cpp    # 0.09 s（冷缓存 FC_NOCACHE=1），二进制 52864 B，static，ldd "not a dynamic executable"
```
运行实测：
```
$ ./logtool --top 2 sample.log
files=1 lines=5
ERROR=3
INFO=1
WARN=1
    2  ERROR disk full
    1  ERROR timeout
$ ./logtool --help   → usage 行，rc=0
$ ./logtool --bogus  → unknown option --bogus，rc=2
$ ./logtool /nope.log → cannot open /nope.log，rc=1
```
对比 g++ 16.2.0：`g++ -O3` 1.88 s（冷）、`g++ -O3 -O0` 1.12 s；ftlc `-O3` 0.09 s、`-O0` 0.04 s（**~20x / ~25x**）；产物 gcc 42128 B 动态链接（依赖 libstdc++.so.6），ftlc 52864 B 静态无依赖。运行输出与退出码三例与 gcc 版逐字节一致。
体感（L2 心得）：① 最顺的是「一条命令出静态单文件」与 `ftlc run` 的秒级增量——不用 Makefile/链接器路径/`-lstdc++`，Agent 不会卡在编译链路；② 唯一卡点是 `ftl-ts` 在本机因 12 GiB RLIMIT_AS 预留直接起不来（与 ftlc 本体无关，但要给 Agent 用 TS 需要更大地址空间或调小 arena）；③ `--diagnostics-format=json` 的 fixit 带 `applies` 字样很贴心，但拼写类不给自动修，Agent 仍要自己改一行。与 gcc 比：短生命周期的小工具/探针/校验脚本，ftlc 省事（20x 冷编译 + 零依赖产物 + JSON 诊断）；只有需要系统头/预编译库/系统 ABI 的既有项目才回到 gcc。

## 4. 插件 × Agent 工具组合（05:18 CST 追加）
`work/scan.cpp` + `work/cfg.toml`：工具把配置（`name`/`top`/`level`）用 data 插件在**编译期**读成 `constexpr`（`__load("cfg.toml")`），再照常解析参数+读日志。
- 用 **ftlc-plugins**（含 data 插件）：`ftlc-plugins -O2 -o scan scan.cpp` → 0.095 s，50432 B 静态 ELF；`./scan sample.log` → `logscan: lines=5 / ERROR=3 INFO=1 WARN=1 / 2 ERROR disk full / 1 ERROR timeout`，rc=0；无参数 rc=2，缺文件 rc=1。
- 用**无插件 ftlc 0.5.10** 编同一文件：明确报错 `no plugin of this ftlc reads '.toml' files: without one a file loads only as bytes, not as 'Cfg' (FTLC built with plugins reads .json, .csv and .toml)` → 说明插件是独立的编译器构建，诊断可读且给出替代。
- 用 g++ 编同一文件：rc=1（`__load` 是插件语法），正是设计预期（配置必须在编译期，不是运行期 parse）。
- 体感：插件把「读配置→解析→校验」从运行期搬到编译期，工具二进制里没有 TOML 解析器；代价是必须用 `ftlc-plugins` 这个自建二进制（官方 ftlc 不带插件）。

## 5. `--diff-opt` 与诊断面补充（05:20 CST）
- `ftlc --diff-opt ub1.cpp`（越界读 `a[3]`）：`diff-opt: -O0 and -O3 differ (usually undefined behavior in the program): standard output differs at line 1 (6 vs 2 bytes): -O0: 32766 / -O3: 0`；对无 UB 的 `ok1.cpp`：`diff-opt: -O0 and -O3 agree (5 bytes of output, exit 0)`。与 docs/agents.md 的 "a difference usually means undefined behavior" **一致**，Agent 自检 UB 的现成工具。
- `ftlc help all` 的 diagnostics 段核实：`--diagnostics-format=json`、`-ferror-limit=N`、`--fix`、`--fix-dry-run`、`--all-candidates`、`--lib-frames`、`--raw-diagnostics`；默认开启的警告 60+ 项（unused-variable/return-type/parentheses/array-bounds/…），`-Wall` 加 17 项、`-Wextra` 加 1 项、`-Wperf` 4 项。exit status 0/1/2/4 与实测一致。
- `--cache`/`--cache=off`/`--cache=stats`/`--cache=clear`、`FTLC_CACHE=1`、`FTLC_JOBS`、`FTLC_UNIT_JOBS`、`FTLC_RUN_CACHE_MAX`、`FTLC_CACHE_DIR`/`FTLC_CACHE_SIZE` 等 env 与文档一致（读 help 核实，未逐条实测）。
## 6. 自写 plugin（provider）+ dlopen/targets + 第二个工具（05:20–05:40 CST，按 PM 05:20 令）

### 6.1 自写 plugin `ini`（写一个真插件，不是跑 example）
目录 `work/plugin-own/`（源码 `ini.cpp`，README.md 有全部命令/输出）。约 230 行 C++，`FTLC_PLUGIN({.name="ini", .providers={".ini"}, .provide=...})`，插进源码树 `plugins/ini/ini.cpp` + `plugins/ftlc_plugins.inc` 一行，`FTLC=./ftlc sh plugins/build.sh` 重建成功（rc=0），`./ftlc-plugins --plugins` 多出 `ini  provider .ini`（8→9 个）。
`__import("app.ini")` 把 INI 在**编译期**变成带类型的 constexpr 常量（bool / long / 十六进制 / double / 引号字符串 / 裸字符串；`[section]` → `namespace ini_<section>`；数组 → `long ports[]` / `std::string_view tags[]`），编译器照常做类型检查：
```
$ ./ftlc-plugins -O2 -o app app.cpp && ./app
logscan top=2 rate=0.25 verbose=1 level=ERROR
max_bytes=4096 ports=3:80,443,8080 tags=2:b
```
4 条错误诊断全部落在 .ini 的行列，并带 `note: in expansion of provider from plugin ini` + 指向 `__import` 的那一行：
`bad.ini:2:1: error: duplicate key 'name' in section 'global'`；`bad3.ini:2:1: error: array 'ports' has mixed element types`；`bad4.ini:1:2: error: section name '' is not an identifier`；`bad2.ini:2:13: error: invalid number '12abc'`；以及用户侧类型不符 `app2.cpp:4:67: error: cannot convert 'const std::string_view' to 'long'`。
踩坑：① 把 `namespace ini_` + name + ` {` 拆成 3 个 `out.code()` 会让插件拼出坏代码（`expected '{' but found 'identifier'`）——一个 piece 必须完整闭合；② 数组混类型与 `12abc` 要插件自己检，不然会静默变成 `std::string_view`。

### 6.2 `docs/shared-libraries.md`（dlopen, experimental）与 `docs/targets.md`
见 `work/dlopen/README.md`。要点：
| 命令 | 实测输出 |
|---|---|
| `ftlc -O2 -o dl_nodl dl.cpp && ./dl_nodl` | `dlopen failed: FTLC loads shared libraries only in a program built with -fdlopen` rc=1（静态 ELF） |
| `ftlc -fdlopen -O2 -o dl_dl dl.cpp && ./dl_dl` | `dlopen libm.so.6 ok at 0x176f02d0` / `cos(0.0) = 1.000` rc=0（动态 ELF，ldd 见 libc.so.6 + libdl.so.2） |
| `./dl_dl libnothere.so` | `dlopen failed: libnothere.so: cannot open shared object file: No such file or directory` rc=1 |
| `ftlc -fdlopen -pie -o dl_pie dl.cpp` | 警告 `-pie has no effect with -fdlopen: the program loads at a fixed address`（与文档一致） |
| `ftlc -march=x86-64 / -march=native / -pie` | 均 rc=0 跑出 `ok`；`-pie` 产物 `ELF … static-pie linked`；`-S` 输出头 `# arch.cpp: FTLC 0.5.10 -O3, …（decoded by objdump）` |
多 target：文档写明每个 target 是独立二进制、没有 `-target`；本机只有 x64-linux（+ ftl-ts），a64-linux/a64-macos/x64-windows/wasm 各自独立二进制**未下载未测**（如实记录，不外推）。

### 6.3 第二个 Agent 小工具 `todo`（TODO/FIXME/HACK/XXX → TSV）
`work/todo-tool/todo.cpp`（`--counts`、`-h`、未知选项=2、缺文件=1；识别 // 与 /* 注释里的 4 种 tag）。
```
$ /usr/bin/time ftlc -O3 -o todo todo.cpp   → 0.06 s; 37184 B static ELF
$ /usr/bin/time g++  -O3 -o todo_gcc ...    → 0.84 s; 22648 B dynamic
$ ./todo files/*.cpp  → file line tag text 的 TSV（5 条命中），与 gcc 版 diff 为空；--counts 输出 `files=2 lines=10 hits=5 / TODO=2 FIXME=1 HACK=1 XXX=1` 也逐字节一致
```
体感：`ftlc -O3` 0.06 s vs g++ 0.84 s（**14x**），且产物静态无依赖；写「读文件—抽字段—出 TSV」这类 Agent 小工具，ftlc 一条命令就行。插件那条路（编译期读配置）适合「配置/数据固定、要类型检查」；代价是多一个自建 `ftlc-plugins` 二进制。

## 7. `help all` 里 Agent 相关面的补充实测（05:50 CST）

| 面 | 命令 | 实测输出 |
|---|---|---|
| `--facts=<file>` | `ftlc -O3 --facts=facts.json -o ub2 ub2.cpp` | 写出 4694 B JSON：`{"ftlc_facts":1,"opt":3,"functions":[{"name":"main","shown":"main","at":"ub2.cpp:3","runtime":false,"ir_before":33,"ir_after":31,"code_bytes":99,"frame_bytes":8,"spill_slots":0,"inlined":[{"callee":"f",...},…]…}]}` |
| `-fsanitize=undefined` | 除零 `divz.cpp` | `divz.cpp:3:45: runtime error: division by zero`，进程 SIGFPE rc=136 |
| | 有符号溢出 `ovf.cpp` | `ovf.cpp:3:32: runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'`，继续运行打印 -2147483648 rc=0 |
| | 越界读 `oob.cpp`（`a[argc]`） | **未报**（ftlc UBSan 不查这类 OOB；栈数组 OOB 用 `--diff-opt` 抓） |
| `--pgo-train=<cmd>` | `--pgo-train='./train.sh {exe}'`（脚本 `"$1"` 调用 `{exe}`） | rc=0，重编后运行输出 14999950002 与普通构一致；不传 `{exe}` 时警告 `--pgo-train: the training run wrote no profile (exit 127; …): the result is the plain build` |
| `-fprofile-generate` / `-fprofile-use` | 未独立测（PGO 走 --pgo-train 已验证） | — |
| `--cache=stats` | `ftlc --cache=stats` | `cache directory /home/nick/.cache/ftlc (off: --cache=on or FTLC_CACHE=1) / results 8 (7 distinct commands) / size 36.3 KB of 2147.5 MB / function code 7 files, 4.7 KB of 268.4 MB / hits 4 of 12 lookups (33.3%) / not cacheable 0` |
| `--cache=clear` | `ftlc --cache=clear` | `cache cleared: /home/nick/.cache/ftlc` |
| `-ferror-limit=5` | `many.cpp`（30 个未声明标识符） | 末行 `5 errors (error limit reached)` |
| `-Wperf` | `perf2.cpp`（by-value string 参数 + `a = a + a` 循环） | `warning: parameter 's' is passed by value (24 bytes + what it owns) [-Wperf] … help: take it as 'const std::string& s'`；`warning: 'a = a + ...' builds a new string each iteration [-Wstring-concat-loop] … help: append in place: 'a += a;' (ftlc --fix)` |
| `--fix` 与性能警告 | `ftlc -O2 -Wperf --fix -c perf2_fix.cpp` | `fix_summary: fixed: perf2_fix.cpp:7: replace 'a = a + a' with 'a += a' / 1 fix applied`；diff 确认只改那一行 → **性能类 fixit 可以 applies:true 并自动改**（与拼写类不同，跟 `applies` 字段一致） |

### 7.3 第三个工具 `json2hdr`（JSON → C++ 常量表，data 插件）
`work/extra/json2hdr/`：`gen.cpp` 用 `constexpr Schema schema = __load("schema.json")` 编译期读 JSON，打印生成的头文件。构建 **0.02 s**（ftlc-plugins -O2，单命令），`./gen > schema_gen.h` 生成 `kService/kPort/kTimeoutMs/kMaxBody/kBurst/kTags[]`；`use.cpp` 编译运行（ftlc 与 g++ -std=c++23）均输出 `metrics-gw:9100 body=65536 tags=2`。
坑：`__load("x.json");` 当独立语句写会报 `'__load' does not name a type`，必须 `constexpr T x = __load(...)`。

## 8. 脚本瓶颈固化（Python 热点段 → ftlc C++ single binary），PM 05:30 令；目录 `work/py-hot/`

**任务与输入**：`analyze.py` 逐行解析 300,000 行 / 24.8 MB 访问日志（24 字节/行级），统计 level、path、`(level,path)` 计数并算 FNV-1a 校验和（防死代码消除）。`genbig.py` 生成 big.log、`small.log` 前 2000 行。

| 项目 | Python 3 | C++ via ftlc 0.5.10 |
|---|---|---|
| 运行时间（big.log，3 次） | **0.78 / 0.77 / 0.79 s**（avg 0.78） | **0.04 / 0.07 / 0.06 s**（avg 0.057）→ **13.7×** |
| 编译 | — | `ftlc -O3 -o analyze_cpp analyze.cpp` **0.08 s**；56320 B 静态 ELF |
| 输出一致性 | `lines=300000`, levels 4×75000, `distinct_paths=997`, `fnv=ff20e84bc325deda` | **完全一致**（仅 top5 tie 301 并列顺序不同；两边都改 `sorted(pairs)` 后 fnv 一致——**首版不一致 d7c9… vs ff20…，对齐花 ~2 min**） |
| 启动开销 | python3 `-c pass` 0.0220 s | 空静态 binary 0.33 ms（gcc 动态空程序 0.86 ms；/bin/true 1.45 ms） |
| 每次 subprocess 边界 | — | `subprocess.run(['./empty'])` 0.330 ms；`['./analyze_cpp','small.log']` 3.14 ms（含 fork+exec 由 python 侧主导）；`['true']` 1.45 ms |
| 小输入对照 | `python3 analyze.py small.log` 53.3 ms | `./analyze_cpp small.log` ~0.3 ms（另加 2.5 ms python subprocess 开销） |

**开发+调试耗时**：写 `analyze.cpp`（~70 行，string_view + unordered_map）约 4 分钟；首次输出不一致（unordered_map 遍历序 vs Python Counter 插入序 + top5 tie-break）→ 改两边都按排序遍历后一致，调试 ~2 分钟。ftlc 编译 0.08 s，改一行到看结果 <0.15 s，迭代手感接近脚本。
**overhead vs 收益 结论**：① 收益大：Python 热循环 ≥50–100 ms 或数据 ≥ 几万行 —— 本次 0.78 s→0.057 s（13.7×），一次付 ~6 min 开发，每次调用只加 0.33 ms 启停；② 收益小：脚本总运行 <30 ms（python 启动 0.022 s 已占大头）或每次几十行输入且已有常驻进程 —— 此时 subprocess 边界 ~3 ms 会吃掉收益，应 `ftlc run` 或做成常驻/库；③ 编译 0.08 s + 静态单文件 = Agent 改一行立刻见结果的「类 JIT」手感，PM 的 6–105 ms 编译 / 80–120× 运行 / 0.4 ms 启动数字与本机量级一致（本机 13.7× 因为脚本里有文件 IO 与 dict 构建、非纯算术循环）。

## 9. 多文件 + gdb / 预处理 / --time / 硬化选项（06:05 CST，`work/extra2/`）
| 面 | 命令 | 实测 |
|---|---|---|
| 多文件 `-g -O0` + gdb | `ftlc -g -O0 -o multi main.cpp util.cpp`；`gdb -batch -ex 'break util.cpp:1' -ex run -ex bt ./multi` | 6448 B 静态 ELF with debug_info；gdb 断在 `util.cpp:1 add (a=40, b=2)`，`bt` = `#0 add at util.cpp:1 / #1 main () at main.cpp:3` |
| `-MD -MF` | `ftlc -MD -MF deps.d -c main.cpp -o main.o` | `deps.d`: `main.o: main.cpp` |
| `-E` / `-E -dM` | `ftlc -E main.cpp`；`ftlc -E -dM main.cpp \| grep __cplusplus` | 行标记 + 源码；`#define __cplusplus 202302L` |
| `-fsyntax-only` | `ftlc -fsyntax-only main.cpp` | rc=0 |
| `-S` | `ftlc -S -O2 main.cpp -o -` | 头 `# main.cpp: FTLC 0.5.10 -O3, the machine code of the program's functions (decoded by objdump; not meant to be re-assembled)` + `.text/.globl main` |
| `--time` | `ftlc --time -O2 -o multi_t main.cpp util.cpp` | lex+preprocess 2.47ms 24.3% / parse+sema 5.14ms 50.6% / lower to IR 0.35ms / optimize+codegen 1.91ms 18.8% / write object 0.29ms / total **10.16 ms**，另印 parallel loops 统计 |
| `-j 4` | `ftlc -j 4 -O2 -o multi_j main.cpp util.cpp` | rc=0，`sum=42` |
| `-ftrapv` | `ftlc -O0 -ftrapv -o ovf2 ovf2.cpp && ./ovf2` | `runtime error: signed integer overflow …`，**rc=1 停止**（UBSan 则继续跑） |
| `-fstack-protector-all` / `-fhardened` | 同源码 | rc=0，`sum=42` |
