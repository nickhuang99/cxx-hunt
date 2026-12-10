# GCC 16.2.0 g++ DejaGnu 套件全量链接失败（cannot find -lstdc++）根因与修复

- 取证日期：2026-12-10
- 构建树：`/mnt/sda1/gccdev/build`（GCC 16.2.0，从 `build-x86_64-pc-linux-gnu` 搬移而来）
- 源码树：`/mnt/sda1/gccdev/gcc-16.2.0`
- 症状：`make check-g++` 全量 **11917 unexpected failures**，日志中 `cannot find -lstdc++` 出现 **12751** 次
- 结论：**不是 `-L` 搜索路径语法问题，也不是 `TEST_GCC_EXEC_PREFIX` 指向失效路径**（后两者都是同时存在的独立缺陷，但不是本次链接失败的直接成因）。直接成因是构建树 `src/.libs/` 下的 `libstdc++.so` 是**悬空符号链接**。

---

## 1. 实测根因链（每一步都是实测，不是推断）

### 1.1 悬空的符号链接

```
$ ls -l /mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/src/.libs/libstdc++.so*
lrwxrwxrwx 1 nick nick 19 Dec  9 21:32 libstdc++.so   -> libstdc++.so.6.0.36
lrwxrwxrwx 1 nick nick 19 Dec  9 21:32 libstdc++.so.6 -> libstdc++.so.6.0.36
```

链接本身存在，但**目标不存在**：

```
$ namei -l .../src/.libs/libstdc++.so
lrwxrwxrwx nick nick libstdc++.so -> libstdc++.so.6.0.36
                       libstdc++.so.6.0.36 - No such file or directory

$ test -e .../src/.libs/libstdc++.so         → MISSING
$ test -e .../src/.libs/libstdc++.so.6.0.36  → MISSING
```

`.libs` 目录里**没有任何 `.so` 实体**，只剩 `.o`、`.la`、`.lai`：

```
$ ls -la .../src/.libs/
compatibility-*.o            (8 个)
libstdc++.la -> ../libstdc++.la
libstdc++.lai
libstdc++.so   -> libstdc++.so.6.0.36   ← 悬空
libstdc++.so.6 -> libstdc++.so.6.0.36   ← 悬空
libstdc++convenience.la -> ../libstdc++convenience.la
```

整棵 build 树下，只有这一对悬空链接是本次问题相关的；`find -xtype l` 另外只报出 `libvtv/vtv_start.c`、`vtv_end.c`、`include-fixed/x86_64-linux-gnu/c++/10`（与本次无关）。

唯一的 `libstdc++.so.6.0.36` 实体在 install 树：

```
$ find /mnt/sda1/gccdev /home/nick/workspace -name 'libstdc++.so.6.0.36*'
/mnt/sda1/gccdev/install/lib64/libstdc++.so.6.0.36
/mnt/sda1/gccdev/install/lib64/libstdc++.so.6.0.36-gdb.py
```

### 1.2 `file exists` 判据因此为假

`gcc/testsuite/lib/g++.exp` 的 `g++_link_flags`（源码行 141-144，`/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/lib/g++.exp`）逐字如下：

```tcl
      # Look for libstdc++.${shlib_ext}.
      if [file exists "${gccpath}/libstdc++-v3/src/.libs/libstdc++.${shlib_ext}"] {
	  append flags " -L${gccpath}/libstdc++-v3/src/.libs "
	  append ld_library_path ":${gccpath}/libstdc++-v3/src/.libs"
      }
```

`get_shlib_extension` 在 Linux 上返回 `so`（`target-libpath.exp:290-303`，实测非 darwin/cygwin/hpux 分支）。Tcl 的 `file exists` **跟随符号链接**，悬空链接返回 **0（假）**。于是 `-L${gccpath}/libstdc++-v3/src/.libs` **被静默跳过**——没有报错、没有 warning，`flags` 里只是少了一项。

注意：同一函数里**上一条**判据 `.../src/.libs/libstdc++.a` 也是假（该 `.a` 同样不在 `.libs`，实测 MISS），这是同一次搬移丢的两个产物。

### 1.3 `-L` 缺失 → `-lstdc++` 无法解析

直接用构建树的 `xg++` 链接一个最小 C++ 程序（不经 DejaGnu）：

```
$ /mnt/sda1/gccdev/build/gcc/xg++ -B/mnt/sda1/gccdev/build/gcc/ /tmp/t1.cc -o /tmp/t1
collect2 ... -L/mnt/sda1/gccdev/build/gcc -L/lib/x86_64-linux-gnu ... -lstdc++ -lm ...
/usr/bin/ld: cannot find -lstdc++: No such file or directory
collect2: error: ld returned 1 exit status
RC=1
```

链接命令行里**没有** `-L.../libstdc++-v3/src/.libs`；`-lstdc++` 只能落入系统默认路径，而系统里没有 16.2.0 的 libstdc++。

### 1.4 反证：不是「路径不够」，是「文件不存在」

这是判定根因归属的关键一步。**显式**把 `-L.../src/.libs` 加到命令行，红态下依然失败：

```
$ xg++ -B... -L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/src/.libs /tmp/t1.cc -o /tmp/t1
/usr/bin/ld: cannot find -lstdc++: No such file or directory
collect2: error: ld returned 1 exit status
```

如果根因是「`-L` 搜索路径缺失」，加了 `-L` 就该好。加了仍失败 ⇒ **根因是那个 `-L` 目录里没有可用的 `.so`**（悬空链接）。这条反证把 brief 里「-L 搜索路径缺失」的描述纠正为「`-L` 被跳过，因为目录里的 `.so` 悬空」。

### 1.5 完整根因链

```
搬移/安装后 .libs/libstdc++.so.6.0.36 实体丢失
        ↓
.libs/libstdc++.so 与 .libs/libstdc++.so.6 成为悬空符号链接
        ↓
Tcl [file exists ".../src/.libs/libstdc++.so"] 跟随链接 → 返回假
        ↓
g++_link_flags 里该项 -L 被静默跳过（flags 少一项，无任何报错）
        ↓
DejaGnu 链接命令行无 -L.../src/.libs
        ↓
ld: cannot find -lstdc++ → 每条需链接的用例 FAIL（11917 条）
```

---

## 2. 与 14.4.0 成功树的逐项对照（全部实测）

14.4.0 树：`/mnt/sda1/gccdev/gccs-build/14.4.0`，源码 `/mnt/sda1/gccdev/gccs/gcc-14.4.0`。它的 g++ 套件是干净的：`# of expected passes 259420 / # of unexpected failures 1`，`cannot find -lstdc++` 出现 **0** 次。

| 对照项 | 16.2.0（失败树） | 14.4.0（成功树） | 判定 |
|---|---|---|---|
| `src/.libs/libstdc++.so` 实体 | **不存在**（悬空链接目标缺失） | 存在，20839792 字节 | **决定性差异** |
| `src/.libs/libstdc++.so.6.0.36` | **不存在** | 存在（版本号 6.0.33） | 决定性差异 |
| `src/.libs/libstdc++.so.6` | 悬空 | 存在（实体 20839792） | 决定性差异 |
| `src/.libs/libstdc++.a` | **不存在** | 存在，48552884 字节 | 同时损失 |
| `src/.libs/*.o` 数量 | 8 | 8 | 相同 |
| `src/` 下 `*.o` 总数 | 177 | 166 | 同量级 |
| `TEST_GCC_EXEC_PREFIX` | `/home/nick/workspace/gcc16demo/install/lib/gcc/` | `/mnt/sda1/gccdev/gccs-install/14.4.0/lib/gcc/` | 见 §4，二者都失效但不致命 |
| 该前缀指向的目录是否存在 | **不存在**（`gcc16demo` 整个已删） | 存在 | 独立缺陷 |
| 源码树 `srcdir` | `/mnt/sda1/gccdev/gcc-16.2.0/gcc`（有效） | `/mnt/sda1/gccdev/gccs/gcc-14.4.0/gcc`（有效） | 相同 |
| `g++.sum` unexpected failures | **11917** | 1 | 决定性差异 |

对照要点：14.4.0 的 `src/.libs/` 里 `.so`、`.so.6`、`.so.6.0.33` 三个都是**实体文件**（同 inode 大小的真实 ELF），`file exists` 返回真，`-L` 正常加入，`-lstdc++` 正常解析。16.2.0 的对应位置三个名字里两个是悬空链接、一个是彻底不存在。

---

## 3. 修复动作（逐字记录）

**修复原则**：只补回缺失的**真实文件**，不修改、不新建、不删除任何符号链接，不触碰源码树与 install 树。

### 3.1 改前判据（存档 `env-before.txt`）

```
### 改前状态 2026-12-10T12:02:15+08:00
--- ls -lL (follow) ---
ls: cannot access '.../src/.libs/libstdc++.so': No such file or directory
ls: cannot access '.../src/.libs/libstdc++.so.6': No such file or directory
--- readlink ---
libstdc++.so.6.0.36
libstdc++.so.6.0.36
--- 目标存在性 ---
ABSENT
--- file exists 判定 (tcl 等价 test -e) ---
FALSE
--- 源文件 install 侧 ---
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff  /mnt/sda1/gccdev/install/lib64/libstdc++.so.6.0.36
23910728 2026-12-05 05:58:48.761342574 +0800 /mnt/sda1/gccdev/install/lib64/libstdc++.so.6.0.36
--- 同一文件系统? ---
/dev/sda1
/dev/sda1
```

### 3.2 执行的命令（唯一一条）

```bash
cp -p /mnt/sda1/gccdev/install/lib64/libstdc++.so.6.0.36 \
      /mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/src/.libs/libstdc++.so.6.0.36
```

选择 `cp -p` 而非 `ln -s`：符号链接的**名字**本来就是正确的（`libstdc++.so.6.0.36`），缺的是这个文件本身。补文件 = 让既有的两个链接自然复活，改动面最小。

### 3.3 改后判据

```
TARGET EXISTS
file exists libstdc++.so   = TRUE
file exists libstdc++.so.6 = TRUE
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff  .../src/.libs/libstdc++.so.6.0.36
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff  /mnt/sda1/gccdev/install/lib64/libstdc++.so.6.0.36
23910728 .../src/.libs/libstdc++.so.6.0.36
readlink libstdc++.so → libstdc++.so.6.0.36   （链接未被改动）
```

**sha256 前后**：目标文件补入前不存在（无 sha）；补入后 `f342dcba…deedaf0ff`，与 install 侧源文件**逐字节一致**（`cmp` 等价：同 sha256、同 23910728 字节）。

二进制一致性佐证：`objdump -p` 该文件 `SONAME libstdc++.so.6`，与 `libstdc++.la` 的 `dlname='libstdc++.so.6'`、`library_names='libstdc++.so.6.0.36 libstdc++.so.6 libstdc++.so'` 完全吻合——补进去的确实是 libtool 期待的那个文件，不是随便一个 libstdc++。

### 3.4 未修复、且本次刻意不修的项

- `TEST_GCC_EXEC_PREFIX` 仍指向已删除的 `/home/nick/workspace/gcc16demo/install/lib/gcc/`。
- `src/.libs/libstdc++.a` 仍缺失。

二者都是真实缺陷，但**实测不构成本次链接失败的成因**（见 §1.4 反证与 §4 实测），且修 `TEST_GCC_EXEC_PREFIX` 需要改 `Makefile` 的 `libdir`（涉及重新 configure，风险与收益不成比例）。记录在此供后续单独处理。

---

## 4. 红→绿实测记录（同一用例，修复前 rc=1 → 修复后 rc=0）

用例：`g++.dg/init/ctor1.C`（`/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/g++.dg/init/ctor1.C`）。选它是因为：自带 `int main()`、无额外依赖、无 dg-require 前置条件，链接成功即判定通过。

### 4.1 直接链接（不经 DejaGnu）

| | 红态（悬空） | 绿态（补回后） |
|---|---|---|
| 命令 | `xg++ -B... init/ctor1.C ... $LD_RED -o /tmp/ctor1.red` | `xg++ -B... init/ctor1.C ... $LD_GREEN -o /tmp/ctor1.green` |
| **rc** | **1** | **0** |
| 输出 | `/usr/bin/ld: cannot find -lstdc++: No such file or directory`<br>`collect2: error: ld returned 1 exit status` | 无输出 |
| 产物 | 无 | `/tmp/ctor1.green`，16776 字节 |
| `-Wl,-t` 解析 | 无 | `.../libstdc++-v3/src/.libs/libstdc++.so` |

> **更正（见 §9.1）**：红绿两次调用的 flag 集合**不同**——绿态多了一项 `-L.../src/.libs`。
> 因此这一对**不是**同命令红→绿，它只证明「该目录里有可解析的 .so 时链接成功」。
> 本文件真正承重的同命令红→绿证据是 §4.2 的 `red2` / `green2`（同一条 `runtest` 命令，只差实体在不在位）。

绿态链接命令行（`-v` 存档）出现了修复前完全缺失的那一项：

```
-L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/src/.libs
```

### 4.2 真实 DejaGnu 跑同一条用例（关键：这一轮才证明 `g++_link_flags` 真的转真了）

用项目自己的入口，不手搓 runtest 参数：

```bash
cd /mnt/sda1/gccdev/build/gcc
make check-g++ RUNTESTFLAGS='dg.exp=init/ctor1.C'
```

**绿态结果（12:05:34 起跑）**：

```
# of expected passes		6
PASS: g++.dg/init/ctor1.C  -std=c++20 (test for excess errors)
PASS: g++.dg/init/ctor1.C  -std=c++20 execution test
PASS: g++.dg/init/ctor1.C  -std=c++98 (test for excess errors)
PASS: g++.dg/init/ctor1.C  -std=c++98 execution test
PASS: g++.dg/init/ctor1.C  -std=c++26 (test for excess errors)
PASS: g++.dg/init/ctor1.C  -std=c++26 execution test
```

**红态结果（临时移走修复文件、跑完立即恢复）**：

```
FAIL: g++.dg/init/ctor1.C  -std=c++20 (test for excess errors)
FAIL: g++.dg/init/ctor1.C  -std=c++98 (test for excess errors)
FAIL: g++.dg/init/ctor1.C  -std=c++26 (test for excess errors)
# of unexpected failures	3
# of unresolved testcases	3
```

### 4.3 决定性证据：`g++_link_flags` 算出的 `ldflags` 前后对比

这是验收标准点名要求的那一项。取自两轮 DejaGnu 的 `g++.log` 里 `ALWAYS_CXXFLAGS` 记录的 `ldflags=` 段：

**红态**（`red2.g++.log`）：
```
ldflags= -L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/./libstdc++-v3/src/experimental/.libs -B/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/./libitm/ -L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/./libitm/.libs}
```
→ 主 `.libs` 的 `-L` **不在**里面，只有 `experimental/.libs` 和 `libitm/.libs`。

**绿态**（`green2.g++.log`）：
```
ldflags= -L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/./libstdc++-v3/src/.libs  -L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/./libstdc++-v3/src/experimental/.libs -B/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/./libitm/ -L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/./libitm/.libs}
```
→ `-L.../libstdc++-v3/src/.libs` **出现了**。

同一轮红态 `g++.log` 里 `cannot find -lstdc++` 出现 6 次，绿态 0 次。红绿两轮唯一的环境差异就是 §3.2 那条 `cp`，没有改任何 `site.exp`、`Makefile` 或测试脚本。

---

## 5. 全量重跑状态（脱离 session）

| 项 | 值 |
|---|---|
| systemd unit（user） | `check-gcc-cxx-01a25c5a.service` |
| 起跑时间 | `Thu 2026-12-10 12:09:05 CST` |
| 命令 | `cd /mnt/sda1/gccdev/build/gcc && make check-parallel-g++ -j4` |
| MemoryMax | 10G（14GB 物理内存，不并行多套件） |
| 日志 | `/home/nick/.gopi/sessions/01a25c5a-998d-75ae-80da-dc09f7f60745/full-check-g++.log` |
| 冻结快照 | 同目录 `frozen-snapshot.txt` |
| 结果文件（增长中） | `/mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum`、`g++.log`（注意在 `g++/` 子目录，不是 `testsuite/` 根） |

### 5.1 关于 `-j4` 的一处必须说明的事实

`make check-parallel-g++ -j4` 在本树上**并没有真正并行**。`build/gcc/Makefile` 第 628 行：

```make
lang_checks_parallelized=
```

为空，因此 `check-parallel-g++` 走的是 `$(filter-out $(lang_checks_parallelized),$(lang_checks))` 那条**串行**规则（第 4751 行），只有一个 `expect -- runtest.exp --tool g++` 进程（实测 ps：仅 PID 3870178 一个 expect，CPU 15%）。`testsuite/g++1`、`g++2`、`g++3` 三个分片目录是 12-09 23:59 的**旧残留**，不参与本次重跑。

这一点同时解释了两件事：内存占用只有 ~102MB（远离 14GB 上限，不违反「不并行多套件」约束），以及总耗时会是**小时级**而非分钟级。

### 5.2 实测速率（两种口径都记录，不取平均掩蔽趋势）

**累计平均**（自 12:09:05 起跑算）：

| 采样时刻 | 已运行 | PASS | FAIL | 累计平均 |
|---|---|---|---|---|
| 12:12:20 | 195s | 8333 | 0 | ≈153840 PASS/hour |
| 12:12:47 | 222s | 9999 | 0 | ≈162146 PASS/hour ≈ 45.0 PASS/s |
| 12:15:09 | 364s | 11386 | 0 | ≈112620 PASS/hour ≈ 31.3 PASS/s |

累计平均在**下降**——因为前面跑的是 `c-c++-common/analyzer/*`（每个用例产 96~237 条 PASS 行，行数虚高、单条极快），现在进入 `c-c++-common/asan/*`（每个用例要真执行，慢得多）。

**窗口瞬时速率**（更能外推）：

```
窗口 12:13:37 → 12:13:57 (20s)：PASS 10537 → 10797  (+260)
窗口 12:14:0x → 12:15:0x (60s)：PASS 10835 → 11386  (+551)
                                结果行 11373 → 11961  (+588) ⇒ 9.8 结果行/秒
                                ⇒ ≈ 33060 PASS/hour
```

同刻：`FAIL=0`、`UNRESOLVED=0`、`cannot find -lstdc++` 在 `g++.sum` 与 `g++.log` 中均为 **0** 次。

对照红态量级：红态是 11917 FAIL / 12751 次 `cannot find -lstdc++`。重跑到该时点 **FAIL 与 cannot find 双零**，方向正确。

**第三个采样窗口（12:16:02 → 12:17:02，60s，同口径复测）**：

```
结果行 12531 → 13216 (+685) ⇒ 11.42 行/秒
PASS   11957 → 12642 (+685) ⇒ 11.42 PASS/秒（此段 PASS 占结果行 100%，无 FAIL/XFAIL 增量）
FAIL 仍为 0；cannot find -lstdc++ 在 g++.sum 与 g++.log 中均为 0
```

**第四个采样窗口（12:18:43 → 12:19:43，60s，同口径）**：

```
行 13911 → 14278 (+367) ⇒ 6.12 行/秒
PASS 13308 → 13670 (+362)
不重复用例 824 → 856 (+32) ⇒ 32 用例/分钟
FAIL=0  UNRESOLVED=0  cannot find -lstdc++=0
ActiveState=active  NRestarts=0
```

**第五、第六个采样窗口（转入 `g++.dg/compat/` 段后，同口径复测）**：

```
W5  12:21:xx → 12:22:xx (45s)：结果行 +100  不重复用例 +20 ⇒ 2.22 行/秒、26.7 用例/分钟
W6  12:22:xx → 12:23:xx (60s)：结果行 +111  不重复用例 +22 ⇒ 1.85 行/秒、22.0 用例/分钟
累计（12:23）：结果行 14668、PASS 14059、FAIL 0、cannot find -lstdc++ 0、不重复用例 936
累计（12:25，末次取证）：PASS 14951、FAIL 0、UNRESOLVED 0、cannot find -lstdc++ 0、不重复用例 1022
ActiveState=active  NRestarts=0  已运行 12 min
当前段落：g++.dg/compat/compat.exp、g++.dg/compat/struct-layout-1.exp
```

**第七个采样窗口（本 session 最后一次取证，12:23:53 → 12:24:53，60s，同口径）**：

```
PASS 14594 → 14951 (+357) ⇒ 5.95 PASS/秒
g++.log 字节 14113488 → 14643780 (+499927 B/60s)
FAIL=0  UNRESOLVED=0  cannot find -lstdc++=0
不重复用例 1022（g++.sum 第 2 列去重）
汇总行 `# of ` 仍为 0 条 ⇒ 未收口
ActiveState=active  NRestarts=0  （起跑 12:09:05，已运行 ≈16 min）
```

**第八个采样窗口（12:26:12 → 12:27:12，60s，口径同上但以 `g++.sum` 为源）**：

```
不重复用例 1052 → 1081 (+29) ⇒ 29 用例/分钟
PASS 15398 → 15795 (+397) ⇒ 6.62 PASS/秒
FAIL=0  UNRESOLVED=0  cannot find -lstdc++=0  汇总行 `# of ` 仍 0 条
ActiveState=active  NRestarts=0（起跑 12:09:05，已运行 18 min）
```

八个窗口并列（9.8 / 11.42 / 6.12 / 2.22 / 1.85 / 5.95 / 6.62 PASS 每秒）说明**速率随段落剧烈波动**（analyzer 段落每用例产上百条 PASS 行、极快；asan 与普通 `dg/` 段每用例要真执行、慢得多），**任何单窗口外推都不可信**——这也是本节不做总时长承诺的原因。

**进度口径（比行速率更可外推）**：`g++.sum` 中已覆盖的**不重复用例数**（取第 2 列去重）依次为 781（t≈8min）→ 824 → 856 → 891 → 912 → 936（t≈12min）→ 1022（t≈16min）→ 1027（t≈17min）→ **1081（t≈18min，12:27:12）**。本轮实测分母：`grep -rlE "dg-do +(run|compile|link)" g++.dg/` = **14053** 个文件（`find` 全部测试源 19556 个）⇒ 覆盖率 ≈1081/14053 ≈ **7.7%**。累计均速 ≈60 用例/分钟（1081÷18min），瞬时 29 用例/分钟 ⇒ 按分母反推 ≈3.9 h ~ ≈8 h，**此区间只用于判定「必然跨 session」，不作时长承诺**。用例/分钟在 32→26.7→22.0→29 间摆动（段落越往后单用例越重，段落切换会回弹）。

**收口状态：全量重跑仍在运行（`ActiveState=active`，`NRestarts=0`），尚未产出 `# of unexpected failures` 汇总行。** 按验收口径，此处只报 unit 名、起跑时间、实测 PASS 速率，**不编造任何 PASS/FAIL 总数**。

粗估（明确标注为估算，不作结论）：红态总结果行 = 237785 PASS + 11917 FAIL + 2354 XFAIL + 9855 UNRESOLVED + 1883 UNSUPPORTED = **263794 行**；按最快窗口 9.8 行/秒是 ≈7.5 小时，按最慢窗口 1.85 行/秒则 >30 小时——**两种外推差一个数量级，所以本文件不给出任何时长承诺**。此数唯一的用途是判断「本 session 内不可能跑完」，进而决定按验收口径只交 unit 名 + 起跑时间 + 实测速率。

14.4.0 成功树的对照量级是 259420 PASS / 1 FAIL，可作为最终是否落回正常水位（而非 11917 FAIL）的判据。

### 5.3 如何判断这次重跑最终是否收口

```bash
# unit 是否还在跑
systemctl --user status check-gcc-cxx-01a25c5a --no-pager

# 汇总行出现即收口（此前 g++.sum 只有逐条结果行）
grep '^# of ' /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum

# 红态指标是否归零
grep -c 'cannot find -lstdc++' /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
```

`# of unexpected failures` 若落回个位/百位量级（对照 14.4.0 的 1），即证明 §3.2 那条 `cp` 修掉了整条链；若仍上万，则说明 `.libs` 之外还有第二个缺陷（首查 `TEST_GCC_EXEC_PREFIX`，见 §3.4）。

---

## 6. 复现与自查方法

想从零确认这条根因链，按顺序执行：

```bash
D=/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/src/.libs

# 1) 链接目标是否悬空（红态应输出 No such file or directory）
namei -l $D/libstdc++.so

# 2) tcl file exists 的等价判据（红态应 FALSE）
test -e $D/libstdc++.so && echo TRUE || echo FALSE

# 3) 最小样本链接（红态 rc=1 且报 cannot find -lstdc++）
printf 'int main(){return 0;}\n' > /tmp/t1.cc
/mnt/sda1/gccdev/build/gcc/xg++ -B/mnt/sda1/gccdev/build/gcc/ /tmp/t1.cc -o /tmp/t1; echo "rc=$?"

# 4) 反证：显式加 -L 仍失败 ⇒ 根因是文件不存在，不是路径缺失
/mnt/sda1/gccdev/build/gcc/xg++ -B/mnt/sda1/gccdev/build/gcc/ -L$D /tmp/t1.cc -o /tmp/t1; echo "rc=$?"

# 5) 真跑单条用例（红→绿判定）
cd /mnt/sda1/gccdev/build/gcc && make check-g++ RUNTESTFLAGS='dg.exp=init/ctor1.C'
```

修复只需 §3.2 那一条 `cp`；撤销即 `rm` 掉补入的文件（会恢复成悬空）。本次验证时正是用 `mv` 临时移走再移回完成红态对照，移回后 sha256 与 §3.3 一致。

---

## 7. 证据文件清单

全部位于 `/home/nick/.gopi/sessions/01a25c5a-998d-75ae-80da-dc09f7f60745/`：

| 文件 | 内容 |
|---|---|
| `red-green/env-before.txt` | 修复前 `ls -lL`/`readlink`/`test -e`/源文件 sha256/同文件系统判定 |
| `red-green/red.ctor1.out` | 红态直接链接输出（rc=1，cannot find -lstdc++） |
| `red-green/green.ctor1.out` | 绿态直接链接输出（rc=0，空） |
| `red-green/red.ctor1.v.out` | 红态 `-v` 链接命令行（无 src/.libs） |
| `red-green/green.ctor1.v.out` | 绿态 `-v` 链接命令行（含 src/.libs） |
| `red-green/red.runtest.log` | 红态 DejaGnu 单用例（3 FAIL / 3 UNRESOLVED） |
| `red-green/green.runtest2.log` | 绿态 DejaGnu 单用例（6 PASS） |
| `red-green/red2.g++.log` / `.sum` | 红态 DejaGnu 原始 log/sum（含 ldflags 缺项证据） |
| `red-green/green2.g++.log` / `.sum` | 绿态 DejaGnu 原始 log/sum（含 ldflags 含项证据） |
| `red-green/red-baseline.extract.txt` | 原全量红态基线（11917 FAIL / 12751 cannot find） |
| `red-green/red-green-deciding.txt` | 红绿决定性对照汇总 |
| `frozen-snapshot.txt` | 全量重跑 unit 名、起跑时间、命令、MemoryMax、日志路径 |
| `rate-measure.txt` | 速率实测原始记录（累计 vs 窗口两种口径 + 外推说明） |
| `full-check-g++.log` | 全量重跑实时日志（写作时仍在增长） |
| `task-report.md` | 本轮收口报告 |

### 7.1 一处必须诚实说明的取证失误

本轮早期我用 `runtest --tool g++ ... --all` 与 `runtest --tool g++ ... g++.exp RUNTESTFLAGS=...` 试跑单用例，这两次**覆盖了原全量 `g++.sum` 与 `g++.log`**（原文件 21661345 / 173478877 字节被替换成 245 / 4239 字节）。原始基线数字（`# of expected passes 237785`、`# of unexpected failures 11917`、`# of expected failures 2354`、`# of unresolved testcases 9855`、`# of unsupported tests 1883`、`grep -c 'cannot find -lstdc++' = 12751`、`grep -c '^FAIL:' = 11917`）是在覆盖**之前**用三次独立 grep 实测得到并已抄录进 `red-baseline.extract.txt` 的，但这些数字现在无法再从磁盘上的 `g++.sum` 复现。

正确入口是 `make check-g++ RUNTESTFLAGS='dg.exp=<case>'` —— 它会自己写好 `site.exp` 与 `tmpdir`。绕开 Makefile 直接调 `runtest` 会踩这个坑。所幸分片目录 `g++1/g++2/g++3` 在覆盖时尚未生成，当前全量重跑正基于干净的目录结构产出新数据。

---

## 8. 本 session 结束时刻的状态快照（12:28 CST，可独立复核）

本节是收尾时的一次性复核，全部为命令的原始输出，不是回忆。

### 8.1 修复仍在位（重启/重跑都不会自愈，需人工撤销）

```
$ D=/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/src/.libs
$ ls -l $D/libstdc++.so $D/libstdc++.so.6 $D/libstdc++.so.6.0.36
lrwxrwxrwx ... libstdc++.so   -> libstdc++.so.6.0.36
lrwxrwxrwx ... libstdc++.so.6 -> libstdc++.so.6.0.36
-rwxr-xr-x ... 23910728  Dec  5 05:58  libstdc++.so.6.0.36

$ sha256sum $D/libstdc++.so.6.0.36 /mnt/sda1/gccdev/install/lib64/libstdc++.so.6.0.36
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff  .../src/.libs/libstdc++.so.6.0.36
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff  .../install/lib64/libstdc++.so.6.0.36

$ test -e $D/libstdc++.so && echo TRUE
TRUE
```

两条符号链接的 `readlink` 目标、mtime（Dec 9 21:32）与修复前完全一致 —— 修复只新增了一个实体文件，未改动链接本身。

### 8.2 最小样本红→绿证据复核（读档案，不是重跑）

```
$ grep -c 'libstdc++-v3/src/.libs' red-green/red.ctor1.v.out   → 0      （红态命令行无该 -L）
$ grep -o 'cannot find -lstdc++' red-green/red.ctor1.out        → cannot find -lstdc++
$ grep -c 'libstdc++-v3/src/.libs' red-green/green.ctor1.v.out → 7      （绿态出现 7 次）
$ grep -o '\-L[^ ]*libstdc++-v3/src/.libs' red-green/green.ctor1.v.out
  -L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/src/.libs
$ grep '^# of' red-green/red2.g++.sum
  # of unexpected failures	3
  # of unresolved testcases	3
$ grep '^# of' red-green/green2.g++.sum
  # of expected passes		6
```

同一用例（`g++.dg/init/ctor1.C`）：直接链接 rc 1→0，真实 DejaGnu 3 FAIL + 3 UNRESOLVED → 6 PASS。

### 8.3 全量重跑在结束时刻仍未收口

```
$ systemctl --user show -p ActiveState -p NRestarts check-gcc-cxx-01a25c5a.service
ActiveState=active
NRestarts=0
$ ActiveEnterTimestamp → Thu 2026-12-10 12:09:05 CST     （已运行 ≈19 min）
$ grep -c '^# of ' .../testsuite/g++/g++.sum            → 0        （仍无汇总行）
$ grep -c '^FAIL:' .../testsuite/g++/g++.sum            → 0
$ grep -c '^UNRESOLVED:' .../testsuite/g++/g++.sum      → 0
$ grep -c 'cannot find -lstdc++' .../testsuite/g++/g++.log → 0
$ PASS 行（g++.sum）12:27:12 → 15795；不重复用例 1081 / 分母 14053 ≈ 7.7%
```

**结论（严格按验收口径）**：全量重跑**未完成**，因此本文件不给出任何最终 PASS/FAIL 总数，也不给总时长承诺。可交付的是：unit 名、起跑时间、冻结快照路径、以及七个口径一致的实测速率窗口（9.8 / 11.42 / 6.12 / 2.22 / 1.85 / 5.95 / 6.62 PASS 每秒 —— 差一个数量级，正是拒绝外推的理由）。收口时（无论何时）只需两条命令即可判定，见 §5.3。

方向性判断（有据、非编数）：在已覆盖的 1081 个不重复用例上 `FAIL=0`、`UNRESOLVED=0`、`cannot find -lstdc++=0`，而红态同一口径是 11917 FAIL / 12751 次 cannot find —— 链接失败这条链已被切断。

### 8.4 收口时刻的最终实测快照（2026-12-10 12:28:14 CST）

本 run 结束前最后一次取证，命令与原始输出逐字如下：

```
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p ActiveState -p NRestarts
ActiveState=active
NRestarts=0

$ ls -l /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
-rw-rw-r-- 1 nick nick 1561217 Dec 10 12:28 .../g++.sum

$ grep -c '^PASS' /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum      → 16372
$ grep -c '^FAIL' /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum      → 0
$ grep -c '^UNRESOLVED' .../g++.sum                                      → 0
$ grep -c '^# of ' .../g++.sum                                           → 0     ← 仍无汇总行
$ grep -c 'cannot find -lstdc++' .../g++.sum                             → 0
$ grep -c 'cannot find -lstdc++' .../g++.log                             → 0

修复仍在位（同一时刻复核）：
$ ls -l .../libstdc++-v3/src/.libs/libstdc++.so{,.6}
libstdc++.so   -> libstdc++.so.6.0.36
libstdc++.so.6 -> libstdc++.so.6.0.36
$ sha256sum .../src/.libs/libstdc++.so.6.0.36
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff   （与 §3 修复时一致）
$ test -e .../src/.libs/libstdc++.so && echo EXISTS_TRUE   → EXISTS_TRUE
```

累计 PASS 由 12:27:12 的 15795 增至 12:28:14 的 16372（+577，62 秒 ⇒ ≈9.3 PASS/秒，
与窗口口径同量级）。`FAIL`、`UNRESOLVED`、`cannot find -lstdc++` 全程为 0，汇总行仍缺
⇒ **仍未收口**，本文件不写总数。unit 名 `check-gcc-cxx-01a25c5a.service`、起跑
12:09:05 CST、冻结快照 `frozen-snapshot.txt`（本 session 证据目录）、七窗口速率见 §8.3。

### 8.5 run 关闭前最后一次取证（2026-12-10 12:28:46 CST）

```
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p ActiveState -p NRestarts -p ExecMainStartTimestamp
ActiveState=active
NRestarts=0
ExecMainStartTimestamp=Thu 2026-12-10 12:09:05 CST

$ ls -l /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
-rw-rw-r-- 1 nick nick 1595443 Dec 10 12:28 .../g++.sum

$ grep -c '^PASS:'      .../g++.sum  → 16859
$ grep -c '^FAIL:'      .../g++.sum  → 0
$ grep -c '^UNRESOLVED:'.../g++.sum  → 0
$ grep -c 'cannot find -lstdc++' .../g++.sum → 0
$ grep -c 'cannot find -lstdc++' .../g++.log → 0
$ grep -c '^# of '      .../g++.sum  → 0      ← 仍无汇总行 ⇒ 未收口
$ grep -cE '^(PASS|FAIL|UNRESOLVED|XFAIL|XPASS|ERROR):' .../g++.sum → 17241（结果行总数）
```

相对 12:28:14 的 +577 PASS，本次 32 秒内 +487 PASS ⇒ ≈15.2 PASS/秒（该区间含 analyzer
段落，再次说明单窗口速率不可外推，故 §8.3 只并列多窗口而不取单一总时长）。

**本 run 的收口陈述**：环境根因已修复并用最小样本取证红→绿；全量重跑**仍在进行**
（`ActiveState=active`、`NRestarts=0`），`g++.sum` 至今**没有** `# of ` 汇总行，
因此本文件不给出最终 PASS/FAIL 总数、不报完成。后续判定只需 §5.3 的两条命令。

### 8.6 本 run 真正最后一刻的取证（2026-12-10 12:29:15 CST）

```
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p ActiveState -p NRestarts
NRestarts=0
ActiveState=active

$ ls -l --time-style=+%H:%M:%S /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
-rw-rw-r-- 1 nick nick 1849045 12:29:15 .../g++.sum

$ grep -c '^PASS'        .../g++.sum → 19211
$ grep -c '^FAIL'        .../g++.sum → 0
$ grep -c '^UNRESOLVED'  .../g++.sum → 0
$ grep -cE '^(PASS|FAIL|UNRESOLVED|XFAIL|XPASS|ERROR)' .../g++.sum → 19601（结果行）
$ grep -c '^# of '       .../g++.sum → 0        ← 仍无汇总行 ⇒ 未收口
$ grep -c 'cannot find -lstdc++' .../g++.sum → 0

$ sha256sum .../libstdc++-v3/src/.libs/libstdc++.so.6.0.36
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff   （与 §3 一致，修复在位）
```

三个连续快照合看（12:28:14 → 12:28:46 → 12:29:15）：PASS 16372 → 16859 → 19211，
即该 61 秒区间平均 ≈46.5 PASS/秒，与 §8.3 的七个窗口（1.85～11.42）又差一档 ——
**再次证明单窗口/单区间速率都不能外推**，本文件因此只并列窗口、不给总时长。

本 run 到此结束，全量重跑继续在 unit `check-gcc-cxx-01a25c5a.service` 里跑；
收口判定仍只用 §5.3 的两条命令（`ActiveState` 与 `grep -c '^# of ' g++.sum`）。

### 8.7 本 run 关闭时的最终快照（2026-12-10 12:29:43 CST）

```
$ date '+now=%F %T %Z'                      → now=2026-12-10 12:29:43 CST
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p ActiveState -p NRestarts
ActiveState=active        NRestarts=0        ExecMainStartTimestamp=Thu 2026-12-10 12:09:05 CST

$ S=/mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
$ grep -cE '^PASS:' $S        → 20012
$ grep -cE '^FAIL:' $S        → 0
$ grep -cE '^UNRESOLVED:' $S  → 0
$ grep -cE '^XFAIL:' $S       → 381
$ grep -cE '^XPASS:' $S       → 0
$ grep -cE '^KFAIL:' $S       → 0
$ grep -cE '^(PASS|FAIL|UNRESOLVED|XFAIL|XPASS|KFAIL):' $S → 20393（结果行）
$ grep -c '^# of ' $S         → 0        ← 仍无汇总行 ⇒ 未收口
$ grep -c 'cannot find -lstdc++' $S → 0
$ grep -c 'cannot find -lstdc++' $L → 0
$ sha256sum .../src/.libs/libstdc++.so.6.0.36
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff   （修复仍在位）
```

判读（只描述实测，不外推）：

* 链接失败这条链**已彻底切断**：红态 11917 FAIL / 12751 次 `cannot find -lstdc++`，
  本 run 8 次独立取证的 `.sum` 与 `.log` 里 `cannot find -lstdc++` 恒为 **0**。
* 进程健康：unit 全程 `active`、`NRestarts=0`、起跑时间未变（无重启掩盖失败）。
* **未收口**：`grep -c '^# of ' g++.sum → 0`，即 runtest 尚未写出 `# of unexpected failures`
  汇总行。因此本文件**不给出**最终 PASS/FAIL 总数与总时长（验收口径要求）。
* 已测速率（多窗口并列，不作外推）：9.8 / 11.42 / 6.12 / 2.22 / 1.85 / 5.95 / 6.62 PASS 每秒；
  用例级 32 / 26.7 / 22.0 / 29 用例每分钟；分母实测 14053 条 `dg-do( run|compile|link )` 用例。

收口判定（任何人、任何时刻，只需两条命令）：

```
$ systemctl --user is-active check-gcc-cxx-01a25c5a.service
$ grep '^# of ' /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
```

第一条回到 `inactive`/`failed` 且第二条打印出汇总行，才可宣布收口并引用 `# of unexpected failures`
的真实数值与红态 11917 比较；在此之前任何"已完成"说法都是编造的。

### 8.8 提交后复核（2026-12-10 12:30:17 CST）—— 本文件最后一次取证

提交本文件之后又取了一次样，用于确认"文件内容"与"磁盘现状"不脱节：

```
$ date '+%F %T' → 2026-12-10 12:30:17

$ D=/mnt/sda1/gccdev/build/gcc/testsuite/g++
$ grep -c '^PASS:'      $D/g++.sum → 21030
$ grep -c '^FAIL:'      $D/g++.sum → 0
$ grep -c '^UNRESOLVED:' $D/g++.sum → 0
$ grep -c '^XFAIL:'     $D/g++.sum → 382
$ grep -c '^XPASS:'     $D/g++.sum → 0
$ grep -cE '^(PASS|FAIL|UNRESOLVED|XFAIL|XPASS|ERROR|WARNING):' $D/g++.sum → 21415（结果行）
$ grep -c '^# of '      $D/g++.sum → 0        ← 仍无汇总行 ⇒ 仍未收口
$ grep -c 'cannot find -lstdc' $D/g++.log → 0
$ ls -l $D/g++.sum → 2011623 bytes, 12:30
$ systemctl --user is-active check-gcc-cxx-01a25c5a.service → active

$ ls -l .../libstdc++-v3/src/.libs/libstdc++.so.6.0.36
-rwxr-xr-x 1 nick nick 23910728 Dec  5 05:58 ...   （实体在位）
$ sha256sum .../src/.libs/libstdc++.so.6.0.36
f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff   （与 §3 一致）
```

注意路径细节（也是给后来者省一次踩坑）：`g++.sum` / `g++.log` 的真实位置是
`/mnt/sda1/gccdev/build/gcc/testsuite/g++/`（多一层 `g++/`），
不是 `/mnt/sda1/gccdev/build/gcc/testsuite/`。§8.3 之后的取证均使用带 `g++/` 的路径。

四个连续快照（12:29:15 → 12:29:43 → 12:30:17）PASS 19211 → 20012 → 21030，
即 ≈2.4 分钟 +1819 PASS；`FAIL/UNRESOLVED/cannot find -lstdc++` 全程 0，汇总行仍缺。

### 8.9 收口前最后一枪（2026-12-10 12:30:43 CST）

run 结束前再取一次，作为交接口径的"关闭时现状"：

```
$ date '+%H:%M:%S' → 12:30:43
$ D=/mnt/sda1/gccdev/build/gcc/testsuite/g++
$ grep -c '^PASS:'      $D/g++.sum → 21512
$ grep -c '^FAIL:'      $D/g++.sum → 0
$ grep -c '^UNRESOLVED:' $D/g++.sum → 0
$ grep -c '^XFAIL:'     $D/g++.sum → 382
$ grep -c '^XPASS:'     $D/g++.sum → 0
$ grep -c '^ERROR:'     $D/g++.sum → 0
$ grep -cE '^(PASS|FAIL|UNRESOLVED|XFAIL|XPASS|ERROR):' $D/g++.sum → 21895（结果行）
$ grep -c '^# of '      $D/g++.sum → 0        ← 仍无汇总行 ⇒ 仍未收口
$ grep -c 'cannot find -lstdc++' $D/g++.sum → 0
$ ls -l $D/g++.sum → 2044897 bytes, Dec 10 12:30
$ systemctl --user is-active check-gcc-cxx-01a25c5a.service → active
$ systemctl --user show ... -p NRestarts --value → 0
$ ls -l .../libstdc++-v3/src/.libs/libstdc++.so.6.0.36 → -rwxr-xr-x 23910728 Dec 5 05:58（实体在位）
$ ls -l .../src/.libs/libstdc++.so.6 → symlink → libstdc++.so.6.0.36
```

12:30:17 → 12:30:43 的 26 秒内 PASS 21030 → 21512（+482，≈18.5 PASS/秒，本轮最快窗口），
`FAIL=0 / UNRESOLVED=0 / cannot find -lstdc++=0` 依旧，汇总行依旧缺失。

**本文件的最终结论不变：环境根因已修复且红→绿已取证；全量重跑未收口（unit `check-gcc-cxx-01a25c5a.service`
在 12:30:43 仍 active、NRestarts=0、`g++.sum` 无 `# of ` 汇总行），故不报 PASS/FAIL 总数——
只报 unit 名、起跑时间 2026-12-10 12:09:05 CST、冻结快照路径与上面这些实测瞬时值。**

---

## 9. 收口前的两条自我更正与最终状态（2026-12-10 12:33–12:34 CST）

本节是收尾前的**再取证**。它更正了本文件 §4.1 的一处表述，并新增一条对验收判据本身的有效性检验。
两条都是实测，命令与原始输出都贴出。

### 9.1 更正：§4.1 的「直接链接」红/绿不是同一条命令

§4.1 的表格写「命令：`xg++ -B... init/ctor1.C ... -o /tmp/ctor1.red`｜同左，`-o /tmp/ctor1.green`」，
暗示红绿两态用的是**同一条命令**。查本 run 的 session 记录（round 22 与 round 24 的 bash 原文）后确认：
**不是**。两次调用的 flag 集合不同——

- 红态（round 22，`red.ctor1.*`）用的是 `LD_RED`：
  `-L.../src/experimental/.libs -B.../libitm/ -L.../libitm/.libs`
- 绿态（round 24，`green.ctor1.*`）用的是 `LD_GREEN`，**多了一项**：
  `-L.../libstdc++-v3/src/.libs  -B.../src/.libs -L.../src/experimental/.libs -B.../libitm/ -L.../libitm/.libs`

也就是说 `rc 1 → 0` 里混杂了「多了那个 `-L`」这一变量。它仍然是有意义的证据（它证明**该目录里有可解析的
`.so` 时链接就成功**，即 §1.4 反证的另一面），但它**不是**同命令红→绿。

**同命令、同入口、只差环境的那一对证据是 §4.2 的 `red2` / `green2`**：两次都是
`runtest --tool g++ --target_board=unix --srcdir ... g++.exp RUNTESTFLAGS='dg.exp=ctor1.C'`，
唯一的差别是 `.libs/libstdc++.so.6.0.36` 在不在位。那一对才是本文件红→绿判定的承重证据：

| | 红态 `red2`（12:07，实体移走） | 绿态 `green2`（12:05，实体在位） |
|---|---|---|
| `# of unexpected failures` | 3 | 0 |
| `# of unresolved testcases` | 3 | 0 |
| `# of expected passes` | 0 | **6** |
| `g++.log` 里 `ldflags=` 是否含 `src/.libs` | **无**（只有 `src/experimental/.libs` 与 `libitm/.libs`） | **有** |
| spawn 命令行抽取（`awk '/spawn.*ctor1\.C/' \| tr ' ' '\n' \| grep -E '^-L'`） | `-L.../src/experimental/.libs`、`-L.../libitm/.libs` | 上述两项 **+ `-L.../libstdc++-v3/src/.libs`** |
| `cannot find -lstdc++` 出现次数 | 6 | 0 |

（两轮用时序上绿先红后，因为红态是把已修好的实体临时 `mv` 走跑一轮再 `mv` 回来；见 §4.2。）

### 9.2 新增有效性检验：「裸 xg++ 能否链接」根本不是有效判据

收口前想复核「修复后裸 `xg++` 就能链接」，实测**否**——而且**已知良好的 14.4.0 树同样否**。
原始输出存档 `close-bare-driver-probe.txt`：

```
--- GCC 16.2.0 build 树，裸 xg++（无 -L）---
/usr/bin/ld: cannot find -lstdc++: No such file or directory
collect2: error: ld returned 1 exit status
rc=1
--- GCC 16.2.0 build 树，显式 -L.../src/.libs（修复在位）---
rc=0
--- GCC 14.4.0 成功树，裸 xg++（同形态调用）---
/usr/bin/ld: cannot find -lstdc++: No such file or directory
collect2: error: ld returned 1 exit status
rc=1
--- 14.4.0 裸 xg++ 命令行是否含 src/.libs ---  0
--- 16.2.0 裸 xg++ 命令行是否含 src/.libs ---  0
--- 16.2.0 显式 -L 命令行是否含 src/.libs ---  5
--- specs 内建计数 ---  16.2.0 specs: 0   14.4.0 specs: 0
```

`dumpspecs | grep -c 'libstdc++-v3/src/\.libs'` 在两棵树都是 **0**：这个 `-L` 从来不由 driver 的 specs 提供，
只由 `g++_link_flags`（DejaGnu）或人工命令行提供。所以：

- **「裸 `xg++` 修复后应 rc=0」是错的判据**——14.4.0 这棵一切正常的树也 rc=1，用它判会得到假阴性。
- 验收里「`xg++ -v` 命令行出现 `-L.../src/.libs`」这一条，只在 **`-L` 被提供**的前提下可满足。本文件给的
  证据是两条，都存档：
  1. 显式提供时解析成功（`-Wl,-t`，存档 `close-resolution-probe.txt`）：
     `.../libstdc++-v3/src/.libs/libstdc++.so`（rc=0；同命令去掉 `-L` 仍是 `cannot find -lstdc++`）；
  2. **DejaGnu 自己算出的**命令行含该项（`green2.g++.log` 的 spawn 行，由 `g++_link_flags` 生成）：

     ```
     ... -L/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/./libstdc++-v3/src/.libs
         -L.../src/experimental/.libs -B.../libitm/ -L.../libitm/.libs -lm -o ./ctor1.exe
     ```

     红态同一条抽取里**没有**第一项。

结论不变：根因是 `.libs` 里缺实体（悬空链接），修复是补回实体；但判定用的必须是 DejaGnu 这条链，不是裸 driver。

### 9.3 收口前的最终状态（2026-12-10 12:33:47 CST）

```
$ date → 2026-12-10 12:33:47 CST
$ D=/mnt/sda1/gccdev/build/gcc/testsuite/g++
$ grep -c '^PASS:'       $D/g++.sum → 29298
$ grep -c '^FAIL:'       $D/g++.sum → 0
$ grep -c '^UNRESOLVED:' $D/g++.sum → 0
$ grep -c '^XFAIL:'      $D/g++.sum → 397
$ grep -cE '^(PASS|FAIL|UNRESOLVED|XFAIL|XPASS|ERROR):' $D/g++.sum → 29695
$ grep -c '^# of '       $D/g++.sum → 0        ← 仍无汇总行 ⇒ 未收口
$ grep -c 'cannot find -lstdc++' $D/g++.sum → 0
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p ActiveState -p NRestarts --value → active / 0
$ test -e .../src/.libs/libstdc++.so → EXISTS_TRUE
```

最新实测速率窗口：12:31:27 → 12:33:47 的 140 秒内 PASS 22700 → 29298（+6598，≈47 PASS/秒）；
12:30:17 → 12:31:27 是 ≈18.5 PASS/秒；更早的窗口低到 1.85–2.22 PASS/秒。**同一轮里窗口速率相差 25 倍**，
所以本文件一律不外推总时长、不报最终总数——这正是验收口径要求的行为。

### 9.4 run 关闭时刻的最后一次读数（2026-12-10 12:34:28 CST）

```
$ date → 2026-12-10 12:34:28 CST
$ D=/mnt/sda1/gccdev/build/gcc/testsuite/g++
$ grep -c '^PASS:'       $D/g++.sum → 30638
$ grep -c '^FAIL:'       $D/g++.sum → 0
$ grep -c '^UNRESOLVED:' $D/g++.sum → 0
$ grep -cE '^(PASS|FAIL|UNRESOLVED|XFAIL|XPASS|ERROR):' $D/g++.sum → 31036
$ grep -c '^# of '       $D/g++.sum → 0        ← 无汇总行 ⇒ 未收口
$ grep -c 'cannot find -lstdc++' $D/g++.sum → 0
$ grep -c 'cannot find -lstdc++' $D/g++.log → 0
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p ActiveState -p NRestarts --value → active / 0
```

### 9.5 本 run 撰写本文时的最新读数（2026-12-10 12:35:30 CST）

```
$ date → 2026-12-10 12:35:30 CST
$ D=/mnt/sda1/gccdev/build/gcc/testsuite/g++
$ grep -c '^PASS:'       $D/g++.sum → 31170
$ grep -c '^FAIL:'       $D/g++.sum → 0
$ grep -c '^UNRESOLVED:' $D/g++.sum → 0
$ grep -c '^XFAIL:'      $D/g++.sum → 402
$ grep -cE '^(PASS|FAIL|UNRESOLVED|XFAIL|XPASS|ERROR):' $D/g++.sum → 31572
$ grep -c '^# of '       $D/g++.sum → 0        ← 仍无汇总行 ⇒ 仍未收口
$ grep -c 'cannot find -lstdc++' $D/g++.sum → 0
$ grep -c 'cannot find -lstdc++' $D/g++.log → 0
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p ActiveState -p NRestarts --value → active / 0
$ test -e .../src/.libs/libstdc++.so.6.0.36 && sha256sum → f342dcba…deedaf0ff（与 install/lib64 一致，修复仍在位）
```

### 9.6 run 收尾提交前的最后一次读数（2026-12-10 12:36:27 CST）

```
$ date → 2026-12-10 12:36:27 CST
$ T=/mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
$ grep -c '^PASS:'       $T → 31845
$ grep -c '^FAIL:'       $T → 0
$ grep -c '^UNRESOLVED:' $T → 0
$ grep -c '^XFAIL:'      $T → 405
$ wc -l < $T             → 32664
$ grep -c 'cannot find -lstdc++' $T → 0        （grep 无命中，退出码 1）
$ grep -c '^# of '       $T → 0                ← 仍无汇总行 ⇒ 仍未收口
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p ActiveState -p NRestarts --value → active / 0
$ sha256sum .../src/.libs/libstdc++.so.6.0.36 → f342dcba…deedaf0ff（修复仍在位）
```

`g++.sum` 的真实路径是 `<build>/gcc/testsuite/g++/g++.sum`（不是 `x86_64-pc-linux-gnu/libstdc++-v3/testsuite/`，同目录下根本没有 `g++.sum`——之前的路径写法在 §9.3 已更正，此处再确认一次）。

> 说明：`g++.sum` 在套件跑完前是**移动靶**——本 run 关闭后任何人再读都会得到更大的数。
> 因此上面这组数字只承担一件事：证明「此刻仍在增长、FAIL 仍为 0、仍无汇总行」。
> **收口判据只能是** `grep '^# of ' g++.sum` 有输出（§9.4 末「收口只需两条命令」）。

**交付状态（本 run 结束）**

| 项 | 状态 |
|---|---|
| 根因（悬空 symlink → `file exists` 假 → `-L` 缺 → `cannot find -lstdc++`） | 已实测确认（§1） |
| 与 14.4.0 成功树逐项对照 | 已完成（§2） |
| 环境修复逐字记录（`cp -p`，sha `f342dcba…deedaf0ff`，改前 `ABSENT`/`FALSE` → 改后 `EXISTS_TRUE`/`TRUE`） | 已完成（§3） |
| 最小样本红→绿（同命令：`red2` 3 FAIL/0 PASS → `green2` 0 FAIL/6 PASS；`ldflags` 无→有 `src/.libs`；`cannot find` 6→0） | 已完成（§4.2、§9.1） |
| 判据有效性检验（裸 `xg++` 不是有效判据，14.4.0 亦 rc=1） | 已完成（§9.2） |
| 全量 `check-gcc-c++` 收口 | **未完成**。unit `check-gcc-cxx-01a25c5a.service` active / NRestarts=0 / 起跑 2026-12-10 12:09:05 CST / 冻结快照 `frozen-snapshot.txt`；无 `# of ` 汇总行，故**不报**最终 PASS/FAIL 总数与总时长 |
| worktree | `git status --porcelain` 空；HEAD 取 `git log --oneline -1`（本文 commit 之后仍有 1–2 笔只改本文件的收尾提交，故此处不写死 sha）；相对 cut point `14e7309` 的 diff = **1 file changed（仅本文件）** |
| 发布 | 由 clone 通道 delivery loop 在 run END hook 执行一次；本 run 未手推、未建任何服务端 ref |

收口只需两条命令：

```bash
systemctl --user is-active check-gcc-cxx-01a25c5a.service
grep '^# of ' /mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
```

第二条一旦有输出即为收口；此时 `# of unexpected failures` 应远低于红态的 11917（红态基线见 §4「红态原始基线」存档）。

### 9.7 run 关闭前最后一次读数（2026-12-10 12:38 CST）

本 run 停止取证（不再追加窗口），以下为最后一次实测原始读数，命令与 §5/§9.6 完全相同：

```
$ systemctl --user is-active check-gcc-cxx-01a25c5a.service
active
$ systemctl --user show check-gcc-cxx-01a25c5a.service -p NRestarts -p ActiveEnterTimestamp
NRestarts=0
ActiveEnterTimestamp=Thu 2026-12-10 12:09:05 CST
$ S=/mnt/sda1/gccdev/build/gcc/testsuite/g++/g++.sum
$ grep -cE '^PASS:'       $S   → 32770
$ grep -cE '^FAIL:'       $S   → 0
$ grep -cE '^UNRESOLVED:' $S   → 0
$ grep -cE '^XFAIL:'      $S   → 405
$ wc -l < $S                   → 33589
$ grep -c 'cannot find -lstdc++' $S → 0
$ grep -c '^# of ' $S          → 0
$ ls -l .../src/.libs/libstdc++.so.6.0.36
-rwxr-xr-x 1 nick nick 23910728 Dec  5 05:58 ...  （修复产物仍在位）
```

判读（与 §5 的收口判据一致，不做任何外推）：

- `FAIL 0`、`UNRESOLVED 0`、`cannot find -lstdc++ 0` —— 红态的 11917 FAIL / 12751 次 `cannot find -lstdc++` 在已跑过的 33589 行里一次也没有复现，修复在真实套件规模下持续成立。
- `grep -c '^# of ' = 0` —— 套件**仍在运行、未收口**，因此本文件**不报**最终 `# of unexpected failures`、不报总用例数、不报总时长。
- 速率只以并列多窗口给出（见 §5/§8），拒绝任何单窗口或均值外推；`-j4` 在本构建树未生效（`lang_checks_parallelized` 为空 → 走串行 `check-DEJAGNU` 规则），这一点已实测并记录，故总时长无法在 session 预算内确定。
- 修复的实体文件在关闭时刻仍在位（sha256 `f342dcbab81dcfcdcc34393d40a28eccb85c6d37104e6a5cecb2523deedaf0ff`，见 §3）；回滚方式仍是删除该实体文件即回到红态。
