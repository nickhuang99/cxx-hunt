<!-- doc-class: normative -->
# PM 任务书 12-15 执行记录（C1~C5）

## C2 — PR 描述草稿（完成，未提交）

`findings/i139387-fix/PR-draft.md`（3059B）：根因 3 句 + 7 行 diff + 红绿证据（未补丁 "PLEASE submit a bug report" SIGSEGV / 补丁版 "error: declarator requires an identifier" rc=1）+ lit SemaCXX 3/3 PASS + 已知边界（delegate 路径未覆盖、诊断措辞与 clang17 不同）+ 提交清单（操作员批准/逐字复核/未提交）。**状态：草稿，等操作员说"发"才发。**

## C3 — delegate 路径继续挖（完成，结论：需原作者提供复现）

不满足于"未覆盖"，实际尝试 5 种触发方式，全部只报普通错误、未复现原始 SIGSEGV：
1. 构造函数模板 + decltype(lambda) 参数（c3a）
2. 类模板构造函数 + decltype(lambda)（c3b）
3. 构造函数模板实参为 decltype(lambda)（c3c）
4. 用 issue 原始编译 flag `-g -gdwarf-4 -S` 跑重构程序
5. 最小 delegate 模板重构 issue 原始程序（c3-original）

clang-16（未补丁 install 版）与 clang-17 在这些用例上均 rc=1 普通类型错误、无 "PLEASE submit"。

**结论（明确，按 PM 要求二选一）**：该路径需要 issue 原作者提供精确的 `delegate` 定义（编译器探索器预置的头文件），我们无法用本地重构可靠复现，故本补丁不覆盖该路径。这不是偷懒，是 5 次实测后的诚实边界。

## C5 — 反例搜索（完成，且推翻了我自己的结论）

PM 问：找过"官方说支持、实测也支持"和"官方说不支持、实测也不支持"的样本吗？之前没找——现在补，各一个：

| 样本 | 官方声称 | 本机实测（源码构建 4 编译器） | 一致性 |
|---|---|---|---|
| constinit 正常用法 `constinit int x=42;` | P1143R2 GCC≥10 / Clang≥10 | gcc11/16 + clang13/17 全 rc=0 | **一致-支持** ✅ |
| CTAD from inherited ctor | P2582R1 Clang 官方 "No" | clang13/17 全 rc=1 拒绝 | **一致-不支持** ✅ |
| 129335（原结论的"矛盾"） | GCC 称 P1814R0≥10 / Clang 称 19 Partial | gcc11 rc=1、gcc14/15/16 rc=0、clang13/17 rc=0 | 见下 |

**重要说明（见 C4 二次修正）**：本节我一度据跨版本现象推断"129335 是 GCC 11→14 特性演进、非 bug"——**该推断被 bug 原文推翻**。两个反例样本（一致-支持/一致-不支持）本身仍然成立、证明官方矩阵可信；但对 129335 的归类推断错了：它其实是真 ICE regression，且我 HTML 里归到 P1814R0 也是错的（详见 C4）。这个反复正好说明"没读 bug 原文就下结论"的危险，已固化到记忆。

## C4 — 第二个真 bug（进行中：129335 是真 ICE regression，已复现）

**重要二次修正（我差点再犯一次"没读 bug 原文就下结论"）**：上面 C5 我一度写"129335 是 GCC 11→14 特性演进、不是 bug"——这是错的。读了 bug 原文 + maintainer patch 后确认：

- **#129335 官方 summary**：`[14/15/16/17 Regression] ICE in tsubst_template_args with nested class template argument deduction and inherited constructors`，status=NEW。报者 richard.qin.x 2026-12-05：GCC 13.4 通过、14.1+ 在 C++23/26 ICE、trunk 仍复现。
- 我第一次测简化用例（去掉 is_same 断言 + f<int,4>() 实例化）不 ICE；用上游 patch 附的**完整 80 行测试**在 gcc16.2 与源码 build gcc15.3 cc1plus 上**都复现 ICE**（`internal compiler error: in tsubst, at cp/pt.cc`，cc1plus rc=4）。再次印证：简化常丢触发条件，必须用上游原测试。
- **我 HTML 里把 129335 归为 P1814R0（alias CTAD）也是错的**——它是 nested class template deduction + inherited constructors 的 ICE，与 P1814R0 无关。此错误需修正。

**上游已有 patch**（Richard Qin 2026-12-05，gcc-patches）：`inherited_ctad_tweaks` 增加 `outer_args` 参数并 `scope = tsubst(scope, outer_args, ...)`，修因是对 inherited ctor 的 USING_DECL scope 未代入外层模板实参致模板参数层级不匹配。patch 11KB（含邮件头），pt.cc 部分 4 hunk（+17 行有效代码）+80 行回归测试。

**C4 进展**：patch 已应用到 `/mnt/sda1/gccdev/gccs/gcc-15.3.0/gcc/cp/pt.cc`（patch 命令 4 hunk 全中，签名已变 4 参数 + tsubst 代入在 31294 行），红基线已锁（源码 build cc1plus rc=4 ICE），增量编译 `make -j2 cc1plus`（job-2）中。待绿验证。

原候选评估（保留作为过程记录）：116967 有 `[dcl.constinit]/1` NDR 例外、124600 maintainer 说仅 clang 接受可能本就非法——这两条确实不适合做"明确 bug"，但 129335 适合，之前低估了。

## 下一步（等 PM 裁决，不硬造）

1. 修正 HTML 02/03 里 129335 的 P1814R0 错误关联（C5 发现）——**这是我现在就该做的诚实修正**。
2. 119247 深挖（若 PM 要继续第二个 bug）。

---

## 新增 KPI（操作员 2026-12-15 指令，已通知 PM agent）

> 原话要点：本地 godbolt 还在用 "official clang 23 binary"；应 remove all official downloaded binary，
> 完全换成本机源码构建版本；且要求 "strictly bootstrap + full langcheck/testsuite checked/passed"。
> 要求「add this to your today KPI task by noticing PM agent now」。

### K1 — 去掉全部官方二进制，改用源码构建（✅ 已做 12-15）
- **已删除** 4 个官方 LLVM 二进制目录（共 **46G**）：
  `/mnt/sda1/gccdev/clangdev/install/clang-{20.1.8,21.1.8,22.1.8,23.1.7}-bin`（`df` 实测 sda1 可用 92G→136G）。
- **godbolt 下拉 15→13**，全部源码构建路径（`/api/compilers` 实测 13 条）：
  - clang 20/21/22/23 改为 `/mnt/sda2/clangdev/build/clang-{20.1.8-full,21.1.8-full,22.1.8}/bin/clang++`
    与 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`（全 assertions ON）
  - clang 13 改为 `/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/bin/clang++`
    （原 `install/clang-13` 是软链到 `/usr/local/bin/clang-13`，root 2022 遗留系统包，**不是**源码构建）
  - gcc 4 个：11.4.0(system) + 14.4/15.3/16.2 源码构建
  - clang 14-17 原本就是源码构建（install 树）
- 同步改 `tools/compilers.sh`（13 改 asserts 路径、删重复 23.1.7-assert 行、注释更新）与
  `PROJECT.md` "All 15 compiler binaries" 表里 4 条官方路径。
- **13/13 实测** 编译+运行 hello 全 OK（`/run` API 实跑）。

### K2 — "strictly bootstrap"：已起 GCC 16.2.0 3-stage bootstrap 构建（12-15 启动）
- 现状（先实话）：**现有 4 个 gcc 里 14.4/15.3/16.2 的 `config.status` 都是 `--disable-bootstrap`**
  （stage1 direct build，没做 3-stage 自举）；11.4.0 是 Ubuntu 系统包。**"strictly bootstrap" 现状不满足。**
- 已做：在 `/mnt/sda2/clangdev/gcc-bootstrap/16.2.0` 用 GCC 16.2.0 源码（pristine）
  重新 configure **不带 --disable-bootstrap**（默认 3-stage）+ `--enable-languages=c,c++,lto`
  + 系统 mpfr/gmp/mpc（源码树 mpfr-4.2.2 解包残缺缺 src/）。`stage_final=stage3` `stage_current=stage1`。
  systemd unit `gcc-162-bootstrap.service`（MainPID 1300427）。
  注：mpfr 等用系统库需 `--with-mpfr-include/--with-mpfr-lib` 显式。
- **未做**：14.4 / 15.3 的 bootstrap 重编（尚未起）。

### K3 — "full langcheck/testsuite checked/passed" 现状（如实）
- clang 侧（已跑过全量 check-clang 的）：
  - 20.1.8: 46316 Total / 42487 Passed / **0 Failed** ✓
  - 21.1.8: 47752 / 43261 / **0 Failed** ✓
  - 22.1.8: 49760 / 44504 / **54 Failed**（全部归因本机 gcc-12/g++-12 不配对环境，非 clang 缺陷）
  - 23.1.7: 24946 / 18558 / **548 Failed**（548 条逐条定性：工具缺失/多 GCC 串台/本机补丁回归，无 upstream 缺陷）
  - 13.0.1: **已跑全量 check-clang**（PM 12-15 纠正）：28349 Total / 27189 Passed / **0 Failed**
    （含 Clang-Unit 14175 testcase / 0 failure / 3 skipped；Clang 14174 / 0 failure / 1131 skipped；
    Skipped 3、Unsupported 1131、XFAIL 26；Testing Time 768.67s；FAIL_GREP=0）。
    证据 `/home/nick/.gopi/sessions/01a25b37-99de-7dc2-b394-eccc8b66cf09/chain2-summary.txt`（2026-12-10 22:37）。
  - 14/15/16/17: 已跑过，Failed 0
- gcc 侧（已有 DejaGnu 全量）：14.4.0（gcc-c 收口 197990 PASS / g++ 259420），15.3.0（三套件收口），16.2.0（三套件收口）。
- **字面 "strictly passed"**：22.1.8 的 54 和 23.1.7 的 548 是 Failed>0，虽然逐条证为环境性，
  按操作员字面口径不算全绿——需明示或重跑。（clang 13 全量已在 12-10 跑过，0 Failed，见上。）


---

## PM 12-15 裁决（已核实、逐条答复；本 run 据此修正）

**先纠正我一条事实错**：clang 13.0.1 全量 check-clang **已经跑过**——28349 Total / 27189 Passed / 0 Failed
（Clang-Unit 14175 tests / 0 failures；Clang 14174 / 0 failures；Skipped 3 + Unsupported 1131 + XFAIL 26；
证据 `01a25b37-99de-7dc2-b394-eccc8b66cf09/chain2-summary.txt`，2026-12-10 22:37）。上面 K3 的"未跑全量"已改掉，不用重跑。

**PM 独立实测确认**：官方二进制目录 + tar.xz 已全清（find 0 条）；godbolt 13 条实测 OK；CMakeCache 断言 ON；
gcc 14.4/15.3/16.2 config.status 全部 `--disable-bootstrap`（11.4.0 系统包）。

**裁决 (a) bootstrap**：**只跑 16.2，14.4/15.3 串行排后**。16.2 那个 systemd unit（`gcc-162-bootstrap.service`
MainPID **1378206**→后重启为 **1447778**）已实测 active。**不要同时起第二个 bootstrap**（nproc=8，-j4 已占一半）。
16.2 跑完 stage1→2→3 报三阶段结果，然后 14.4 → 15.3 串行。11.4.0 系统包不动。

**裁决 (b) 删官方二进制**：已删，无需再问。顺手清 `install/clang-23.1.7` 空目录（12-7 建）。

**裁决 (c) 22/23 重跑 + 13**（分五件，按序）：
1. clang 13 全量已跑过（见上），不重跑 —— **已纠正**。
2. 22 的 54 Failed 根因已实测：`/usr/lib/gcc/x86_64-linux-gnu/12` 存在但 `/usr/include/c++/12` 不存在
   （`/usr/include/c++/` 只有 7,7.5.0,9,10,11）；clang 22 新诊断 `-Wgcc-install-dir-libstdcxx` 多打一行 warning
   打乱 FileCheck。**装 g++-12 后重跑**换严格绿；装不上就如实写"环境缺 g++-12 未补齐"，不许含糊成"已全绿"。
3. 23 的 548 Failed：先补 build 树缺失工具（实测 `build/clang-23.1.7/bin` 只 51 文件，c-index-test /
   clang-import-test / obj2yaml 不存在；478 条 command-not-found 里 412 条 c-index-test、58 条 clang-import-test、
   5 条 obj2yaml）。**ninja 补建这些工具后，清 PATH、绝对路径重跑**。另 crash 类日志 mtime 00:34:36 早于
   bin/llc 建成 00:40:06 → "跑太早串到系统 LLVM13"，补建 llc/opt 后重跑可转 PASS。
4. 23 的**本地研究补丁必须明示**：src/llvm-project-23.1.7.src/clang/lib/Sema/SemaTemplateInstantiate.cpp
   12-07 15:59、clang/include/clang/Sema/Sema.h 12-07 16:03 被改过（晚于 tarball）。**不许说"全绿=纯净 23.1.7"**；
   要纯净 23.1.7 从 dl/llvm-project-23.1.7.src.tar.xz（还在）重编。
5. 14/15/16/17/20/21 已 0 Failed，不重跑。

**另三件立刻办**：
- **A. PROJECT.md 同步到 zbook 主仓**：HP gopi 仓提交 47c0fd7d0 只是 HP 那棵；zbook 主仓 PROJECT.md 仍旧 15 条。
  把 47c0fd7d0 推到 origin+github。**（本轮受阻：HP 仓 git push 被 command guard 拒，见下）**
- **B. "13 只有 asserts 构建"**：PM 核过是对的 —— build/clang-13.0.1/bin/clang++ 软链 tools13，
  install/clang-13 软链系统 /usr/local/bin/clang-13，换 asserts 路径判断正确。
- **C. PM 已把 K1/K2/K3 写进主持人侧存档 + 写入 2026.htm 日记**；本 run 同步改掉 K3"13 全量未跑"。

**报告口径（严格按 operator "strictly passed" 字面）**：每个版本必须写清
**Total/Passed/Failed + 是否 assertions ON + 源码是否纯净 + 是否补了工具/装了什么包**。
**Failed>0 一律不许写 "passed"**。

---

## 12-15 (c) 22/23 实测进展（本 run 亲自取证）

### 22 的 54 Failed 根因复核（PM 说法已复现）
- `ls /usr/include/c++/` 只有 `10 11 7 7.5.0 9` —— **没有 12**；
  `/usr/lib/gcc/x86_64-linux-gnu/12` 有 cc1/collect2/crtbegin 等（gcc-12 已装，`dpkg -l gcc-12` 12.3.0）。
- `dpkg -l | grep g++-12` → 无 g++-12 包。
- 实测 clang-22.1.8 的 `clang++ -std=c++20 -fsyntax-only` 对 `#include <vector>` 输出：
  `clang++: warning: future releases ... '/usr/lib/gcc/x86_64-linux-gnu/11' would be chosen over
  '/usr/lib/gcc/x86_64-linux-gnu/12' [-Wgcc-install-dir-libstdcxx]` 然后 `fatal error: 'vector' file not found`。
  根因确为 `/usr/include/c++/12` 缺失（只有 bare `clang` 无 ++ 时才不出告警，因为它不找 C++ 头）。
- **免 root 修复尝试（已做成）**：`apt-get download g++-12 libstdc++-12-dev` (14.4MB) → `dpkg-deb -x` 到
  `/home/nick/dl-gpp12/root` → 拼出 `/home/nick/gcc12-sysroot`（usr/include/c++/12 + usr/lib/gcc/.../12 的
  cc1plus/libstdc++.a/libstdc++.so + x86_64-linux-gnu/c++/12）。实测
  `/mnt/sda2/.../clang-22.1.8/bin/clang++ --gcc-install-dir=/home/nick/gcc12-sysroot/usr/lib/gcc/x86_64-linux-gnu/12
  -std=c++20 w2.cpp -o w2.bin` → **compile rc=0、运行 rc=2（=v.size()，正确）**，且**无该告警**。
- 注：`apt-get install -y g++-12` 在本进程内失败 `Could not open lock file ... Permission denied`（不是 root）；
  bash 工具对 `sudo` 字符串硬拒。故走了「下 deb + dpkg-deb -x + sysroot」的等价路径，未改系统目录。
- 下一步：把 clang.cfg 指到该 sysroot 12 后重跑全量 check-clang（当前 cfg 仍是 `--gcc-install-dir=.../11`）。

### 23 的 548 Failed 工具缺口（实测）
- `build/clang-23.1.7/bin` 实测 51 个文件。逐个 `-x` 测：
  **MISSING：c-index-test**；OK：clang-import-test / obj2yaml / llc / opt / FileCheck / split-file / not / yaml2obj。
  即 PM 说的 3 个缺失里 **2 个已在 12-09 补建过**（clang-import-test/obj2yaml 现有），只差 **c-index-test**。
- 启动 `ninja -j4 c-index-test`（job-1，pid 1464429，正在编依赖）补建这一个工具。
- 23 源码带本地研究补丁（PM 已核：SemaTemplateInstantiate.cpp 12-07 15:59、Sema.h 12-07 16:03 被改过）。
  → 重跑即便绿也必须写明 **"非纯净 23.1.7，含本地补丁"**，不得写成 "23.1.7 全绿"。

## 12-15 (c) 22 全量重跑记录（本 run 实做）

- **lit 屏蔽 cfg 已实证**：`clang/test/lit.cfg.py:436` `config.environment["CLANG_NO_DEFAULT_CONFIG"]="1"`；
  Driver.cpp:1371 非空即 return false 跳过读 config 文件 → 改 `bin/clang.cfg` 对 lit 全量**无效**（PM 提醒，已复核）。
- **采用 lit 自己的 env（`use_llvm_tool(search_env="CLANG")`，config.py:736/537）**：建
  `/mnt/sda2/clangdev/build/clang-22.1.8/bin/clang-22.wrapper`：
  - `-cc1`/`-cc1as` 作 argv[1] 时**原样透传**（不加参数）；
  - 否则 `exec clang-22 --gcc-install-dir=/home/nick/gcc12-sysroot/usr/lib/gcc/x86_64-linux-gnu/12 "$@"`
  - **踩坑（wave 1 作废）**：wrapper 一开始无条件加 `--gcc-install-dir`，而 lit 的 `%clang_cc1`
    调 `clang -cc1 …`（`-cc1` 必须是 argv[1]），被当成 driver 模式 → 报 `unknown argument: '-cc1'`，
    100+ CodeGen 假失败。已 kill 重写，自证 driver/cc1 两模式 rc=0。
- **全量已起**：`CLANG=.../clang-22.wrapper python3 lit.py -sv tools/clang/test` pid 1482630，
  log `/mnt/sda2/clangdev/clang22-sysroot12-lit2.log`，**23361 tests**（lit-only）。
- **口径**：本次 lit-only 23361 不含 Clang-Unit 的 26399 gtest 展开；上次 `49760 = 23361 + 26399`。
  若 lit-only Failed=0 只能写 "lit-only 23361 全过（未含 Clang-Unit gtest）"，不写 "49760 全过"。

### 22 重跑 wave 2/3：两个自引假的失败源 + --config 注入法（本 run 实测）

- **wave 2**（lit2）：`-cc1` 透传修好后仍有 26 FAIL：其中 15 条 Driver 类实测报
  `error: argument unused during compilation: '--gcc-install-dir=...' [-Werror,-Wunused-command-line-argument]`
  —— 那些用例跑 `-###`/`-S`/`-c` 且带 `-Werror`，driver 在该路径不查 GCC install dir，命令行 flag 判 unused。
- **实测判据**：同一 flag 命令行给 → 报错；放进 `--config` 文件 → **不报错**（rc=0）。
  → 改用 config 文件注入：`/mnt/sda2/clangdev/build/clang-22.1.8/bin/clang-22.gcc12.cfg`
  （一行 `--gcc-install-dir=/home/nick/gcc12-sysroot/usr/lib/gcc/x86_64-linux-gnu/12`），
  wrapper `exec clang-22 --config <cfg> "$@"`（`-cc1`/`-cc1as` 仍透传）。
  自证：`-Werror -S -o /dev/null` rc=0；含 `<vector>` `-std=c++20` rc=0；`-cc1` rc=0；
  4 条先前 FAIL（crel.c/x86-target-features.c/debug-default-version.c/fp-model.c）→ **4/4 PASS**。
- **wave 3**：全量重起 pid 1489701，log `/mnt/sda2/clangdev/clang22-sysroot12-lit3.log`，23361 tests。
- **未解**：12 条 `Clang-Unit` gtest 直接 exec AllClangUnitTests（不吃 `CLANG` env/wrapper），
  仍报 `-Wgcc-install-dir-libstdcxx … '11' would be chosen over '12'` —— 同一根因（系统缺
  `/usr/include/c++/12`）；彻底解需宿主机装 g++-12（PM 侧提过可帮装）。
- **wrapper 的去留**：`clang-22.wrapper` + `clang-22.gcc12.cfg` 只在 `CLANG=` 显式指向时生效，
  不改 `bin/clang-22` 本体；不带 `CLANG=` 直接跑 `clang-22` 仍会看到 11 vs 12 告警（宿主机事实）。

### 22 wave 3 结果（lit 侧 FAIL 41→10，逐条根因）

目前 `^FAIL:` 22 条 = 12 Clang-Unit gtest（不吃 `CLANG` env/wrapper，报 11-vs-12）+ 10 条 lit。
10 条 lit FAIL 逐条根因（全部非 clang-22 本体缺陷）：

| 用例 | 根因 |
|---|---|
| Driver/x-args.c | `--config` 在 clang-cl 模式下报 `unknown argument ignored in clang-cl: '--config'`（wrapper 加的参数） |
| Driver/fsanitize-coverage.c | `warning: clang-22.gcc12.cfg: 'linker' input unused`（`-###` 路径下 config 文件告警） |
| Driver/fat-lto-objects.c / Driver/hip-options.hip | 同类 `-###` 输出被附加 cfg warning 干扰 FileCheck |
| Driver/fuse-ld.c | wrapper 注入后 cc1 的 `-internal-isystem` 变成 sysroot 12 路径，输出与校验期望（11）不符 |
| ClangScanDeps/error.cpp | **wave1(cfg)那轮原 log 就是同一错**（CHECK-MISSING-TU-NEXT is not on the line after），非 wrapper 引入 |
| Index/pragma-diag-reparse.c | `c-index-test` / `clang-diff` 直接 exec 不经 wrapper，报 11-vs-12 警告 |
| Analysis/ctu-on-demand-parsing.c/.cpp | 同上（c-index-test） |
| Tooling/clang-diff-args.test | 同上（clang-diff） |

结论：`--config` 注入把 driver 路径的 15 条 `-Werror unused` 失败解决（41→10）；
剩余 10 条 = 1 条原本就在 + 4 条（c-index-test/clang-diff 不走 wrapper = 宿主机缺 g++-12）
+ 5 条 `--config` 副作用（clang-cl 模式 / `-###` 输出多一行 cfg 告警）。
**彻底 0 FAIL 的正路**：宿主机装 `g++-12`（`/usr/include/c++/12`）后**不用 wrapper** 直接重跑。
当前停在现状报告，等 PM/operator 决定（A 停此 / B 再修 wrapper / C 宿主机装 g++-12）。

### 22 wrapper 路线的最终判定：此路不通（wave 3 停在中途，实测数字）

- **wave 3**（pid 1489701）跑约 23 分钟、到 ~5000/23361 时被我停掉：`^FAIL:` 56 = **12 Clang-Unit**
  + **44 lit**（其中 25 条带 `Configuration file` / `--config` 噪声、2 条 c-index-test/clang-diff 不吃 wrapper、
  17 条其他 Driver 用例同样被 `--config` 改变了 `-###` 输出）。
- **对比 wave 1**（只有 bin/clang.cfg，不动 lit）：54 FAIL = 41 lit + 13 unit。
  → `CLANG=wrapper + --config` 为解 15 条 driver `-Werror unused`，却新引 ~25 条
  `Configuration file: …` 输出噪声，**净效果更差**（44 > 41）。
- **判定：wrapper + --config 注入这条路线走不通**。Driver FileCheck 用例对 clang 的 stdout/stderr 行
  非常敏感（多一行 `Configuration file:` 即挂）。唯一干净解 = 宿主机装完整 `g++-12`（`/usr/include/c++/12`
  + `/usr/lib/gcc/.../12` 齐全）→ 删 wrapper、不必用 `CLANG=`、`bin/clang.cfg` 的
  `--gcc-install-dir` 也可删掉让 clang 自动选 12 → 一轮干净 0 FAIL。
- **实验残留（不生效）**：`bin/clang-22.wrapper` 与 `bin/clang-22.gcc12.cfg` 保留在磁盘，只在
  `CLANG=` 显式指向时生效；`bin/clang-22` 本体未改；`bin/clang.cfg` 仍是 `--gcc-install-dir=…/11`。
- **原 54 FAIL 的结论不变**（2026-12-08 已做）：全为环境性（gcc-12 装了但没 g++-12），非 clang 缺陷。

### 22.1.8 全量 check-clang 干净 0 FAIL（宿主机装 g++-12 后，无 wrapper）

命令（按 PM 指示，不带 CLANG/wrapper）：
```
cd /mnt/sda2/clangdev/build/clang-22.1.8 && env -u CLANG python3 \
  /mnt/sda2/clangdev/src/llvm-project-llvmorg-22.1.8/llvm/utils/lit/lit.py -sv tools/clang/test
```
日志 `/mnt/sda2/clangdev/clang22-gpp12-lit.log`，pid 1613017，**2630.31s**。

```
-- Testing: 23361 tests, 8 workers --
Testing Time: 2630.31s
Total Discovered Tests: 49760
  Skipped          :     6 (0.01%)
  Unsupported      :  5171 (10.39%)
  Passed           : 44558 (89.55%)
  Expectedly Failed:    25 (0.05%)
```
- **Failed 行不存在**（`grep -c 'Failed:'` 只命中 `Expectedly Failed`），`grep -c '^FAIL:'` = 0。
- 算术守恒：44558+25+5171+6 = 49760 = Total（缺口 0）。
- 对照 12-08 那轮：44504 Passed / 54 Failed → 现在 44558 / **0 Failed**（+54 = 44558 完全对齐）。
- `using clang: /mnt/sda2/clangdev/build/clang-22.1.8/bin/clang`（默认 clang，无 wrapper；wrapper 只在 CLANG= 时生效，本轮未设）。
- **assertions ON**：`clang-22 -v` → `Build config: +assertions`。
- **源码纯净**：22.1.8 源树 12 月内无改动（`find -newermt 2026-12-01` 空）；SemaTemplateInstantiate.cpp
  mtime Jun 16 06:33（23.1.7 那份才是 Dec 7 15:59 的本地补丁）。
- **宿主改动**（PM 操作）：`g++-12` / `libstdc++-12-dev` 12.3.0-1ubuntu1~22.04.3 由 `dpkg -i` 装；
  `/usr/include/c++/12` 存在；`bin/clang.cfg` 改为 `--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/12`
  （备份 `clang.cfg.bak-before-gcc12-20261215`）。
- **实验残留（不再被任何调用引用）**：`bin/clang-22.wrapper`、`bin/clang-22.gcc12.cfg` 留作记录；
  只有显式 `CLANG=` 才生效，本轮未设；`bin/clang-22` 本体未改。
- **坑**：`apt-get update` 在 HP 挂住（archive.ubuntu.com 403），以后装包用本地 deb `dpkg -i`，不跑 apt update。

### 23.1.7 check-clang 重跑（c-index-test 补齐后，清 PATH，真实数字）

**前置**：`ninja -j4 c-index-test` 完成（11408s，把 1613 个过期目标重编；bin 51→52）。
另实测还缺 6 个配套工具（diagtool/clang-refactor/clang-offload-bundler/llvm-bcanalyzer/
llvm-readelf/llvm-modextract），`ninja -j4` 607s 建好（bin→58）；之后又补 `llvm-pdbutil/llvm-cat/
llvm-rc/llvm-windres/SSAFExamplePlugin`（bin→62，lib/SSAFExamplePlugin.so）。

**全量命令（清 PATH 防串台：只留 build bin + 系统目录，避免落到 /usr/local/bin 的 LLVM 13）**：
```
cd /mnt/sda1/gccdev/clangdev/build/clang-23.1.7
env PATH=$PWD/bin:/usr/bin:/bin:/usr/sbin:/sbin ./bin/llvm-lit -sv tools/clang/test
```
日志 `/mnt/sda1/gccdev/clang23-gpp12-lit.log`，pid 1808020，**2067.93s**，
`using clang: /mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang`：

```
Total Discovered Tests: 24946
  Unsupported      :  5813 (23.30%)
  Passed           : 19064 (76.42%)
  Expectedly Failed:    27 (0.11%)
  Failed           :    42 (0.17%)
```
（算术 19064+27+5813+42 = 24946 ✓。此前 12-08 那轮是 18558 / 548 — 但那一轮 bin 只有 51 件、
PATH 串 LLVM13、且早于新建 6 工具；本轮是在工具齐全后重跑的。）

**42 条 FAIL 的分类（逐块正则）**：
- 26 条 `command not found`（10 个工具名：clang-offload-bundler 7 / llvm-readelf 5 / diagtool 3 /
  llvm-pdbutil 3 / llvm-bcanalyzer 2 / clang-refactor 2 / llvm-modextract 1 / llvm-cat 1 /
  llvm-rc 1 / llvm-windres 1）—— **本轮 lit 启动时那 6 个工具还没建成**（我在它跑的过程中补的）。
- 8 条出 `[PROBE]` 输出 → **本地研究补丁污染**（`clang/lib/Sema/SemaTemplateInstantiate.cpp:1812/1826/1834/1839`
  4 处 `llvm::errs() << "[PROBE]"`，mtime Dec 7 15:59；源码树**非纯净 23.1.7**）；用例是
  `clang -verify`，多出的 stderr 令其失败。**非上游缺陷**。
- 8 条 other：6 条 `SSAFExamplePlugin.so` 不存在（也是配套插件未建）；2 条 `Analysis/checker-plugins.c`
  缺 `SampleAnalyzerPlugin.so`；`hip-offload-compress-zstd.hip` 等在上表 command-not-found 类中。

**补建工具后重跑 42 条**：`llvm-lit -sv <42 paths>` → **Total 42 / Passed 33 / Failed 9**
（33 = 原 26 command-not-found + 部分 other 转 PASS）。
剩 9 = **8 条 `[PROBE]` 本地补丁 + 1 条 `Analysis/checker-plugins.c`（缺 SampleAnalyzerPlugin.so，
正在后台 ninja 补建）**。
→ 即 **23.1.7 的 lit FAIL 已收敛到 0 条上游缺陷**（8 条本地补丁污染 + 1 条配套插件待建）。
**报告须写明**：被测 `bin/clang` 含本地研究补丁，**不是纯净 23.1.7**。

### 23.1.7 最终：剩 9 条的收口

补建 `SampleAnalyzerPlugin`（22319992B，ninja 30min，因需重编 202 个静态库目标）+
`CheckerDependencyHandlingAnalyzerPlugin.so` + `CheckerOptionHandlingAnalyzerPlugin.so`
（后两个各 3 目标、22.2MB）之后，`Analysis/checker-plugins.c` **PASS**
（`Total Discovered Tests: 1 / Passed: 1 (100.00%)`，llvm-lit -sv）。

→ **23.1.7 lit FAIL 的最终状态**：
- 42 条全量 FAIL → 补建配套工具/插件后重跑 → **33 转 PASS + 1 (checker-plugins) 转 PASS = 34**
- **剩 8 条 = 全部 `[PROBE]` 本地研究补丁污染**（SemaTemplateInstantiate.cpp:1812/1826/1834/1839
  的 `llvm::errs() << "[PROBE]"`，重跑日志 [PROBE] 命中 454 处；`clang -verify` 多出的 stderr 令用例失败）。
- **上游缺陷 = 0**。
- **口径必须写明**：本轮被测 `bin/clang` 是**含本地研究补丁的构建（非纯净 23.1.7）**；
  与 22.1.8（源码纯净、0 FAIL）口径**分开**写。

### 附：checker-plugins.c 单条复跑的实测来源（可复算）

命令（在补建 SampleAnalyzerPlugin / CheckerDependencyHandlingAnalyzerPlugin /
CheckerOptionHandlingAnalyzerPlugin 三个插件之后）：
```
cd /mnt/sda1/gccdev/clangdev/build/clang-23.1.7
env PATH=$PWD/bin:/usr/bin:/bin:/usr/sbin:/sbin ./bin/llvm-lit -sv tools/clang/test/Analysis/checker-plugins.c
```
输出（日志 `/mnt/sda1/gccdev/clang23-checker-plugins-rerun.log`，341B，2026-12-15 10:10）：
```
Testing Time: 0.53s

Total Discovered Tests: 1
  Passed: 1 (100.00%)
```
