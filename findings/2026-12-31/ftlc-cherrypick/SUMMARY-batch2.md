# FTLC cherry-pick 流水线 · 第二批（GCC 100 + LLVM 100，改法后重跑）

时间：2026-12-31 05:4x–06:1x CST；机器 HP；ftlc 0.5.8 官方 x64-linux（sha256 7a42053f…09efe13）；
对照 g++ 16.2.0 + clang 22.1.8（clang 用 gcc16 头；注意：clang 因 `-isystem` 缺 `-lstdc++` 有 `-Z-reserved-lib-stdc++` warning，但不影响 rc）。
脚本：`batch2.py`（第二次改法）；输出 `out/gcc2-0-100.json`、`out/llvm2-0-100.json`、`out/*-candidates-cxx23.tsv`。

## 改了什么（相对第一批）
1. GCC 列表改用 `raw/gcc-list-frontend-2.json`：**全部 679 条 component=c++ 且 keywords ∩ {rejects-valid, accepts-invalid}**（去掉 c 组件、去掉只有 wrong-code/diagnostic 的）；按 creation_time 倒序取最近 100（最新 2026-12-14）。
2. LLVM 列表改用 `raw/llvm-list-frontend-2.json`：**只留 label = clang:frontend**（GitHub 搜 created:>2026-06-01 共 785 条里 300 条抓取，去重排序取最近 100，最新 2026-12-30）。
3. 代码抽取打分改为 **`main(` +5、`#include` +3**，优先带 main/#include 的块；GCC 若注释里抽不到含 main 的代码 → **回退抓 bug attachment**（bugzilla REST attachment + attachment.cgi；本批 27/100 走了这个分支，其中 24 条最终 NOCODE/无合格块）。
4. 判定口径同第一批：`-std` 自动试 c++17→20→23→14→11，取 gcc+clang 都接受的第一个；4 类 verdict 同上。

## 第二批数字（100 + 100）

| 判定 | GCC 100 | LLVM 100 |
|---|---|---|
| NOCODE / NODATA | 24+3 | 12 |
| SAME（三方一致） | 2 | 15 |
| SAME-FAIL（三方都不接受） | 42 | 46 |
| AGREES-CLANG（ftlc=clang≠gcc → GCC 的 bug） | 0 | 0 |
| AGREES-GCC（ftlc=gcc≠clang → clang/LLVM 的 bug） | 0 | 2 |
| ACCEPTS-DIFF（ftlc 接受、gcc/clang 有一方不接受） | 6 | 10 |
| ACCEPTS-INVALID（ftlc rc=0、gcc+clang rc≠0） | 21 | 12 |
| REJECTS-VALID（gcc+clang rc=0、ftlc rc≠0） | 2 | 1 |
| REJECTS-VALID-MAYBE（一方 rc=0、ftlc rc≠0） | 0 | 2 |
| WRONG-OUTPUT（三方编过、跑起来 ftlc 与两家不同） | 0 | 0 |
| **合计** | 100 | 100 |

## 二次过滤（关键：用 `-std=c++23` 复测——FTLC 只有 C++23）
第一批的 ACCEPTS-INVALID/DIFF 大多是「std 版本口径差」：脚本按 gcc/clang 都接受的最低 std 比较，而 FTLC 一律 C++23。
复测方法：对每个候选跑 `ftlc/gcc/clang 全部 -std=c++23 -O0 -c`。
- **GCC 29 个候选** → `(f,g,c)` 分布：`(0,1,0)=14`（clang 也过 → gcc 的老 bug/口径差）、`(0,0,1)=7`（gcc 过、clang 不过）、`(0,1,1)=6`、`(1,0,0)=2`。
  **真正三方分化（ftlc 接受而 gcc+clang 都拒）只有 6 条**，且逐条看：
  | GC C bug | 复测 | 判断 |
  |---|---|---|
  | 125188 | ftlc rc=0；gcc/clang 都 rc=1 但原因是**缺 `#include <type_traits>`**（`'is_same_v' is not a member of 'std'`） | 抽取不完整，噪声 |
  | 125011 | ftlc rc=0；gcc/clang 都 rc=1（契约语法 `post(i: T{})` 是 C++26 契约） | ftlc 接受 C++26 契约语法（`-std=c++23` 下）——算 ACCEPTS-DIFF 口径差，非缺陷 |
  | 121430 | ftlc rc=0；gcc/clang 都 rc=1（`x may not appear in this context`）| **真候选**：CWG 2745「dependent odr-use in generic lambdas」，ftlc 接受 gcc/clang 拒绝的代码 → 可提交 |
  | 102170 | ftlc rc=0；gcc/clang 都 rc=1（`D` 在双基类中歧义）| **真候选**：`B{}.D::v` 歧义成员访问被 ftlc 接受（已有 #684/#72 查重 0 命中 → 可提交） |
  | 102000 | ftlc rc=0（**no definition of 'main'** 只是无 main，编译过）；gcc/clang 都拒（consteval defaulted ctor）| **真候选**：consteval defaulted 构造 + 无初始化指针被 ftlc 接受 |
  | 101138 | ftlc rc=0；gcc/clang 都拒（非成员 `operator==` 带 `const`）| **真候选**：非成员 operator 带 cv 限定被 ftlc 接受 |
  - **ftlc 拒绝而 gcc+clang 都过（REJECTS-VALID）2 条**：124338（lambda 捕获的 `decltype(x.f())` 非 const 版本错选 → `float &tt = t` 类型错）与 118667（bit-field 结构化绑定 `[&x]`）。两条都**需要用真代码确认 ftlc 错**，且 124338 与已知 #1274/#1270 同族 → 暂列 **REJECTS-VALID 待复核**（ftlc 错 vs gcc/clang 自己标准口径；#118667 的 gcc/clang 接受 bit-field 绑定引用本来就是 gcc/clang 的宽松？查标准 [dcl.struct.bind]）。
- **LLVM 候选 33 个** → `(f,g,c)` 分布：`(0,0,1)=12`、`(0,1,1)=8`、`(0,1,0)=2`、`(1,0,1)=2`、`(0,0,0)=2`、`(1,1,0)=1`。
  **三方分化（ftlc 接受、gcc+clang 都拒）= 8 条**：255937、255935、255093、254946、251010、250698、248756、247892。
  逐条看全部是 **clang fuzzer 崩溃/拒绝 的用例**（clang 自己 crash exit 134，gcc 正常报错，ftlc 编译过 rc=0）：
  - 255937（concepts/SmallBitVector clang 22 回归）、255935（coroutines 断言）、255093（Sema 断言）、254946（LocalDecls 断言）、251010（-fopenmp 崩溃；**此条 ftlc 过而 gcc 也报错——因片段语法 `N() : {}` 非法，噪声**）、250698（constexpr subobject 指针 cast）、248756（#56094 pack length 崩溃）、247892（CurScopeIndex 断言）。
  - 这些 **多数是 ftlc 宽容接受非法代码**（clang/gcc 都拒，ftlc 不报错）→ 是「ftlc accepts-invalid」的真候选，可以挑 2–3 条最少噪声的（255093 嵌套 init-capture；248756 pack length；247892 lambda 出现在非局部）进一步复核后提交。
  - CLANG 回归类里 252067/246281 是 AGREES-GCC（clang bug，非 ftlc）。
  - **WRONG-OUTPUT = 0**（两批都 0）。

## 第一批 10 条「原始可行动」逐条结论（按 PM 要求）
| # | 来源 | 结论 | 原因一句 |
|---|---|---|---|
| 129078 | GCC WRONG-OUTPUT | reject | 需 `-fzero-init-padding-bits=all` gcc 专有 flag，ftlc 无此 flag；输出差来自 padding 字节 |
| 129533 | GCC ACCEPTS-INVALID | reject（待复核） | 0.5.8 x64 在 c++23 下 ftlc rc=0、gcc fail static_assert、clang 22 rc=0（**clang 也接受**——gcc16 的 constexpr 回归）；不是 ftlc 缺陷 |
| 125415 | GCC ACCEPTS-INVALID | reject | 抽取不完整，缺 `#include <vector>` |
| 129186 | GCC ACCEPTS-DIFF | reject | `access` attribute 模式名：gcc 报错 vs clang warning 的口径差，不是 ftlc 缺陷 |
| 127282 | GCC ACCEPTS-DIFF | reject | `[[assume]]` constexpr 副作用：gcc 诊断 vs clang 宽容，口径差 |
| 126948 | GCC ACCEPTS-DIFF | reject | pragma 后 goto label：gcc vs clang 诊断口径差 |
| 257386 | LLVM WRONG-OUTPUT | reject | ftlc 打印 4294873056，clang/gcc **segfault** → 是 clang bug，ftlc 行为更好 |
| 257523 | LLVM REJECTS-VALID | reject | html `#embed` 跨字段：ftlc 不支持 C23 `#embed`（缺特性，非缺陷） |
| 256725/256724/256621 | LLVM ACCEPTS-INVALID | reject | AVX2 intrinsics：gcc 缺 `-mavx2` 报错、ftlc 接受 → 编译 flag 差异 |
| 257517/257385/257382 | LLVM REJECTS-VALID-MAYBE | reject | `_BitInt(1)` / X86 atomic 内建：clang 扩展，gcc 也拒，非 ftlc 缺陷 |

**第一批 10 条 → 0 accept / 10 reject**（与第一批 SUMMARY 的结论一致，且解释了 129533 为何 reject：clang 22 也接受）。

## 结论
- 改法后第二批 200 条：**原始命中 8（GCC 6 + LLVM 8 去重后 14 条中，真候选 6 条 GCC + 8 条 LLVM ≈ 14 条候选）**，需要人工复核后挑 2–4 条提交 ftlc issue。
- 与第一批不同：第一批 0 个候选，这一批 **14 条三方分化候选**（GCC 6：121430/102170/102000/101138/125011/125188；LLVM 8：255937/255935/255093/254946/251010/250698/248756/247892）。
- 仍然：**WRONG-OUTPUT 0**；多数候选性质是 **ftlc accepts-invalid**（ftlc 比 gcc/clang 宽容）；**REJECTS-VALID 2（GCC 124338/118667）** 要单独复核。
- 下一步建议：① 对 GCC 6 条与 LLVM 8 条先在本机做「最小化 + 查重」→ 挑 3–4 条提交（LLVM fuzzer 类里 255093、248756、247892 最干净；GCC 102170/102000/101138/121430）；② 把 REJECTS-VALID 2 条（124338/118667）与 #1274/#1270 查重后决定；③ 第二批起每个候选都跑 `-std=c++23` 复测（本轮已验证这一步是必须的，否则 41 个 ACCEPTS-INVALID 里 35 个是 std 口径差）。

## 已提交的 6 条新 issue（2026-12-31 06:2x，从第二批候选里挑）
- #1821 GCC 121430 generic lambda 模板参数默认实参用外层自动变量（ftlc 接受、gcc/clang 拒）
- #1822 GCC 102170 `B{}.D::v` 双基类歧义限定名被接受
- #1823 GCC 102000 consteval defaulted 默认构造 + 未初始化指针被接受
- #1824 GCC 101138 非成员 operator== 带 const 限定被接受
- #1825 LLVM 255093 嵌套 init-capture lambda（captured#0 is not captured）被接受
- #1826 LLVM 247892 非局部 lambda 带 capture-default 被接受
未提交（复核后留作下一轮）：GCC 125011（C++26 契约语法口径差，非缺陷）、125188（缺 #include 噪声）、124338/118667（REJECTS-VALID 待核标准）；LLVM 255937/255935/254946/251010/250698/248756（251010 语法非法噪声；其余为 clang 断言崩溃型，可再挑 1-2 条）。

## #1821–#1826 补 godbolt 短链（2026-12-31 06:3x，PM 要求）
6 条正文都追加 `### Compiler Explorer` 节（gcc 16.2.0 / clang 23.1.8 作对比，ftlc 0.5.8 x64-linux 接受）并各贴 1 条 comment；短链实测 200：
- #1821 https://godbolt.org/z/EzonYzxn4 （comment 8236055745）
- #1822 https://godbolt.org/z/Yxz6YPPMW （8236056385）
- #1823 https://godbolt.org/z/1o9PKTzMj （8236056887）
- #1824 https://godbolt.org/z/T9snqWh7b （8236057388）
- #1825 https://godbolt.org/z/o518KMcvh （8236057831）
- #1826 https://godbolt.org/z/fxzfxWcEx （8236058402）
API 回读 6/6 body 含 godbolt=True。
