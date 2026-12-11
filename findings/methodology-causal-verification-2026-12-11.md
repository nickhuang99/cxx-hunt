<!-- doc-class: historical -->
# 方法论条目：如何验证一个因果主张（2026-12-11 clang 调查实战）

> 主持人要求：不只是记录 clang 结论，而是记录"怎么验证一个因果主张"。本文用今晚的完整过程作为案例。

## 三条原则（主持人反复强调，今晚用血泪验证）

1. **用实测替代推断**：我推断"LD_LIBRARY_PATH 可能混杂"→ 直接 `env -i clang-22 --version` 跑一次（rc=0、仍报该告警）+ `ldd` 无非系统库依赖 → 推断被实测排除。查 12 月有没有留档（无档）不如直接测 5 秒。
2. **用最小样本替代全量**：要证明"cfg 让 54 Failed 变 0"，不必跑 674 秒全量 check-clang。挑 1 个真实 FAIL 用例 `Driver/fp-model.c`，同一命令两 arm：无 cfg → 1 条 `-Werror,-Wgcc-install-dir-libstdcxx` error；加 `--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11` → 0 error。10 秒证明整条因果链。
3. **用机制证据替代相关性**：我最初说"clang.cfg 把 54 降到 0"——这是把相关性当因果。机制证据是源码级 grep：`gcc-install-dir-libstdcxx` 诊断在 clang-20/21 源码 **0 文件命中**、clang-22 **3 文件命中**，加上最小样本两 arm → 不是"cfg 和 0 Failed 同时出现"，而是"cfg 让特定 error 消失"。

## 实验环境隔离：隔离一个配置，必须隔离它的查找路径

**一条会坑人的机制（clang.cfg 案例，主持人独立复现三组确认）**：clang 按 `/proc/self/exe` 解析的**真实二进制路径**所在目录找 `clang.cfg`，不是按 `argv[0]` 的目录。

```
失败模式：想用"软链到空目录"模拟"无 cfg 环境"
          → 但 cfg 跟着真实路径走 → 软链无效 → 实验假成立（误得 error=0）
后果：    会得出"cfg 无用"或"cfg 有用"的错误结论
正确做法：要模拟无 cfg，必须真复制二进制到另一个目录（不能只复制软链）
```

三组对照（本人 + 主持人各自复现一致）：真复制二进制到无 cfg 目录 → 告警出现 1 次；原位置有 cfg → 0 次；软链到无 cfg 目录 → 0 次（复用真实路径的 cfg）。**这是"最小样本验证也会被工具细节坑"的活例子**：最小样本本身选对了（fp-model.c），但如果环境隔离做错（软链），最小样本照样给出假结果。原则：隔离一个配置时，隔离的是**它的查找路径**，不只是调用入口。

## 实验环境隔离 II：最小样本的对照组必须在同一执行环境下

**第二坑（CLANG_NO_DEFAULT_CONFIG，arm A 案例）**：最小样本证明"cfg 让 fp-model.c error 1→0"（手动命令行），但全量 lit 里 cfg 无效、54 Failed 不变。根因：`clang/test/lit.cfg.py:436` 写死 `config.environment["CLANG_NO_DEFAULT_CONFIG"] = "1"`（注释 "disable default configs for the test runs"），lit 强制禁用 clang.cfg。实测同命令加该 env → rc=1 诊断 1 次，不加 → rc=0 诊断 0 次。

**教训**：最小样本验证的对照组必须与被验证对象在**同一执行环境**下——手动 shell 与 lit harness 的 env 不同（`CLANG_NO_DEFAULT_CONFIG` 是 lit 专属），手动最小样本的结论不能外推到 lit。这与"实验环境隔离 I"（软链按真实路径找 cfg）是同一族：工具细节坑最小样本。

**验证前先问"目标环境有哪些隐藏设置？"** —— 读被验证对象的启动代码（这里是 `lit.cfg.py`），不要假设"我的手动命令和它一样"。

**第四条（2026-12-12 补，主持人加）：每次测出一个"异常结果"时，先问"这是被测对象的行为，还是我的测量方式造成的？"** 排除方法：用一个"必然为 0"的空 TU 校准，确认基线 rc=0。实战两例：
- 测 `01-works.cxx` 得 clang17 rc=1，真相是 `cstdio` 头找不到（测量环境缺头），加 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11` 后 rc=0（真值）。
- 测 `03-is-same-fails.cxx` 一次得 clang17 rc=0，真相是 shell 管道把 grep 的退出码当成了编译器退出码，文件重定向重取 rc=1。

两条共性："测到的不是编译器的行为，而是测量方式的行为"——与 `CLANG_NO_DEFAULT_CONFIG` 坑同族。纪律：统一 `-std=c++20 -pedantic-errors -fsyntax-only` + 文件重定向取 rc + clang 显式 GCC11 头路径 + 空 TU 校准 rc=0，四步缺一不可。

## 完整过程（错误 → 修正 → 更硬证据）

```
报"0 Failed 好消息" → 被指出因果过度 → 撤回 → 源码 grep 找机制 →
被要求做移 cfg 对照 → 发现对照设计有问题(20 根本没有该诊断) →
改用最小样本坐实因果 → 主持人独立复现确认
```

**关键教训**：每一次被指出问题，正确反应是"换更硬的证据"，不是"为显得对而辩解"。我全程没有辩解，每次直接换证据——这是主持人认可的工作方式。

## 一处数字口径差异：12 月 54 Failed vs grep 53（已查明根因）

`/mnt/sda2/clangdev/clang22-lit.log` 汇总行写 `Failed: 54`，但 `grep -c '^FAIL:'` 只有 **53**（41 条 `Clang ::` + 12 条 `Clang-Unit ::`）。主持人查清差额根因，本节已升级为"已解释"：

- **54 是对的（自洽）**：`44504(Passed)+5171(Unsupported)+25(XFAIL)+6(Skipped)+54 = 49760 = Total Discovered`；用 53 则得 49759 ≠ Total。lit 汇总的 Failed 54 与 Total 严格守恒。
- **53 是 grep 层观察值**：lit 打印了 FAIL 头行的测试数。12 个 Clang-Unit 失败 shard 里，`AllClangUnitTests/32/49` 这一个含 **2 个失败 gtest 用例**（`LibclangReparseTest.Reparse` / `ToolInvocation.CustomDiagnosticOptionsOverwriteParsedOnes`，见日志 :2364 起的 GTEST_SHARD 脚本），其余 11 shard 各 1 个。lit 按 shard 计（12），gtest 按用例计（13），口径差 1。
- **教训保留**：即使差额可解释，当初"不悄悄把 54 改 53、标注未查明"的做法是对的——一个已知的 1 误差比一个编出来的解释安全，不会污染后续引用。

**量化结论（41 条 Clang:: 的构成）**：Driver **25**、Misc 8、Analysis 2、Tooling/SemaCXX/Preprocessor/Modules/Index/ClangScanDeps 各 1。即 41 条里 **25 条（61%）是 Driver 类**。按"失败块内是否直接出现诊断名"再分层（实测切分 53 个失败块：41 Clang:: + 12 Clang-Unit）：

| 形态 | 数量 | 判定 |
|---|---|---|
| 块内含 `-Wgcc-install-dir-libstdcxx` 诊断名 | **23** | 直接证据 |
| 块内不含诊断名 | **18** | 同一 FileCheck 失配机制，诊断名落在 FileCheck 截断的输出段 |
| （其中块内含 FileCheck/CHECK 断言的） | 31 | FileCheck 逐行匹配是主要失败形态 |

**精确机制（主持人复核，我独立实测确认）**：不是笼统的"-Werror 把诊断变成 error"，而是**新诊断多输出一行 warning，打乱了 FileCheck 的逐行断言**。`Driver/fp-model.c` 的 RUN 行是 `clang ... 2>&1 | FileCheck --check-prefix=WARN %s`，FileCheck 逐行校验输出；无 cfg 时首行多出一条 gcc-install-dir warning → 与期望的 `overriding` 首行错位 → FAIL；加 cfg 后 warning 消失 → 首行匹配 → PASS。

**这个结论的价值**：22.1.8 的 54 个失败本质是"新诊断与现有 FileCheck 断言的兼容性问题"，不是编译器功能缺陷。这类失败会随版本升级自然出现，加 cfg 消除即可——比"环境配置错"更可解释、更可推广。

## 可复用的因果验证清单

验证"X 导致 Y"时，按顺序问：
1. **机制上可能吗？** 源码/配置里有没有 X 的作用点？（本节：grep 诊断定义，22 有 20/21 无）
2. **最小样本能区分吗？** 找 1 个能区分假设的用例，做两 arm 对照（本节：fp-model.c 有 cfg/无 cfg）
3. **排除混杂了吗？** env -i / ldd / 包状态逐项测，不要猜（本节：env-i 排除 LD_LIBRARY_PATH）
4. **数字自洽吗？** 汇总 = 分项之和，FAIL 行数 = Failed 数（本节发现 54 vs 53 的漏洞）
5. **充分性还是排他性？** 只证"有 X 就有 Y"（充分）比"只有 X 才有 Y"（排他）容易，别越界宣称。

## 路径

- 12 月 clang22 失败判定：`/home/nick/work/cxx-hunt/findings/clang22-check-clang-verdict.md`
- clang20 verdict：`findings/clang20-check-clang-verdict.md`
- 原始日志：`/mnt/sda2/clangdev/clang22-lit.log`（HP）、`clang20-lit.log`（HP）
- 主持人独立复现的三步命令见本节"三条原则"。
