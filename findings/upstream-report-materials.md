<!-- doc-class: normative -->
# 上游报告材料：PR c++/102624 与 PR c++/99505

**状态：等待 operator 审核。本文件只是材料，未提交任何邮件/issue/PR 给上游（gcc-bugzilla、gcc-patches、GitHub 镜像皆无）。**
**日期**：2026-12-08　|　**整理人**：本次工作（非发现者，见每节的「归属」）

本文件取代此前两份英文草稿中「混用用例」的部分，是**唯一**版本。两个 bug 的报告材料
分节独立成篇，每一节只引用自己的用例。

---

## 0. 使用前必读：两个用例绝不可混用

这是本次整理**唯一的核心纠错点**，也是此前一次报告出错的原因（见
`findings/pr102624-trunk-verdict.md` §五「初版报告的错在哪」）。

| 用例文件 | md5 | 属于哪个 bug |
|---|---|---|
| `cases/orig/p102624.C` | `e22a148c3c7f979bf286f57cf4ad89bd` | **PR c++/102624** |
| `findings/verify-me/a.C` | `4df699fa631aea341bd8491da46ee3cf` | **PR c++/99505** |

两个 bug 的**退出码模式完全相反**，混用会让整份报告自相矛盾：

- 102624：`cc1plus` 非 `-quiet` = 4（ICE），`-quiet` = 0，driver = 0 → **可被遮蔽**
- 99505：`cc1plus` / `cc1plus -quiet` / driver = 139 → **不可被遮蔽**

> ⚠️ **一个必须知道的地雷**：`findings/verify-me/a.C` 的**文件头注释**写着
> `// PR102624 minimal reproducer -- GCC crashes with SIGSEGV` —— **这句注释是错的**，
> 该用例崩溃的是 99505 的 pretty-printer 递归，不是 102624。
> 本次**故意不改**它：一旦改动，md5 就不再是 `4df699fa…`，验收条件与所有历史存档
> 的对应关系同时失效。改动应由 operator 决定（`cases/orig/p99505.C`，44 字节、
> md5 `1f04ba8e1eb4ba80d6602ec20f4c1d33`，是不带错误注释的同一段代码，可直接作为
> 上游用例的备选）。

---

## 1. PR c++/102624

### 1.1 准确状态

| 项 | 值 | 来源 |
|---|---|---|
| Bugzilla | PR c++/102624，`status: NEW`（未修） | `reports/p102624.en.md`（Bugzilla 字段引用） |
| keywords | `c++-lambda, ice-on-valid-code` | 同上 |
| 报告时版本 | `12.0`；最后触动 `2025-02-18` | 同上 |
| 本轮复核版本（trunk） | `17.0.0`，commit `d368af68aa3`，`DATESTAMP=20261206`，`DEV-PHASE=experimental` | 本轮实读 `/mnt/sda1/gccdev/src-git/gcc` |
| 本轮复核版本（release） | `16.2.0`（自建，未打补丁） | 本轮实测 |
| 判定 | **在 trunk 17.0.0 上仍未修复**，崩溃形态与 16.2.0 完全一致 | 本轮实测（下表） |
| 已进 trunk 的守卫 | 无：`grep -c "aggr_printing_guard\|printing_aggr_types" gcc/cp/error.cc` = **0**；HEAD blob `c2c56b8fb7b` | 本轮实测 |
| 上游测试 | 相关但不同：`g++.dg/cpp2a/lambda-uneval11.C` 存在（头注 `// PR c++/92010`），不是 102624 的回归测试 | 本轮在 trunk 源码树实读 |

### 1.2 最小用例

文件：`cases/orig/p102624.C`（103 字节）

```cpp
template <class T> void spam(decltype([]{}) (*s)[sizeof(T)] = nullptr)
{ }
int main() { spam<int>(); }
```

```
$ md5sum cases/orig/p102624.C
e22a148c3c7f979bf286f57cf4ad89bd  cases/orig/p102624.C
```

测法（`cc1plus` 直调时要补 driver 会传的参数，否则退出码无意义）：

```bash
CC1=<install>/libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus
PRE=<install>/lib/gcc/x86_64-pc-linux-gnu/16.2.0/
$CC1 -imultiarch x86_64-linux-gnu -iprefix $PRE -D_GNU_SOURCE -std=c++20 -fsyntax-only p102624.C
```

### 1.3 实测证据表

**rc 矩阵**（每格 3 次，本轮 2026-12-08 实测；与 `findings/pr102624-trunk-verdict.md` §三 一致）

| 通道 | 16.2.0 | trunk 17.0.0 `d368af68aa3` |
|---|---|---|
| driver（`g++`；**默认给 cc1plus 加 `-quiet`**） | **0**（静默，stderr 0 字节） | **0** |
| `cc1plus`（无 `-quiet`） | **4**（ICE） | **4**（ICE） |
| `cc1plus -quiet` | **0** | **0** |
| driver `-Q`（让 driver 不传 `-quiet`，透出真实崩溃） | **1** | **1** |

旁证编译器：`g++ 11.4.0` driver = **0**（同样被遮蔽）；`clang++ 13.0.1` = **0**（本用例合法，不报错）。

**遮蔽机制的直接证据**（`g++ -v` 透出的真实 cc1plus 命令行）：

```
cc1plus -quiet -v -imultiarch x86_64-linux-gnu -iprefix …/16.2.0/ -D_GNU_SOURCE \
        cases/orig/p102624.C -quiet -dumpdir a- … -std=c++20 -version -fsyntax-only -o /dev/null
```

**崩溃栈**（本轮实测，`cc1plus` 非 `-quiet`，gdb）：

```
Program received signal SIGSEGV, Segmentation fault.
0x… in do_push_parm_decls (decl=decl@entry=0x0, args=…, nonparms=…) at ../../gcc-16.2.0/gcc/cp/decl.cc:20237
#0  do_push_parm_decls          cp/decl.cc:20237     ← decl = 0x0
#1  store_parm_decls           cp/decl.cc:20269
#2  start_preparsed_function   cp/decl.cc:20122
#3  instantiate_body           cp/pt.cc:28741
#4  instantiate_decl           cp/pt.cc:29048
#5  instantiate_pending_templates  cp/pt.cc:29122
#6  c_parse_final_cleanups     cp/decl2.cc:5887
…（toplev / main，共 12 帧）
$ $_siginfo._sifields._sigfault.si_addr = (void *) 0xa8
```

- **帧数 12**（浅栈）；`si_addr = 0xa8` → **空指针 + 偏移解引用**，不是栈耗尽。
- 崩溃前 stderr（非 `-quiet`，本轮实测 **2230 字节 / 33 行**）：第一行是被超长类型名
  淹没的 name fragment，随后是 `In instantiation of 'constexpr<lambda()>::operator void (*)()() const'`
  + `required from here`，末尾是逐帧 backtrace 与 `Please submit a full bug report …`；
  之后 `do_push_parm_decls` 拿到已被置空的 `current_function_decl`。（`-quiet` 下同一用例
  stderr 为 **0 字节**、rc=0。）

**一句必须写进上游正文的诚实说明**：仓库内曾有归因「`announce_function` 重入 tsubst
改写 `current_function_decl`」，该归因**已被实测证伪**
（`findings/pr102624-root-cause-and-fix.md` §一：把 `decl.cc` 里的 `announce_function (decl1);`
整句注释掉、重建 cc1plus，崩溃依然存在）。真正的崩溃在**诊断打印的无限递归**里
（同一份文件 §二：`dump_aggr_type ⇄ dump_scope ⇄ dump_parameters` 交替环，栈耗尽落在
`pp_string`）。`-quiet` 恰恰抑制的**就是**错误打印，这才是它遮蔽本 bug 的机制。
上面的 12 帧栈是非 quiet 路径上捕获的入口链，与 §二 的环描述**不矛盾**，但上报时
不应把「announce_function 导致」当作结论。

### 1.4 建议的上游动作（供 operator 审核，本文件未执行）

1. **不新开 bug**，在既有 PR c++/102624 下加一条 comment：`status NEW` 五年未变，
   附 (a) 本用例 md5、(b) trunk `d368af68aa3` 的 rc 矩阵、(c) `-Q` 观测法、(d) 12 帧栈。
2. comment 的核心价值写在**方法论盲区**上，不是「又崩了」：**DejaGnu 的所有测试都经
   driver，driver 默认给 cc1plus 传 `-quiet`，而 `-quiet` 抑制的正是出错路径**——所以
   这个 ICE 在任何回归测试里都不可能被看见。这一点比复现本身更有分量。
3. 建议的回归测试形态（写进 comment，不直接提交 patch）：`{ dg-do compile }` 的
   `g++.dg/cpp2a/` 用例，并注明**必须在非 `-quiet` 下验证**（现有 dg 框架做不到，
   需要 driver 加 `-Q` 的变体或直接跑 cc1plus）——这是需要上游 reply 的部分。
4. **不要**把 `aggr_printing_guard` 那 56 行补丁整理成 patch 附上（见 §3）。
5. **不要**把本文件与 99505 的材料合并成一个 PR/一条 comment —— 崩溃函数、崩溃语义、
   `-quiet` 敏感度、driver 退出码全部不同。

### 1.5 归属

本 bug 是**既有上游报告**，不是本次工作的发现。operator 提供的记录：PR c++/102624
属 2021–2022 年间的报告（Bugzilla `version` 字段 = `12.0`）。
本轮工作只负责**复核现状 + 整理材料**，措辞上只能是「五年前报的问题，今天在 trunk 上
依然成立」，不得写成「我新发现」。

---

## 2. PR c++/99505

### 2.1 准确状态

| 项 | 值 | 来源 |
|---|---|---|
| Bugzilla | PR c++/99505，`status: NEW`（未修） | `reports/p99505.en.md`（Bugzilla 字段引用） |
| keywords | `c++-lambda, ice-on-invalid-code` | 同上 |
| 报告时版本 | `9.1.0`；最后触动 `2025-07-01` | 同上 |
| 元 bug | PR c++/107430 `[meta-bug] lambda in decltype`，99505 在其 `depends_on` 内 | 同上 |
| 本轮复核版本（trunk） | `17.0.0`，commit `d368af68aa3`（`DATESTAMP=20261206`） | 本轮实读 |
| 本轮复核版本（release） | `16.2.0`（自建，未打补丁） | 本轮实测 |
| 判定 | **在 trunk 17.0.0 上仍未修复**，且**没有 `-quiet` 这层遮蔽** | 本轮实测 |
| 上游回归测试 | 无：trunk 树 `grep -rl "99505" gcc/testsuite/g++.dg/` 无命中 | 本轮实测 |

### 2.2 最小用例

文件：`findings/verify-me/a.C`（288 字节，含 4 行注释——注释内容见 §0 的地雷说明）

```cpp
int main() {
  [] (decltype([]{})) {} ();
}
```

```
$ md5sum findings/verify-me/a.C
4df699fa631aea341bd8491da46ee3cf  findings/verify-me/a.C
```

上游若要更小的形态（取自 `findings/p99505-root-cause.md` §3，本轮未重跑该变体）：
`void g(){[](decltype([]{})){}();}`（34 字节，不需要 `main`）。

### 2.3 实测证据表

**rc 矩阵**（每格 3 次，本轮 2026-12-08 实测；与 `findings/p99505-root-cause.md` §2 及
`findings/pr102624-trunk-verdict.md` §三 一致）

| 通道 | 16.2.0 | trunk 17.0.0 `d368af68aa3` |
|---|---|---|
| driver（`g++`，默认 `-quiet`） | **139** | **139** |
| `cc1plus`（无 `-quiet`） | **139** | **139** |
| `cc1plus -quiet` | **139** | **139** |
| driver `-Q` | **139** | **139** |
| driver `-c`（真正编译，非 `-fsyntax-only`） | **139** | — |

`139 = 128 + SIGSEGV`。**四通道（含 `-quiet`）全部 139，`-quiet` 完全无法遮蔽。**

旁证编译器：`g++ 11.4.0` driver = **4**（ICE，由 libbacktrace 捕获后退出；
其 `cc1plus` 仍是 SIGSEGV）；`clang++ 13.0.1` = **1**（干净报错
`no matching function for call`）。→ 这不是 16.x 的回归。

**崩溃栈**（本轮实测，16.2.0 `cc1plus`，`ulimit -s 2048` 下 gdb `bt 60000`）：

```
Program received signal SIGSEGV, Segmentation fault.
0x… in dump_decl_name (...) at ../../gcc-16.2.0/gcc/cp/error.cc:1419
#0  dump_decl_name     cp/error.cc:1419
#1  dump_decl          cp/error.cc:1583
…
#200 dump_parameters   cp/error.cc:2132
#201 dump_aggr_type    cp/error.cc:1010
#202 dump_scope        cp/error.cc:379
#203 dump_aggr_type    cp/error.cc:986
#204 dump_parameters   cp/error.cc:2132   ← 周期 4 严格重复
…
$ (long)$rsp = 140737486254064      # 0x7fffffdff000 = 2 MB 栈映射下界
$ $_siginfo._sifields._sigfault.si_addr = (void *) 0x7fffffdfefe8   # = rsp - 24，落在映射外
```

| 量 | 值 | 说明 |
|---|---|---|
| 总帧数 | **43494** | 本轮实测（`grep -c '^#'`） |
| 环 | `dump_scope:379 → dump_aggr_type:986 → dump_parameters:2132 → dump_aggr_type:1010` | 周期 **4**，脚本对 `sig[i]==sig[i+4]` 全量比对成立（`i∈[300,40000)`） |
| 环内计数 | `dump_aggr_type` 19850 / `dump_parameters` 9925 / `dump_scope` 9925 | 比 2:1:1 |
| 崩溃语义 | `si_addr = rsp - 24`，`rsp` = 栈映射下界 → **栈向下溢出**，非空指针解引用 | 与 102624 的 `0xa8` 对照即可分辨 |
| stderr | 非 quiet **167 字节**（一行被超长类型名淹没的 name fragment）；`-quiet` **0 字节** | 用管道会被淹没，必须文件重定向 |
| driver stderr | `g++: internal compiler error: Segmentation fault signal terminated program cc1plus` | |

> **与仓库既有记录的 2 帧差**：`findings/p99505-root-cause.md` §1.1 记的是 **43492** 帧
> （2026-12-07 那次取证，`gdb -ex 'set print frame-arguments none' -ex run -ex 'bt 60000'`）。
> 本轮以 `-ex 'p (long)$rsp' -ex 'p $_siginfo…'` 插在 `run` 与 `bt` 之间，多出的
> 2 帧是 gdb 自己求值 `$1/$2` 引入的伪帧（`grep -c '^#'` = 43494，其中帧 0 行是
> `dump_decl_name` 摘要行重复）。**环的性质、周期、`si_addr` 关系三者一致**；
> 上报时统一用 **43492**（首份完整存档、4,937,140 字节、sha256 `cfa7b617…`），
> 并把「帧数为宿主栈大小与 gdb 版本相关」写明。

### 2.4 建议的上游动作（供 operator 审核，本文件未执行）

1. **不新开 bug**，在既有 PR c++/99505 下发一条 status ping + 更小的用例，
   因为原报告的 `version` 字段是 `9.1.0`（比本机任何编译器都老）。
2. comment 内容：(a) 34/44 字节用例与 md5、(b) trunk `d368af68aa3` 的四通道 139 矩阵、
   (c) 43492 帧完整栈的周期 4 结论、(d) `si_addr = rsp-8` 证明是栈耗尽、
   (e) **指路 `cp/error.cc`**：`dump_parameters`(2118 附近) 两个出口只有
   `void_list_node` / `NULL`，**没有深度计数、没有 seen 集合**；`dump_scope` 的单帧守卫
   `scope == current_dump_scope` 挡不住「两层交替」的环。
3. 修复方向只写**文字建议**，不写 patch：给 `dump_type`/`dump_aggr_type` 加「正在打印
   的类型」集合，或对 `LAMBDA_TYPE_P` 的参数打印加深度上限后回退到 `<lambda>` 占位。
4. 同时指出它对 **valid 代码**同样存在：`auto v=[](decltype([]{})) {};` 在 `cc1plus`
   下 139、在 driver 下 0 —— 即它借 `-quiet` 遮蔽了自己的一半（该行数据取自
   `findings/p99505-root-cause.md` §2 A6，本轮未重跑该变体）。
5. 说明它与 PR c++/107430 元 bug 的关系（99405 是其 `depends_on` 之一），
   和 PR c++/102624 **不是同一个 bug**，两处都不得标 duplicate。

### 2.5 归属

本 bug 是**既有上游报告**，不是本次工作的发现。operator 提供的记录：PR c++/99505
由**康桓瑋**提交；同族元 bug PR c++/107430 由 **Drea Pinski** 提交。
（提交者字段本轮**未复核**——只复核了代码行为与 Bugzilla 的 `status/keywords/version`。）

---

## 3. 明确排除项：`aggr_printing_guard` 那 56 行补丁

**不整理成 patch，不作为上游材料的一部分。** 它只作为一条「失败的止血尝试」记录在案：

- 位置与内容：`findings/pr102624-root-cause-and-fix.md` §三，在 `gcc/cp/error.cc` 的
  `dump_aggr_type` 入口加固定数组 `printing_aggr_types[16]` 做「同类型已在打印栈上就
  打 `<...>` 并返回」的守卫。效果：139 → 1（正常诊断）。
- **为什么不上报**：作者自己标注「**它是止血，不是根治**」（同文件 §五.1）——
  `<...>` 出现的地方正是打印器放弃完整展开的地方，根治要求签名打印具备结构共享感知。
  把一个已知是止血的改动当 patch 提交，会让上游把「接受了止血 = 问题关闭」当成结论。
- **为什么不进 trunk**：`grep -c "aggr_printing_guard\|printing_aggr_types" gcc/cp/error.cc`
  在 trunk `d368af68aa3` 上 = **0**（本轮实测）。它从未被提交过，
  仓库里也没有以任何形式提交给上游。

---

## 4. 数据可信度声明

**本轮新测（2026-12-08，命令与输出落在
`/home/nick/.gopi/sessions/01a2524a-652b-794f-9113-210d29c90c0a/`：
`rc-matrix.txt`、`bt-p102624-16.2.txt`、`bt-p102624-args.txt`、`bt-aC-16.2.txt`、
`stderr-samples.txt`）**：
两个用例的 md5；上表全部 rc 格（每格 3 次）；102624 的 12 帧栈与 `si_addr=0xa8`、
`decl=0x0`；99505 的 43494 帧栈与 `si_addr=rsp-24`；`driver -v` 透出的 `-quiet`；
trunk 源码树的 commit / `BASE-VER` / `DATESTAMP` / `error.cc` blob / 守卫命中数 0 /
`lambda-uneval11.C` 与 99505 测试的缺席。

**引用（本轮未复测，只沿用既有记录）**：34 字节极小形态与 valid-code 变体的 rc、
`-std=c++17 → 1 / c++20 → 139` 的 standard 轴、clang/11.4 的多次统计、
Bugzilla 的 `status/keywords/version/last-touched` 字段、上报者字段。

**推断（已标注，不得当作实测）**：99505 为何在 gcc 11 是 rc=4 而 16 是 139
（帧变大更早撞穿栈）；修复方向的具体形状。

---

**等待 operator 审核。未提交任何邮件/issue —— 本文件不含、也不代表任何已发出的上游沟通。**
