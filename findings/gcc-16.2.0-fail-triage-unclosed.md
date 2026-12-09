<!-- doc-class: findings -->
# GCC 16.2.0 gcc 套件逐 FAIL 归类（**尚未收口**；正文表锚定 2026-12-09 22:49:36 冻结副本，第七副本 23:03:07 复核见第八节）

**状态：尚未收口。** 本表取自 unit `gopi-gcc16-check`（MainPID 2417852，`ExecMainStartTimestamp=Wed 2026-12-09 22:08:41 CST`）
**仍在运行时**冻结的四片 `.sum`/`.log` 副本
`frozen-2224936/`（`/home/nick/.gopi/sessions/01a25b2b-f95d-7a04-838b-6f224d052115/frozen-2224936/`，`SHA256SUMS` 已落盘）。
本表在 22:40:09 的副本 `frozen-2224009/` 上首出，随后在同一口径下用 22:49:36 的副本重出，
再于 22:52:35（`frozen-2252/`）、22:53:29（`frozen-225329/`）与 22:55:29（`frozen-225509/`）三副本上复核：
**五次冻结的 FAIL 集合逐条相同（86 行，两两排序后 `diff` 行数均为 0）、六类分布逐类相同**，
只有 `^PASS:` 随分片继续写而增长（138080 → 163504 → 175775 → 177444 → 182028），
故本表的行号列只对 **22:49:36 副本 `frozen-2224936/`** 有效（未合并分片合并后行号会全部失效）。

## 一、四片实测计数（在冻结副本 `frozen-2224936/` 上 `grep -c`）

| 分片 | `^PASS:` | `^FAIL:` | `^XPASS:` | `^XFAIL:` | `^UNSUPPORTED:` | `^UNRESOLVED:` | `^# of` |
|---|---|---|---|---|---|---|---|
| `gcc`（源 `gcc/testsuite/gcc/gcc.sum`） | 40813 | 29 | 1 | 263 | 886 | 0 | 0 |
| `gcc1` | 42866 | 9 | 0 | 325 | 696 | 0 | 0 |
| `gcc2` | 38896 | 26 | 18 | 410 | 808 | 0 | 0 |
| `gcc3` | 40929 | 22 | 0 | 259 | 727 | 0 | 0 |
| **求和** | **163504** | **86** | **19** | 1257 | 3117 | **0** | **0** |

`sha256`（前 16，全文见 `frozen-2224936/SHA256SUMS`）：`gcc.sum a3803e47064f5f8b` / `gcc1.sum 246bc65672ded678` /
`gcc2.sum d4534f70e15b19c8` / `gcc3.sum c2366084bffb0d73`；`.log` 四片 `530aca4ebe7ac6f1` / `11ef3637dbe802da` /
`50658542165caf06` / `322aaef19fb3093c`。

**三数校验不适用**：official `# of unexpected failures` 行**根本不存在**（四片 `^# of` 合计 0，`dg-extract-results.sh`
的合并尚未发生）；`tools/gcc16-readback.sh` 因此输出 `official_missing_summary=yes`，
official 各项全为 0（0 是「没有这一行」的占位，不是「0 个失败」的实测）。故本表**不做 official 三数一致结论**，
也不给 PASS/FAIL 总数结论——只给分片级实测与逐条归类。

`g++`（`check-gcc-c++`）与 `libstdc++`（`check-target-libstdc++-v3`）的 `.sum` 仍 **ABSENT**（未起跑）。

## 二、归类判据（可重放，脚本 `$GOPI_TASK_REPORT_PATH/gen-table.py`）

对每条 `.sum` 的 `FAIL:` 行，到**同分片**的 `.log` 里按前缀匹配找到同一条 `FAIL:` 行（`.sum` 会把长测试名截断，
所以 `.sum` 行是 `.log` 行的前缀），再在它**之前 8 行窗口**内取第一条判定证据：

| 窗口内首条证据的形态 | 归类 | 含义 |
|---|---|---|
| 含 `<optimized out>` | `guality-optimized-out` | GDB 看不到被优化掉的变量；调试信息质量，非编译器语义 |
| 形如 `<实际值> != <期望值>`（数值或 `<optimized out>`） | `guality-value-mismatch` | guality.h 值不匹配，仍属调试信息类别 |
| `confused by earlier errors, bailing out` | `plugin-ice-suppressed-by-release-build` | 见第三节 A：`CHECKING_P=0` 下 ICE 被降级为致命错误 |
| pytest 汇总里的 `FAILED …::test_…` 行 | `doc-url-versioned` | 见第三节 B：诊断内嵌 URL 带版本号，测试期望 version-less |
| pytest 汇总里的 `ERROR …::test_…` 行 | `artifact-missing-downstream-of-ice-suppression` | 见第三节 A：ICE 未发生 ⇒ sarif/html 产物没生成 ⇒ pytest 直接 ERROR |

## 三、四类非 guality FAIL 的定性（每条都有本轮直调复现）

### A. `crash-test-nested-ice.c` / `crash-test-nested-write-through-null.c` —— 12 条（6 + 6）

```
FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so  dg-regexp 13 not found: "during GIMPLE pass: crash_test"
FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so (test for excess errors)
FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so  (test .sarif output for UTF-8-encoded parseable JSON)
FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-sarif.py::test_execution_faile
FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-sarif.py::test_notificatio
FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-html.py::test_result
（`crash-test-nested-write-through-null.c` 同构 6 条）
```

**根因（实测，非推断）**：本机构建是 release 配置。

- `gcc/auto-host.h:43` → `#define CHECKING_P 0`
- `gcc/diagnostics/context.cc:1464-1481`：`if (diagnostic->m_kind == kind::ice …) { if (!CHECKING_P && (diagnostic_count (kind::error) > 0 …) && !m_abort_on_error) { … fnotice (stderr, "%s:%d: confused by earlier errors, bailing out\n", …); exit (ICE_EXIT_CODE); } }`
- 这两条用例带 `-fplugin-arg-crash_test_plugin-nested`：插件**先** `error_at ("placeholder")`、**再** `internal_error()`（`crash_test_plugin.cc:104-116`）。
  release 构建下「已有 error + ICE」被降级 ⇒ 打印 `confused by earlier errors, bailing out` 并 `exit(1)`，**永远不出
  `during GIMPLE pass: crash_test`**，也永远不写 sarif/html 产物。
- **本轮直调复现**（用构建树里同一套 `xgcc` + 现场编出的 `crash_test_plugin.so`）：
  ```
  crash-test-nested-ice.c:11:3: error: placeholder
  crash-test-nested-ice.c:11: confused by earlier errors, bailing out
  EXIT=1
  ```
- **对照**（同插件、非 nested、无前置 error）：`during GIMPLE pass: crash_test` + `internal compiler error: I'm sorry Dave…` 正常出现。
  ⇒ 差别只在「是否已有 error」，即 `CHECKING_P`/`m_abort_on_error` 那条分支，**与 C++ 语义无关**。
- 这 6 条里有 6 条（每条用例 3 个 pytest 判定中 3 个）是**同一根因的下游**：ICE 没发生 ⇒ `.sarif`/`.html`
  产物缺失 ⇒ `crash-test-nested-*-sarif.py` / `-html.py` 收集阶段 `ERROR`。故 A 组 12 条归为 2 个类：6 条
  `plugin-ice-suppressed-by-release-build` + 6 条 `artifact-missing-downstream-of-ice-suppression`，**同一条根因**。

### B. `gcc.dg/sarif-output/bad-pragma.c` —— 1 条

```
FAIL: gcc.dg/sarif-output/bad-pragma.c bad-pragma.py::test_messages_have_embedded_url
```

**根因（实测）**：测试期望**不带版本号**的文档 URL，本机构建写死带版本号的 URL。

- 测试源码 `bad-pragma.py:27` 期望：`…onlinedocs/gcc/Diagnostic-Pragmas.html`（version-less）
- `gcc/auto-host.h:119` → `#define DOCUMENTATION_ROOT_URL "https://gcc.gnu.org/onlinedocs/gcc-16.2.0/"`
- 实测产物 `bad-pragma.c.sarif` 的消息文本：
  `unknown option after '[#pragma GCC diagnostic](https://gcc.gnu.org/onlinedocs/gcc-16.2.0/gcc/Diagnostic-Pragmas.html)' kind`
- ⇒ 字符串断言逐字不等。**与 C++ 语义无关**，是构建配置与测试期望的 URL 形态不一致。
- 同一 FAIL 在 15.3.0 上也出现过（`findings/gcc-15.3.0-dejagnu.md` 第 35、101 行），**不是 16.2.0 新引入的回归**。

## 四、归类统计（86 = 68 + 5 + 6 + 6 + 1）

| 归类 | 条数 |
|---|---|
| `guality-optimized-out` | **68** |
| `guality-value-mismatch` | **5** |
| `plugin-ice-suppressed-by-release-build` | 6 |
| `artifact-missing-downstream-of-ice-suppression` | 6 |
| `doc-url-versioned` | 1 |
| `UNKNOWN`（窗口内无判定证据） | **0** |
| **真实语义回归** | **0** |
| **合计** | **86** == 四片 `^FAIL:` 求和 86 == 下表数据行数 86 |

`gcc.dg/guality/` 的 73 条覆盖 15 个测试名：`pr36728-2.c` 14、`sra-1.c` 12、`pr54519-3.c` 8、`pr54519-1.c` 8、
`pr54693-2.c` 7、`pr59776.c` 6、`loop-1.c` 5、`pr54519-{2,4,5}.c` 各 2、`pr43051-1.c` 2、`pr36728-4.c` 2、
`vla-1.c` 1、`pr56154-1.c` 1、`pr54519-6.c` 1。

**口径坑（已踩过，别再踩）**：

1. 直接 `grep -c 'optimized out'` 四片 `.log` 合计 **428**（≈ 真实 FAIL 数 86 的 5 倍）—— guality 用例在 `.log` 里既打印
   断点回显（`foo (arg1=1, arg2=2, …)`）又打印重试行，两处都含这个词。
2. `.log` 里还有 `guality/guality.h` 的**伪** `^FAIL:` 行（如 `FAIL: guality/guality.h: c is -1, not 4210880`）：
   四片 `.log` 的 `^FAIL:` 合计 **272** = `.sum` 的 86 + 这 186 条伪 FAIL（186 条全在 `gcc2.log`）；
   若去掉冒号用 `grep -c '^FAIL'` 还会计入 pytest 汇总的 `FAILED …::test_…` 行，得 **273**。
   **只有锚定 `^FAIL: gcc.dg/<用例路径>` + 8 行窗口**才能与 `.sum` 的 86 / 73 精确对齐。
3. `.sum` 会把长测试名截断：`.sum` 里是 `bad-pragma.py::test_messages_have_embedded_url`，
   `.log` 里是 `bad-pragma.py::test_messages_have_embedded_urls`（少了尾字母 `s`）。所以「`.sum` 行是 `.log` 行的前缀」
   是唯一可靠的对齐方式（本篇 `gen-table.py` 就是这么做的，86 条 `UNMATCHED=0`）。

## 五、逐条归类表（86 行；证据 = 该 FAIL 行前 8 行窗口内第一条判定证据）

| # | 分片 | `.sum` 行号 | `.sum` 的 FAIL 行 | 归类 | `.log` 证据（该 FAIL 行前 8 行窗口内第一条判定证据，附 `.log` 行号） |
| 1 | gcc | 30870 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg1 == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 2 | gcc | 30871 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg2 == 2` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 3 | gcc | 30872 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg3 == 3` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 4 | gcc | 30873 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg4 == 4` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 5 | gcc | 30874 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg5 == 5` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 6 | gcc | 30875 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg6 == 6` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 7 | gcc | 30876 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg7 == 30` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 8 | gcc | 30878 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg1 == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 9 | gcc | 30879 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg2 == 2` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 10 | gcc | 30880 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg3 == 3` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 11 | gcc | 30881 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg4 == 4` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 12 | gcc | 30882 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg5 == 5` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 13 | gcc | 30883 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg6 == 6` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 14 | gcc | 30884 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg7 == 30` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 15 | gcc | 31181 | `FAIL: gcc.dg/guality/pr36728-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 14 y == 2` | guality-value-mismatch | `4194368 != 2`（`.log`:94632） |
| 16 | gcc | 31190 | `FAIL: gcc.dg/guality/pr36728-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 y == 2` | guality-value-mismatch | `4194368 != 2`（`.log`:94632） |
| 17 | gcc | 31921 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.i == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100172） |
| 18 | gcc | 31922 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.j == 14` | guality-optimized-out | `<optimized out> != 14`（`.log`:100182） |
| 19 | gcc | 31923 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 32 a[0] == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100192） |
| 20 | gcc | 31924 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 32 a[1] == 14` | guality-optimized-out | `<optimized out> != 14`（`.log`:100202） |
| 21 | gcc | 31925 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 43 a.i == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100212） |
| 22 | gcc | 31926 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 43 a.j == 14` | guality-optimized-out | `<optimized out> != 14`（`.log`:100222） |
| 23 | gcc | 31937 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 a.i == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 24 | gcc | 31938 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 a.j == 14` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 25 | gcc | 31939 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 32 a[0] == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 26 | gcc | 31940 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 32 a[1] == 14` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 27 | gcc | 31941 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 43 a.i == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 28 | gcc | 31942 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 43 a.j == 14` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 29 | gcc | 34144 | `FAIL: gcc.dg/sarif-output/bad-pragma.c bad-pragma.py::test_messages_have_embedded_url` | doc-url-versioned | `FAILED ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/sarif-output/bad-pragma.py::test_messages_have_embedded_urls`（`.log`:107570） |
| 30 | gcc1 | 33362 | `FAIL: gcc.dg/guality/pr43051-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 34 c == &a[0]` | guality-optimized-out | `<optimized out> != (struct S *) 0x404060 <a>`（`.log`:107532） |
| 31 | gcc1 | 33365 | `FAIL: gcc.dg/guality/pr43051-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 39 c == &a[0]` | guality-optimized-out | `<optimized out> != (struct S *) 0x404060 <a>`（`.log`:107532） |
| 32 | gcc1 | 34060 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s1.f == 5.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 33 | gcc1 | 34061 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s1.g == 6.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 34 | gcc1 | 34062 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s2.f == 0.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 35 | gcc1 | 34064 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s1.f == 5.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 36 | gcc1 | 34065 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s1.g == 6.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 37 | gcc1 | 34066 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s2.f == 5.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 38 | gcc1 | 34284 | `FAIL: gcc.dg/guality/vla-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 sizeof (a) == 6` | guality-value-mismatch | `0 != 6`（`.log`:114475） |
| 39 | gcc2 | 29398 | `FAIL: gcc.dg/guality/loop-1.c   -O2  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:97279） |
| 40 | gcc2 | 29402 | `FAIL: gcc.dg/guality/loop-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-value-mismatch | `0 != 1`（`.log`:97305） |
| 41 | gcc2 | 29406 | `FAIL: gcc.dg/guality/loop-1.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:97336） |
| 42 | gcc2 | 29418 | `FAIL: gcc.dg/guality/loop-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 i == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:97424） |
| 43 | gcc2 | 29422 | `FAIL: gcc.dg/guality/loop-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 i == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:97450） |
| 44 | gcc2 | 29465 | `FAIL: gcc.dg/guality/pr54519-6.c   -Os  -DPREVENT_OPTIMIZATION  line 11 x == 2` | guality-optimized-out | `<optimized out> != 2`（`.log`:97700） |
| 45 | gcc2 | 29526 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98114） |
| 46 | gcc2 | 29532 | `FAIL: gcc.dg/guality/pr54693-2.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98158） |
| 47 | gcc2 | 29538 | `FAIL: gcc.dg/guality/pr54693-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98202） |
| 48 | gcc2 | 29556 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98337） |
| 49 | gcc2 | 29562 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98382） |
| 50 | gcc2 | 29563 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 y == 20 - 2 * i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98382） |
| 51 | gcc2 | 29564 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 z == 30 - 3 * i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98382） |
| 52 | gcc2 | 29943 | `FAIL: gcc.dg/guality/pr56154-1.c  -Og -DPREVENT_OPTIMIZATION  line pr56154-1.c:20 x.a == 6` | guality-value-mismatch | `4 != 6`（`.log`:101873） |
| 53 | gcc2 | 32666 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so  dg-regexp 13 not found: "during GIMPLE pass: crash_test"` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice.c:11: confused by earlier errors, bailing out`（`.log`:109778） |
| 54 | gcc2 | 32667 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so (test for excess errors)` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice.c:11: confused by earlier errors, bailing out`（`.log`:109778） |
| 55 | gcc2 | 32668 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so  (test .sarif output for UTF-8-encoded parseable JSON)` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice.c:11: confused by earlier errors, bailing out`（`.log`:109778） |
| 56 | gcc2 | 32669 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-sarif.py::test_execution_faile` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice-sarif.py::test_execution_failed`（`.log`:109797） |
| 57 | gcc2 | 32670 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-sarif.py::test_notificatio` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice-sarif.py::test_execution_failed`（`.log`:109797） |
| 58 | gcc2 | 32671 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-html.py::test_result` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice-html.py::test_results`（`.log`:109813） |
| 59 | gcc2 | 32674 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c -fplugin=./crash_test_plugin.so  dg-regexp 13 not found: "during GIMPLE pass: crash_test"` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null.c:11: confused by earlier errors, bailing out`（`.log`:109823） |
| 60 | gcc2 | 32675 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c -fplugin=./crash_test_plugin.so (test for excess errors)` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null.c:11: confused by earlier errors, bailing out`（`.log`:109823） |
| 61 | gcc2 | 32676 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c -fplugin=./crash_test_plugin.so  (test .sarif output for UTF-8-encoded parseable JSON)` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null.c:11: confused by earlier errors, bailing out`（`.log`:109823） |
| 62 | gcc2 | 32677 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c crash-test-nested-write-through-null-sarif.py::test_execution_faile` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null-sarif.py::test_notification`（`.log`:109843） |
| 63 | gcc2 | 32678 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c crash-test-nested-write-through-null-sarif.py::test_notificatio` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null-sarif.py::test_notification`（`.log`:109843） |
| 64 | gcc2 | 32679 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c crash-test-nested-write-through-null-html.py::test_result` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null-sarif.py::test_notification`（`.log`:109843） |
| 65 | gcc3 | 30993 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:94318） |
| 66 | gcc3 | 30994 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 25`（`.log`:94318） |
| 67 | gcc3 | 30996 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 25`（`.log`:94318） |
| 68 | gcc3 | 30997 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 25`（`.log`:94318） |
| 69 | gcc3 | 31001 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:94393） |
| 70 | gcc3 | 31002 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 25`（`.log`:94393） |
| 71 | gcc3 | 31004 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 25`（`.log`:94393） |
| 72 | gcc3 | 31005 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 25`（`.log`:94393） |
| 73 | gcc3 | 31039 | `FAIL: gcc.dg/guality/pr54519-2.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:94672） |
| 74 | gcc3 | 31044 | `FAIL: gcc.dg/guality/pr54519-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:94711） |
| 75 | gcc3 | 31097 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95128） |
| 76 | gcc3 | 31098 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 25`（`.log`:95128） |
| 77 | gcc3 | 31100 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 25`（`.log`:95128） |
| 78 | gcc3 | 31101 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 25`（`.log`:95128） |
| 79 | gcc3 | 31105 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95197） |
| 80 | gcc3 | 31106 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 25`（`.log`:95197） |
| 81 | gcc3 | 31108 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 25`（`.log`:95197） |
| 82 | gcc3 | 31109 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 25`（`.log`:95197） |
| 83 | gcc3 | 31143 | `FAIL: gcc.dg/guality/pr54519-4.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95481） |
| 84 | gcc3 | 31148 | `FAIL: gcc.dg/guality/pr54519-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95516） |
| 85 | gcc3 | 31183 | `FAIL: gcc.dg/guality/pr54519-5.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95759） |
| 86 | gcc3 | 31188 | `FAIL: gcc.dg/guality/pr54519-5.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95794） |

## 六、复算入口

任一冻结副本都可重放（本表行号锚定 `frozen-2224936`；改 `D` 到 `frozen-2252` / `frozen-225329` / `frozen-225509`
会得到同样的 `TABLE_ROWS=86 UNMATCHED=0` 与同样的六类计数，只有 `SHARD … sum_PASS=` 行不同。
22:55:29 副本 `frozen-225509/` 的实测复核原样：`TABLE_ROWS=86 UNMATCHED=0`；
`CLASS artifact-missing-downstream-of-ice-suppression 6` / `doc-url-versioned 1` /
`guality-optimized-out 68` / `guality-value-mismatch 5` / `plugin-ice-suppressed-by-release-build 6`；
`SHARD gcc sum_PASS=44756 sum_FAIL=29` / `gcc1 47399 9` / `gcc2 44411 26` / `gcc3 45462 22`，
表数据行 86 == `cat frozen-225509/*.sum | grep -c '^FAIL:'` 86）：

```
D=/home/nick/.gopi/sessions/01a25b2b-f95d-7a04-838b-6f224d052115/frozen-2224936
for s in gcc gcc1 gcc2 gcc3; do
  printf '%-6s PASS=%s FAIL=%s of=%s\n' $s \
    "$(grep -c '^PASS:' $D/$s.sum)" "$(grep -c '^FAIL:' $D/$s.sum)" "$(grep -c '^# of' $D/$s.sum)"
done
python3 /home/nick/.gopi/sessions/01a25b2b-f95d-7a04-838b-6f224d052115/gen-table.py $D
```

（未合并分片的 `.sum` 行号在合并后会全部失效，本表的「`.sum` 行号」列只对本冻结副本有效。）

## 七、第六个冻结副本（22:59:28，`frozen-225928/`）复核 + 一处自查更正

- **复核（实测原样）**：`python3 $GOPI_TASK_REPORT_PATH/gen-table.py .../frozen-225928` 得
  **`TABLE_ROWS=86 UNMATCHED=0`**；六类分布 **`guality-optimized-out 68` / `guality-value-mismatch 5` /
  `plugin-ice-suppressed-by-release-build 6` / `artifact-missing-downstream-of-ice-suppression 6` /
  `doc-url-versioned 1`**、UNKNOWN 0（表体 `$GOPI_TASK_REPORT_PATH/table-225928.md`，stderr 空）；
  分片 `SHARD gcc sum_PASS=46701 sum_FAIL=29` / `gcc1 49164 9` / `gcc2 46400 26` / `gcc3 47517 22`，
  表数据行 **86** == `cat frozen-225928/*.sum | grep -c '^FAIL:'` **86**。与 22:40:09 / 22:49:36 / 22:52:35 /
  22:53:29 / 22:55:29 五个副本**逐类相同**、逐条相同（raw FAIL 集合 `diff` 全 0）。
- **自查更正（本 run 自己造的口径缺陷，记录以免后人踩）**：前几轮落的
  `$GOPI_TASK_REPORT_PATH/failset-frozen-*.txt` 是**截断产物** —— 每行只保留到 81 列，
  形如 `gcc.dg/guality/pr54693-2.c … line 21 x == 10` 而真实 `.sum` 行是
  `… line 21 x == 10 - i`（` - i` / ` - 2 * i` / ` - 3 * i` 尾巴被吃掉）。
  拿这些截断文件互比会得到 `diff=174` 的**假差异**，看起来像「FAIL 集合在变」。
  改用 `cat 四片.sum | grep '^FAIL:' | sort` 直接落盘（`failset-raw-frozen-<HHMMSS>.txt`，6 份）后，
  六份 raw 集合与 `frozen-225928` 的 `diff` **全部为 0 行**（`failset-raw-diff-note.txt` 有原文）。
  终止规则：**FAIL 集合的相等性一律用 raw 集合判，不再使用 `failset-frozen-*.txt`**；旧文件保留原样作历史，不引用。


## 八、第七个冻结副本（23:03:07，`frozen-230307/`）—— 86 行归类表在最新副本上的复核

冻结时刻 **23:03:11**（源分片 mtime 23:03:09–23:03:10），副本路径
`$GOPI_TASK_REPORT_PATH/frozen-230307/`，`SHA256SUMS` 四片 `.sum` + 四片 `.log`。

复核原样（`python3 $GOPI_TASK_REPORT_PATH/gen-table.py $GOPI_TASK_REPORT_PATH/frozen-230307`，stderr 空）：
**`TABLE_ROWS=86 UNMATCHED=0`**，分布 **68 + 5 + 6 + 6 + 1**、UNKNOWN 0；表体 `$GOPI_TASK_REPORT_PATH/table-230307.md`。
分片 `SHARD gcc sum_PASS=47499 sum_FAIL=29` / `gcc1 52320 9` / `gcc2 47384 26` / `gcc3 48395 22`；
表数据行 **86** == `cat frozen-230307/*.sum | grep -c '^FAIL:'` **86**。
与 22:40:09 / 22:49:36 / 22:52:35 / 22:53:29 / 22:55:29 / 22:59:28 六副本逐条相同（raw FAIL 集合 `diff` = 0 行）。

**行号口径提醒**：下表 `.sum` / `.log` 行号只对 `frozen-230307/` 有效（分片合并后 dg-extract-results.sh
会重写两份文件，行号全部失效）。

| # | 分片 | `.sum` 行号 | `.sum` 的 FAIL 行 | 归类 | `.log` 证据（该 FAIL 行前 8 行窗口内第一条判定证据，附 `.log` 行号） |
|---|---|---|---|---|---|
| 1 | gcc | 30870 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg1 == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 2 | gcc | 30871 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg2 == 2` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 3 | gcc | 30872 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg3 == 3` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 4 | gcc | 30873 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg4 == 4` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 5 | gcc | 30874 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg5 == 5` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 6 | gcc | 30875 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg6 == 6` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 7 | gcc | 30876 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 arg7 == 30` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 8 | gcc | 30878 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg1 == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 9 | gcc | 30879 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg2 == 2` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 10 | gcc | 30880 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg3 == 3` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 11 | gcc | 30881 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg4 == 4` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 12 | gcc | 30882 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg5 == 5` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 13 | gcc | 30883 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg6 == 6` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 14 | gcc | 30884 | `FAIL: gcc.dg/guality/pr36728-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 18 arg7 == 30` | guality-optimized-out | `<optimized out> != 1`（`.log`:91769） |
| 15 | gcc | 31181 | `FAIL: gcc.dg/guality/pr36728-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 14 y == 2` | guality-value-mismatch | `4194368 != 2`（`.log`:94632） |
| 16 | gcc | 31190 | `FAIL: gcc.dg/guality/pr36728-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 16 y == 2` | guality-value-mismatch | `4194368 != 2`（`.log`:94632） |
| 17 | gcc | 31921 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.i == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100172） |
| 18 | gcc | 31922 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 21 a.j == 14` | guality-optimized-out | `<optimized out> != 14`（`.log`:100182） |
| 19 | gcc | 31923 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 32 a[0] == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100192） |
| 20 | gcc | 31924 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 32 a[1] == 14` | guality-optimized-out | `<optimized out> != 14`（`.log`:100202） |
| 21 | gcc | 31925 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 43 a.i == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100212） |
| 22 | gcc | 31926 | `FAIL: gcc.dg/guality/sra-1.c  -Og -DPREVENT_OPTIMIZATION  line 43 a.j == 14` | guality-optimized-out | `<optimized out> != 14`（`.log`:100222） |
| 23 | gcc | 31937 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 a.i == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 24 | gcc | 31938 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 a.j == 14` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 25 | gcc | 31939 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 32 a[0] == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 26 | gcc | 31940 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 32 a[1] == 14` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 27 | gcc | 31941 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 43 a.i == 4` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 28 | gcc | 31942 | `FAIL: gcc.dg/guality/sra-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 43 a.j == 14` | guality-optimized-out | `<optimized out> != 4`（`.log`:100308） |
| 29 | gcc | 34144 | `FAIL: gcc.dg/sarif-output/bad-pragma.c bad-pragma.py::test_messages_have_embedded_url` | doc-url-versioned | `FAILED ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/sarif-output/bad-pragma.py::test_messages_have_embedded_urls`（`.log`:107570） |
| 30 | gcc1 | 33362 | `FAIL: gcc.dg/guality/pr43051-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 34 c == &a[0]` | guality-optimized-out | `<optimized out> != (struct S *) 0x404060 <a>`（`.log`:107532） |
| 31 | gcc1 | 33365 | `FAIL: gcc.dg/guality/pr43051-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 39 c == &a[0]` | guality-optimized-out | `<optimized out> != (struct S *) 0x404060 <a>`（`.log`:107532） |
| 32 | gcc1 | 34060 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s1.f == 5.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 33 | gcc1 | 34061 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s1.g == 6.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 34 | gcc1 | 34062 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:17 s2.f == 0.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 35 | gcc1 | 34064 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s1.f == 5.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 36 | gcc1 | 34065 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s1.g == 6.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 37 | gcc1 | 34066 | `FAIL: gcc.dg/guality/pr59776.c  -Og -DPREVENT_OPTIMIZATION  line pr59776.c:20 s2.f == 5.0` | guality-optimized-out | `<optimized out> != 5`（`.log`:112754） |
| 38 | gcc1 | 34284 | `FAIL: gcc.dg/guality/vla-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 sizeof (a) == 6` | guality-value-mismatch | `0 != 6`（`.log`:114475） |
| 39 | gcc2 | 29398 | `FAIL: gcc.dg/guality/loop-1.c   -O2  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:97279） |
| 40 | gcc2 | 29402 | `FAIL: gcc.dg/guality/loop-1.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-value-mismatch | `0 != 1`（`.log`:97305） |
| 41 | gcc2 | 29406 | `FAIL: gcc.dg/guality/loop-1.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 20 i == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:97336） |
| 42 | gcc2 | 29418 | `FAIL: gcc.dg/guality/loop-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 i == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:97424） |
| 43 | gcc2 | 29422 | `FAIL: gcc.dg/guality/loop-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 i == 1` | guality-optimized-out | `<optimized out> != 1`（`.log`:97450） |
| 44 | gcc2 | 29465 | `FAIL: gcc.dg/guality/pr54519-6.c   -Os  -DPREVENT_OPTIMIZATION  line 11 x == 2` | guality-optimized-out | `<optimized out> != 2`（`.log`:97700） |
| 45 | gcc2 | 29526 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98114） |
| 46 | gcc2 | 29532 | `FAIL: gcc.dg/guality/pr54693-2.c   -O3 -fomit-frame-pointer -funroll-loops -fpeel-loops -ftracer -finline-functions  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98158） |
| 47 | gcc2 | 29538 | `FAIL: gcc.dg/guality/pr54693-2.c   -O3 -g  -DPREVENT_OPTIMIZATION  line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98202） |
| 48 | gcc2 | 29556 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98337） |
| 49 | gcc2 | 29562 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 x == 10 - i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98382） |
| 50 | gcc2 | 29563 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 y == 20 - 2 * i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98382） |
| 51 | gcc2 | 29564 | `FAIL: gcc.dg/guality/pr54693-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 21 z == 30 - 3 * i` | guality-optimized-out | `<optimized out> != 10`（`.log`:98382） |
| 52 | gcc2 | 29943 | `FAIL: gcc.dg/guality/pr56154-1.c  -Og -DPREVENT_OPTIMIZATION  line pr56154-1.c:20 x.a == 6` | guality-value-mismatch | `4 != 6`（`.log`:101873） |
| 53 | gcc2 | 32666 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so  dg-regexp 13 not found: "during GIMPLE pass: crash_test"` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice.c:11: confused by earlier errors, bailing out`（`.log`:109778） |
| 54 | gcc2 | 32667 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so (test for excess errors)` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice.c:11: confused by earlier errors, bailing out`（`.log`:109778） |
| 55 | gcc2 | 32668 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c -fplugin=./crash_test_plugin.so  (test .sarif output for UTF-8-encoded parseable JSON)` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice.c:11: confused by earlier errors, bailing out`（`.log`:109778） |
| 56 | gcc2 | 32669 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-sarif.py::test_execution_faile` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice-sarif.py::test_execution_failed`（`.log`:109797） |
| 57 | gcc2 | 32670 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-sarif.py::test_notificatio` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice-sarif.py::test_execution_failed`（`.log`:109797） |
| 58 | gcc2 | 32671 | `FAIL: gcc.dg/plugin/crash-test-nested-ice.c crash-test-nested-ice-html.py::test_result` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-ice-html.py::test_results`（`.log`:109813） |
| 59 | gcc2 | 32674 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c -fplugin=./crash_test_plugin.so  dg-regexp 13 not found: "during GIMPLE pass: crash_test"` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null.c:11: confused by earlier errors, bailing out`（`.log`:109823） |
| 60 | gcc2 | 32675 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c -fplugin=./crash_test_plugin.so (test for excess errors)` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null.c:11: confused by earlier errors, bailing out`（`.log`:109823） |
| 61 | gcc2 | 32676 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c -fplugin=./crash_test_plugin.so  (test .sarif output for UTF-8-encoded parseable JSON)` | plugin-ice-suppressed-by-release-build | `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null.c:11: confused by earlier errors, bailing out`（`.log`:109823） |
| 62 | gcc2 | 32677 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c crash-test-nested-write-through-null-sarif.py::test_execution_faile` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null-sarif.py::test_notification`（`.log`:109843） |
| 63 | gcc2 | 32678 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c crash-test-nested-write-through-null-sarif.py::test_notificatio` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null-sarif.py::test_notification`（`.log`:109843） |
| 64 | gcc2 | 32679 | `FAIL: gcc.dg/plugin/crash-test-nested-write-through-null.c crash-test-nested-write-through-null-html.py::test_result` | artifact-missing-downstream-of-ice-suppression | `ERROR ../../../../gcc-16.2.0/gcc/testsuite/gcc.dg/plugin/crash-test-nested-write-through-null-sarif.py::test_notification`（`.log`:109843） |
| 65 | gcc3 | 30993 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:94318） |
| 66 | gcc3 | 30994 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 25`（`.log`:94318） |
| 67 | gcc3 | 30996 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 25`（`.log`:94318） |
| 68 | gcc3 | 30997 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 25`（`.log`:94318） |
| 69 | gcc3 | 31001 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:94393） |
| 70 | gcc3 | 31002 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 25`（`.log`:94393） |
| 71 | gcc3 | 31004 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 25`（`.log`:94393） |
| 72 | gcc3 | 31005 | `FAIL: gcc.dg/guality/pr54519-1.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 25`（`.log`:94393） |
| 73 | gcc3 | 31039 | `FAIL: gcc.dg/guality/pr54519-2.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:94672） |
| 74 | gcc3 | 31044 | `FAIL: gcc.dg/guality/pr54519-2.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:94711） |
| 75 | gcc3 | 31097 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95128） |
| 76 | gcc3 | 31098 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 25`（`.log`:95128） |
| 77 | gcc3 | 31100 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 25`（`.log`:95128） |
| 78 | gcc3 | 31101 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 25`（`.log`:95128） |
| 79 | gcc3 | 31105 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95197） |
| 80 | gcc3 | 31106 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 20 z == 6` | guality-optimized-out | `<optimized out> != 25`（`.log`:95197） |
| 81 | gcc3 | 31108 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 y == 117` | guality-optimized-out | `<optimized out> != 25`（`.log`:95197） |
| 82 | gcc3 | 31109 | `FAIL: gcc.dg/guality/pr54519-3.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 23 z == 8` | guality-optimized-out | `<optimized out> != 25`（`.log`:95197） |
| 83 | gcc3 | 31143 | `FAIL: gcc.dg/guality/pr54519-4.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95481） |
| 84 | gcc3 | 31148 | `FAIL: gcc.dg/guality/pr54519-4.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95516） |
| 85 | gcc3 | 31183 | `FAIL: gcc.dg/guality/pr54519-5.c   -O2 -flto -fno-use-linker-plugin -flto-partition=none  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95759） |
| 86 | gcc3 | 31188 | `FAIL: gcc.dg/guality/pr54519-5.c   -O2 -flto -fuse-linker-plugin -fno-fat-lto-objects  -DPREVENT_OPTIMIZATION line 17 y == 25` | guality-optimized-out | `<optimized out> != 25`（`.log`:95794） |

```
TABLE_ROWS=86 UNMATCHED=0
CLASS artifact-missing-downstream-of-ice-suppression 6
CLASS doc-url-versioned                             1
CLASS guality-optimized-out                         68
CLASS guality-value-mismatch                        5
CLASS plugin-ice-suppressed-by-release-build        6
SHARD gcc   sum_PASS=47499 sum_FAIL=29 log_FAIL=29
SHARD gcc1  sum_PASS=52320 sum_FAIL=9  log_FAIL=9
SHARD gcc2  sum_PASS=47384 sum_FAIL=26 log_FAIL=212
SHARD gcc3  sum_PASS=48395 sum_FAIL=22 log_FAIL=22
```
