# bible-notes 2027-01-01 — FTLC 0.5.10 × Boost 1.88 未扫库：5 条新的真 bug 与 -std 门控停发（L1/L2/L3）

## L1｜官方文档/源码精读（≥20 处）
1. `ftlc/docs/differences.md:34-36`（Language 节，逐字）：「C is C23 with GNU extensions (`gnu23`) by default. C++ is C++23 (`__cplusplus` is `202302`); `-std=c++26` (`202400`) adds contracts and pack indexing (experimental).」「Every `-std=c++` value below `c++26` compiles C++23: no `std::auto_ptr`, `register` or `throw(...)`.」「C89 forms (implicit `int`, undeclared functions) are errors with every `-std`; GCC 14 accepts them with `-std=gnu89`.」「Modules: only `import std;` and `import std.compat;`.」「No Objective-C or Objective-C++ yet, and no `-framework`.」→ 结论：-std 门控 / 版本宏 / 被移除特性 = documented by design。
2. cppreference 本地镜像（/mnt/sda3/diabloforum/cpp-20250209/en/cpp/）共读 12 页，实测字节：
   - `language/member_template.html`（74870B）
   - `language/conflicting_declarations.html`（63732B）
   - `language/function_template.html`（172162B）
   - `language/adl.html`（60023B）
   - `language/lookup.html`（40893B）
   - `language/overload_resolution.html`（146020B）
   - `language/template_parameters.html`（153707B）
   - `language/partial_specialization.html`（84013B）
   - `language/delete.html`（55266B）
   - `language/using_declaration.html`（86950B）
   - `utility/functional/function.html`（97189B）
   - `language/class_template_argument_deduction.html`（119936B）
3. `function_template.html` 关键段（「Two expressions involving template parameters are called equivalent...」）：等价 = 两函数定义在 ODR 下相同，即「same sequence of tokens whose names are resolved to same entities via name lookup, except template parameters may be differently named」；`template<int I,int J> void f(A<I+J>);` 与 `template<int K,int L> void f(A<K+L>);` 等价。→ Q4 条文依据。
4. `member_template.html:574`：「An out-of-class definition of a member function template must be equivalent to the declaration inside the class ... otherwise it is considered to be an overload.」→ Q5 的 alias/decltype 表达是否等价的条文背景。
5. `adl.html` 开头定义：ADL 是「the rules for looking up the unqualified function names in function-call expressions」，在「the namespaces of their arguments in addition to the scopes and namespaces considered by the usual unqualified name lookup」→ Q6 条文依据。
6. Boost.Fusion `boost/fusion/container/vector/vector.hpp:233-247`：`using store_at = decltype(store_at_impl<J>(static_cast<vector_data*>(nullptr)));` + `template <typename J> typename store_at<J::value>::elem_type& at_impl(J)` + const 重载。
7. `boost/fusion/container/vector/detail/deref_impl.hpp:47`：`return i.vec.at_impl(index());`（Q5 报错点）。
8. `boost/fusion/container/vector/detail/at_impl.hpp:53`：`return v.at_impl(N());`。
9. `boost/regex/v5/regex_format.hpp:917-930`：`format_traits_imp`、`static formatter_wrapper<...> f;`、`static const int value = sizeof(check_is_formatter(f(m), f(m, out), f(m, out, flags)));`。
10. `boost/regex/v5/regex_format.hpp:880-899`：`formatter_wrapper<Formatter> : Formatter, unary_binary_ternary` / `template<typename Formatter> struct formatter_wrapper<Formatter,true>` 特化。
11. `boost/regex/v5/regex_format.hpp:868-878`：`unary_binary_ternary` 的 `operator unary_fun/binary_fun/ternary_fun()`。
12. `boost/regex/v5/regex_replace.hpp:28-60`：`regex_replace(OutputIterator, ...)` 与 `regex_replace(const basic_string&, const basic_regex&, Formatter, flags)` 两个入口。
13. `boost/math/special_functions/expint.hpp:41-44` 前向声明（`typename tools::promote_args<T>::type expint(unsigned, T, const Policy&)`）与 `math_fwd.hpp:996`（`tools::promote_args_t<T> expint(unsigned, T, const Policy&)`）双声明 → Q4 真实命中。
14. `boost/math/special_functions/expint.hpp:1624`：`return boost::math::expint(n, z, policies::policy<>());`（ambiguous 报错点）。
15. `boost/math/special_functions/ellint_1.hpp:784` 与 `math_fwd.hpp:450`：同根双声明 → `ellint_1` ambiguous 4 例。
16. `boost/math/concepts/real_concept.hpp:218`：`inline real_concept fabs(real_concept a)`（Q6 的 ADL 候选）；`boost/math/tools/config.hpp:508-533` 的 `BOOST_MATH_STD_USING_CORE` 含 `using std::fabs;`。
17. `boost/math/tools/roots.hpp:380`：`using std::fabs;` 后 `fabs(...)`。
18. `boost/math/special_functions/detail/hypergeometric_1F1_recurrence.hpp:305`：`T ak = modf(a, &integer_part);`（`std::modf` 第二参是 `double*`，`long long*` 不匹配 — 待定性）。
19. `boost/parser/parser.hpp` + `boost::parser::string("str")`：ftlc ICE signal 11（Q1，0.5.8/0.5.9/0.5.10 同）。
20. `boost/static_string/static_string.hpp:6791` redefinition of member template 'replace'；`:6729` `template<typename ForwardIterator> replace(...)` 与 `:6790` `template<typename InputIterator> replace(...)`。
21. `boost/config/requires_threads.hpp:47` `#error "Compiler threading support is not turned on"`（thread 宏 182 例，归 #2184）。

## L2｜cppreference 条目（10 条）
1. `cpp/language/function_template`（等价声明）
2. `cpp/language/adl`
3. `cpp/language/member_template`
4. `cpp/language/conflicting_declarations`
5. `cpp/language/overload_resolution`
6. `cpp/language/template_parameters`
7. `cpp/language/partial_specialization`
8. `cpp/language/using_declaration`
9. `cpp/utility/functional/function`
10. `cpp/language/class_template_argument_deduction`

## L3｜今日 bug 判定（三层判据，全部本机实测）
1. 【可发 Q1】Boost.Parser `string("str")` → ftlc ICE signal 11（退出码 4）；0.5.8/0.5.9/0.5.10 均崩，gcc 16.2.0 / clang 23.1.8 rc=0；2 行复现；godbolt https://godbolt.org/z/rYEqq8vhb。
2. 【可发 Q3】Boost.Regex `regex_replace(s, r, std::string("x"))` → `regex_format.hpp:924 static_assert` / `930 no member named 'operator()' in 'std::string'`；ftlc 0.5.10 rc=1，gcc rc=0；最小化 10 行（/tmp/d19/rxf.cpp）。
3. 【可发 Q4】alias-template 声明 vs `typename promote<T>::type` 声明被当两个函数模板 → `call to 'f' is ambiguous`；5 行复现；0.5.8/0.5.9/0.5.10 rc=1，gcc/clang rc=0；godbolt https://godbolt.org/z/8eochf8fv；命中 Boost.Math expint/ellint。
4. 【可发 Q5】`store_at` = alias template(decltype) 作返回类型 `typename store_at<J::value>::t&` → `no matching member function for call to 'g(c)'`；11 行复现；0.5.8/0.5.9/0.5.10 rc=1，gcc/clang rc=0；godbolt https://godbolt.org/z/hasc9rso5；命中 Boost.Fusion vector at_impl（spirit 22+ 例）。
5. 【可发 Q6】`using std::fabs;` 下 ADL 找到 `a::b::fabs(T)` 被 std::fabs 抢先（`cannot convert 'fabs(x)' from 'double' to 'a::b::T'`）；4 行复现；0.5.8/0.5.9/0.5.10 rc=1，gcc/clang rc=0；godbolt https://godbolt.org/z/4nobcjxPr；命中 real_concept 7 例 + `cannot convert 'T' to 'double'` 2 例。
6. 【停发】-std 门控 / 版本宏 / 已移除特性：docs/differences.md:34-36 documented by design，永久停发（今日 #2369–#2373 即此类被批量关闭并招致 rysana-os block 1 天至 2027-01-01T14:15Z）。
7. 【非 bug/噪声】threading 宏 182（#2184 known）、4096 嵌套 3（ftlc 限制）、gmp.h 缺 1（环境）、gcc 超时 37（扫描噪声）、cobalt any_io_executor 构造 gcc 亦败。

## 附：方法教训
- GitHub 写入 403 `Blocked` 时不要反复重试（14:24–14:28Z 试 4 次全 403），直接把复现落盘成队列草稿。
- godbolt 短链发起必须用 v2 会话格式（`{"lang":"c++","sessions":[{"id":1,...,"compilers":[{"id":"g162","options":"-std=c++23 -O0"},{"id":"clang2318",...}]}]}` 到 `/api/shortener`），旧 `/api/shortener` 单编译器格式返回 `Missing config parameter`。
- 每最小组件都要三家验证：ftlc + gcc 16.2 + clang 22.1.8（23.1.8 用 godbolt），避免把 gcc permissive 行为当标准。
- 后台扫描必须走 job 通道（bash 超时会把子进程整组杀掉，nohup 也无效），且要逐条 jsonl 落盘支持断点续跑。

## L4｜主线改向后的新面（05:0x CST，2027-01-01）
1. **`--diagnostics-format=json` 实测字段**：`kind`/`severity`/`file`/`line`/`col`/`message`/`notes[]`/`fixits[]` 齐全；fixit 带 `edit/file/line/col/len/text/applies`；warning 带 `flag`；诊断带 `label`（did you mean / expected N args）与 `help`；`--fix` 末行 `{"kind":"fix_summary","text":...}`。
2. **`--fix` 成功率**：语法类 insert `;` 3/3 全部应用成功（aplies:true）；拼写（`s.vale`→`val`）与 `-Wparentheses`（`=`→`==`）的 fixit `applies:false`，`--fix` 不改；`-Wunused-variable` 无 fixit。结论：Agent 靠 `--fix` 只能修语法，拼写要自己改。
3. **`ftlc run`**：传参、返回程序自身 exit code（return 7→7、300→44）、未变跳过（首次 0.01s → 二次 0.00s）、shebang `#!/usr/bin/env -S ftlc run` 可用（第二次 6ms）、缓存目录 `/home/nick/.cache/ftlc/run/<hash>`。
4. **single-binary**：`ftlc -O3 -o hello hello.cpp` → 8832 B `ELF … statically linked`、`ldd` = not a dynamic executable；`ftlc -O0` 0.04s、`-O3` 0.09s vs g++ 16.2 `-O0` 1.12s、`-O3` 1.88s（约 20 倍）；产物静态无依赖、gcc 产物 42KB 动态依赖 libstdc++.so.6。
5. **plugins**：用 0.5.10 源码 `sh plugins/build.sh`（FTLC=0.5.10）成功，产出 30.9 MB 静态 `ftlc-plugins`，`--plugins` 列 8 个（csv/json/layout/re/toml/si/soa/sql），8 个 example 全部跑通（data/sql/re/si/soa/layout 输出逐一实测）。
6. **`ftlc install ts`**：成功安装 `ftl-ts`（22.7MB 静态，sha256 与 checksums.txt 一致 `e8d9807b…`），但本机执行即 `ftl-ts: cannot start a thread: there is a limit on threads or memory`：strace 见先 mmap 11.94 GiB (MAP_NORESERVE) 再 512 MiB MAP_STACK 失败，本机 `ulimit -Hv` 12 GiB 硬上限无法提高；`--threads 1`、`taskset` 无效。属环境限制，不是 ftlc 缺陷。
7. **Agent 小工具（single binary）**：`work/logtool.cpp`（`--top N` / `--level L` / `-h`，读日志、级别计数、ERROR 去重 top N）`ftlc -O3 -o logtool logtool.cpp` 一条命令 0.09 s 产 52864 B 静态二进制；`--top 2 sample.log` 输出 `files=1 lines=5 / ERROR=3 INFO=1 WARN=1 / 2 ERROR disk full / 1 ERROR timeout`、rc=0；`--bogus`→2、缺文件→1、`--help`→0；与 gcc 版输出/退出码逐字节一致。
8. **体感（L2）**：最顺 = 一条命令得静态可执行 + `ftlc run` 增量秒级 + JSON 诊断带 `fix_summary`；最卡 = (a) `ftl-ts` 在本机起不来（需 >12GiB VA）；(b) 拼写类 fixit 不自动应用。Agent 场景（小工具/探针/校验脚本）ftlc 明显省事，需要系统库/预编译库/系统 ABI 时才回 gcc。

## L4 追加（05:40 CST，按 PM 05:20 令）
- **自写 plugin ini**：~230 行 provider，`__import("app.ini")` → `namespace ini_<section>` 的 constexpr 常量（bool/long/hex/double/str/数组）；`ftlc-plugins --plugins` 8→9 个；`app` 输出 `logscan top=2 rate=0.25 verbose=1 level=ERROR / max_bytes=4096 ports=3:80,443,8080 tags=2:b`；4 条诊断（重复 key/混类型数组/空 section/非法数字 12abc）都落在 ini 行列并带 `note: in expansion of provider from plugin ini`；用户侧 `long x = ini_global::name` 报 cannot convert。坑：out.code 一个 piece 必须完整闭合（拆 3 段会拼坏 namespace）。
- **dlopen**：无 `-fdlopen` → `dlopen failed: FTLC loads shared libraries only in a program built with -fdlopen` rc=1；`-fdlopen` → `dlopen libm.so.6 ok` / `cos(0.0)=1.000` rc=0（动态 ELF，libc+libdl）；缺库报系统错误；`-fdlopen -pie` 警告 -pie 无效。**targets**：`-march=x86-64`/`-march=native`/`-pie`(static-pie) 全 rc=0；`-S` 可用；多 target 各是独立二进制（本机仅 x64-linux，未测其他）。
- **第二个工具 todo.cpp**（TODO/FIXME/HACK/XXX → TSV）：`ftlc -O3` 0.06s vs g++ 0.84s（14x），37184B 静态 vs 22648B 动态；TSV 与 --counts 输出与 gcc 版 diff 为空；`--counts` 实测 `files=2 lines=10 hits=5 / TODO=2 FIXME=1 HACK=1 XXX=1`。

## L4 追加 2（05:50 CST）
- `-fsanitize=undefined`（-O0）：除零 → `runtime error: division by zero` + SIGFPE(136)；有符号溢出 → `signed integer overflow: 2147483647 + 1` 并继续；**越界读 a[argc] 未报**（不查此类的 OOB；OOB 用 `--diff-opt`）。
- `--facts=file`：4.7KB JSON，含 functions[].name/at/ir_before/ir_after/code_bytes/frame_bytes/spill_slots/inlined/calls。
- `--pgo-train='./train.sh {exe}'` 可用（{exe} 占位）；不给 {exe} 警告 "wrote no profile … result is the plain build"。
- `--cache=stats` 报 results/size/hits（`hits 4 of 12 lookups (33.3%)`）；`--cache=clear` 清空。
- `-ferror-limit=5` 截断并印 "5 errors (error limit reached)"。
- `-Wperf` 真触发：`parameter 's' is passed by value … [-Wperf]` + `'a = a + ...' … [-Wstring-concat-loop] help: append in place: 'a += a;' (ftlc --fix)`；`--fix` 真改（1 fix applied，diff 只改那一行）→ 性能 fixit 可 applies:true。
- `json2hdr`（data 插件 JSON→头文件）：构建 0.02s，生成 `kService/kPort/kTimeoutMs/kMaxBody/kBurst/kTags[]`，用户程序 ftlc/g++ 均输出 `metrics-gw:9100 body=65536 tags=2`；坑：`__load` 必须写在 `constexpr T x = __load(...)` 里，独立语句报 "'__load' does not name a type"。

## L4 追加 3（06:00 CST，脚本瓶颈固化）
- Python 300k 行/24.8MB 日志分析 0.78 s → ftlc C++ `-O3` 0.057 s（**13.7×**），输出完全一致（fnv=ff20e84bc325deda）；ftlc 编译 0.08 s，产物 56320B 静态 ELF；写 C++ ~4 min + 对齐输出 ~2 min。
- 边界开销：静态空 binary subprocess 0.330 ms/次 vs gcc 动态 0.863 ms vs /bin/true 1.45 ms；small.log(2000 行) 经 subprocess 3.14 ms。
- 输出对齐坑：Python dict/Counter 按插入序、C++ unordered_map 无序 → 校验和与 top-N tie 必须两边都排序后再算，否则「看起来不一致」。
- 结论：热循环 ≥50ms 才划算；<30ms 的脚本 python 启动就占 22ms，别固化成 subprocess。

## L4 追加 4（06:05 CST，多文件/gdb/剖析面）
- 多文件 `ftlc -g -O0 -o multi main.cpp util.cpp`：6448B 静态 ELF with debug_info；gdb `break util.cpp:1` 命中 `add (a=40, b=2)`，`bt` 跨文件正常（`#1 main () at main.cpp:3`）。
- `--time`：parse+sema 占 50.6%（5.14ms）、optimize+codegen 18.8%（1.91ms），total 10.16ms；`-MD -MF` 写 `main.o: main.cpp`；`-E -dM` 给 `#define __cplusplus 202302L`；`-S` 是 objdump 风格反汇编（不可回汇编）。
- `-ftrapv` 溢出 → runtime error 并 rc=1 停止（UBSan 是继续）；`-fstack-protector-all`/`-fhardened`/`-j 4` 均 rc=0。
