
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
