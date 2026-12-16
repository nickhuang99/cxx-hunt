<!-- doc-class: normative -->
# PR129335：mailing list 原帖现状 + 我们比原帖多出的证据 + 候选清单（2026-12-16）

## 一、原帖与 bug 现状（本机 curl 复核，2026-12-16 15:2x CST）

- 743010.html（pipermail gcc-patches 2026-December）：Richard Qin 2026-12-05 22:38 GMT
  `[PATCH] c++: substitute outer template args in inherited_ctad_tweaks [PR129335]`
  正文末尾 "Bootstrapped and regtested on x86_64-pc-linux-gnu, OK for trunk and release branches?"；
  2 files changed, 93 insertions(+), 4 deletions(-)（gcc/cp/pt.cc 17 行 + 测试 class-deduction-inherited11.C 80 行）。
- 744390.html：Richard Qin 2026-12-13 10:21 GMT "Ping."（Linaro CI 的 distribution_param.cc 失败无关，因
  inherited_ctad_tweaks 只在 cxx_dialect >= cxx23 调用）再次 "OK for trunk?"。
- 该 thread 在 thread.html 中恰有 **2 条**（743010、744390），**0 条 maintainer 回复**。
- Bugzilla 129335：Status NEW，reporter Richard Qin，creation 2026-12-05；cc richard.qin.x、webrown.cpp；
  comment 2 rguenth 2026-12-07 "Confirmed on trunk (17.0.0) with -std=c++23: ICE in tsubst at cp/pt.cc:17470
  during inherited CTAD. GCC 13 passes."；milestone 14.5；unassigned。keywords `ice-on-valid-code`、`patch`。

## 二、我们比原帖多出的证据（逐条：是什么 / 怎么做的 / 数字）

| # | 证据 | 做法 | 数字 |
|---|---|---|---|
| 1 | 在**另一版本**（自建 GCC 15.3.0，非 trunk、非 author 环境）独立复现 ICE | `g++ -std=c++23 reporter-vqKhr13Mx.cpp`（未打补丁的 install 树） | rc=1，`internal compiler error: in tsubst, at cp/pt.cc:16714`，完整 backtrace（tsubst → tsubst_template_args → tsubst_function_type），`UNFIXED-ice-proof.txt` |
| 2 | patch 红→绿 + **完整编译→链接→运行**报者例子 | 15.3.0 源树打 upstream patch（`patch -p1` 4 hunk 全中）重编 cc1plus；`g++ -B<build>/gcc` 编+链接+运行 | 未修 rc=1 ICE → 修好 rc=0 无诊断；链接 rc=0，运行 rc=0（`VERIFICATION-TRANSCRIPT.txt`、`verify-129335.sh`） |
| 3 | **DejaGnu 全目录 cpp23** 回归数字（原帖只说 "Bootstrapped and regtested"，没给数字） | `make check-c++ RUNTESTFLAGS="dg.exp=cpp23/*"` | **4766 PASS / 113 XFAIL / 16 UNSUPPORTED / 0 FAIL / 0 XPASS**（覆盖 g++.dg/cpp23 全 245 个官方测试源；`dejagnu-cpp23-patched-summary.txt`） |
| 4 | **245 个官方 cpp23 测试逐文件 未修 vs 修好 rc 对比** | 每个测试按 dg-options 的 `-std=` 用两版 cc1plus `-fsyntax-only` 逐一跑 | **245/245 same，0 不同**（`cpp23-245-tests-compare.tsv`）；并做阳性对照：同一对 cc1plus 对报者例子得 rc=4 vs 0，证明能测出真差异 |
| 5 | `class-deduction*` 家族单独回归 | `RUNTESTFLAGS="dg.exp=class-deduction*"` | 882 PASS / 4 XFAIL / 2 UNSUPPORTED / 0 FAIL |
| 6 | 版本边界独立测 | 未修 11.4/14.4/15.3/16.2 | 11.4 rc=1（无 ICE）、14.4/15.3/16.2 ICE → 与 reporter "13.4 OK / 14.1+ fail" 一致 |
| 7 | **完整的 `make bootstrap` + `make check-c++-all`**（contribute.html 对 C++ 前端硬要求） | 干净 15.3.0 tarball + **只打这个 patch**（不含本地 aggr_printing_guard），全新 build 目录，`make -j4` + `make -C gcc check-c++-all`（`--stds=98,11,14,17,20,23,impcx`） | **进行中**（12-16 11:45 起 unit `gopi-gcc153-checkcxxall`）：bootstrap **stage3 + Comparing stages 2 and 3 → Comparison successful**（14:13 完成）；check-c++-all 14:33 起跑，**数字待出**（runtest 运行中） |

一句话诚实评估：
- 第 1/2/7(进行中) 只是「同意报告者 + 另一版本验证」——按操作员口径（第一个人发现才叫发现），单说"我也确认了"价值低。
- **真正的增量是 3/4/5 的回归数字 + 7 的完整 check-c++-all**：作者只写了 "Bootstrapped and regtested" 没给数字；
  若我们给出 `check-c++-all` 全档真实 PASS/FAIL 数字，这是 maintainer 审 patch 会看的新信息。
- 因此建议：**等 check-c++-all 出真实数字后再决定是否回帖**；如数字干净，回帖就一句话 + 回归数字（GCC 15.3.0 自建，
  x86_64-pc-linux-gnu，bootstrap 成功 + check-c++-all 结果），不用 DCO/署名（仅验证报告，不是 patch 章节）。
  若数字不干净或没跑完，**建议不回**（只说"我也复现了"确实无增量）。

## 三、候选新发现（供操作员挑，来自 12-17 扫描；本机 12-16 复核）

### 候选 A（强）：clang 22/23 `constexpr auto [x] = s;` 在 `-c` 代码生成断言崩溃（P2686R5 partial）
- 本机 12-16 复核（clang 23.1.7 assertions 构建）：
  `struct S{int a;}; constexpr S s{1}; constexpr auto [x] = s; int main(){ return x; }`
  `clang++ -std=c++26 -c` → **rc=134**，`CGExpr.cpp:3715 EmitDeclRefLValue ... "Should not use decl without marking it used!"`
  `-fsyntax-only` rc=0（接受）；clang 22.1.8 同断言 rc=1；clang 13–21 rc=1（拒绝该构造）；GCC 11/14/15/16 rc=0 且实跑 `return x` 得 rc=1。
- 查重：断言文本在 llvm/llvm-project 有 19 条命中；唯一 open 的 **#52954**（2022）同断言但触发不同（它自己 dump 是
  `-Ofast -std=c++2b` 的 main-129347 程序）；**structured binding + constexpr 触发未见 issue**；P2686R5 partial 是 PR #160337，
  issue #214006 仍 open。
- 价值：crash（assertions 构建）+ codegen 崩溃前已接受；但注意 assertions 构建的 abort 在 release 构建里是什么表现未测
  （12-15 已删官方二进制，无 release 23 可测）。是三个候选里最像真 bug 的一个。

### 候选 B（弱，已降级）：GCC P3424R2 「官方说 17 但 16.2 接受」
- 12-17 报告把它列为「GCC 声称未支持却接受」候选；本机 12-16 现查 **Bugzilla 125833 = RESOLVED FIXED**
  （Jakub 2026-07-17 实现，commit 57ecb9897，comment "Implemented for 17.1"）；
  gcc17-build 的 xg++（master 17.0.0）`-std=c++29`（即 -std=c++2d 亦 1，c++29 认）→ **rc=1 正确报错**；
  `c++23`/`c++26` 下 14.4/15.3/16.2/17 全 rc=0 接受。
- 判定：**不是 bug**——C++29 新规则，未实现的旧版本接受该代码是正常行为；「官方 status 17」与「17 实现、16.2 未实现」
  一致。候选 B 建议**弃**，并在 12-17 文档注明。

### 候选 C：无正式候选（12-17 其他 13 特征无分歧、clang 14 个 No 特征均按 No 行为）
### 已有在册提交：LLVM #139387 / #123414；GCC #102624 / #128612；129335 见上（作者线程，无 maintainer 回复）。
