# clang 13.0.1 断言构建树：脱离 session 的 systemd 链起跑与速率判时

日期：2026-12-10 · 任务 `01a25b37-99c0-70ca-b9d8-bb7316d83a78`（阶段 [1/3]：起跑 + 证据落盘 + 判时交接）
**本阶段不声称 build 已完成。** 凡是「未收口」的格子一律标 `PENDING` / `待 [2/3] 复核`，不写估计值当实测值。

---

## 0. 这条链要补的缺口

`findings/clang-13-check-clang.md` 已实测：本机 `/usr/local/bin/clang-13`（系统发行包）
是 **MinSizeRel + `LLVM_ENABLE_ASSERTIONS=OFF`**，因此 `REQUIRES: asserts` 的 44 条用例被 lit 标
Unsupported，**clang 13 在 assertions 构建下的行为在本机从未被证明过**。
同文件里 `build/clang-13.0.1` 是**伪构建树**（只编 lit 辅助工具）：

```
$ grep -E '^(LLVM_ENABLE_ASSERTIONS|LLVM_BUILD_TESTS|CMAKE_CXX_COMPILER):' \
      /mnt/sda1/gccdev/clangdev/build/clang-13.0.1/CMakeCache.txt
CMAKE_CXX_COMPILER:STRING=/usr/bin/g++-11
LLVM_BUILD_TESTS:BOOL=OFF
LLVM_ENABLE_ASSERTIONS:BOOL=OFF
```

本任务因此**新建** `build/clang-13.0.1-asserts`，把这两个开关真正打开，为 `REQUIRES: asserts` 那 44 条
以及后续 tridiff 提供可用的断言构建。

---

## 1. 构建树与环境（全部实测）

```
$ grep -E '^(LLVM_ENABLE_ASSERTIONS|LLVM_BUILD_TESTS|CMAKE_CXX_COMPILER):' \
      /mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/CMakeCache.txt
CMAKE_CXX_COMPILER:STRING=/usr/bin/g++-11
LLVM_BUILD_TESTS:BOOL=ON
LLVM_ENABLE_ASSERTIONS:BOOL=ON
```

上面三行是 `configure.meta` 里 `grep` 输出的**原文**（`/home/nick/.gopi/sessions/01a25b37-99c0-70ca-b9d8-bb7316d83a78/configure.meta`），不是推断。

| 项 | 实测值 | 取法 |
|---|---|---|
| 源码 | `/mnt/sda1/gccdev/clangdev/src/llvm-toolchain-13_13.0.1`（`llvm/CMakeLists.txt` 里 `LLVM_VERSION_MAJOR 13`） | `ls` + `grep` |
| 构建目录（新建） | `/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts` | 起跑前 `ls` → No such file or directory |
| 生成器 | Ninja 1.10.1 / cmake 3.22.1 | `ninja --version` / `cmake --version` |
| 编译器 | g++-11 (Ubuntu 11.4.0-1ubuntu1~22.04.3) 11.4.0 | `g++-11 --version` |
| CMAKE_BUILD_TYPE | `Release` | configure 参数 |
| 目标 | `X86` | `LLVM_TARGETS_TO_BUILD=X86` |
| 项目 | `clang` | `LLVM_ENABLE_PROJECTS=clang` |
| 链接并发 | `LLVM_PARALLEL_LINK_JOBS=2` | configure 参数 |
| 编译并发 | `-j8` | `nproc`=8 |
| 主机 | `nproc`=8 / `free -h` Mem 14Gi / `df -h /mnt/sda1` 237G 总 97G 可用（57% 已用） | 见 `snapshot-1.txt` |
| 图规模 | `grep -c '^build ' build.ninja` = **17559** | 实测 |

---

## 2. 为什么要脱离 session

两条实测过的机制，缺一不可：

1. **bash 前台 120 s 无输出安全网会杀掉整个进程组** —— ninja 在链接/大 TU 阶段静默超 120 s 就会被连坐杀死。
2. `gopi job` 启动的后台进程随 session 结束被带走。

因此链放在 **user systemd 单元**里跑，会话退出不影响它、也不影响它往证据目录写文件：

```
$ systemd-run --user --unit=gopi-clang13-asserts --collect \
      --description="gopi clang-13.0.1 asserts build chain" /bin/bash <EV>/chain.sh
Running as unit: gopi-clang13-asserts.service

$ systemctl --user is-active gopi-clang13-asserts
active
$ systemctl --user show -p MainPID -p ActiveEnterTimestamp -p ActiveState -p SubState gopi-clang13-asserts
MainPID=183282
ActiveEnterTimestamp=Thu 2026-12-10 20:41:54 CST
ActiveState=active
SubState=running
```

（`snapshot-1.txt`，20:41:59）

链分三段，每段落一个 `.meta`，`chain.state` 记录当前阶段（未落地的段落写 `PENDING`）：

| 段 | 证据文件 | 状态 |
|---|---|---|
| configure | `configure.log` / `configure.meta` | **已完成**，`CONFIGURE_RC=0` |
| ninja -j8 全量 | `build.log` / `build.meta` | **运行中**（`build.meta` 仍是 `PENDING`） |
| 断言取证 | `assert.meta` | **PENDING（待 [2/3] 复核）** |

脚本本体：`<EV>/chain.sh`（4422 B，`bash -n` 通过）。链尾会自己写 `assert.meta`
（`bin/llvm-config --assertion-mode`）并把 `chain.state` 收成 `DONE ...` 或 `FAILED ...`。

---

## 3. 实测墙钟与速率判时

**configure**（`configure.meta`）：

```
CONFIGURE_RC=0
CONFIGURE_WALL_S=23
CONFIGURE_START=2026-12-10T20:41:54+08:00
CONFIGURE_END=2026-12-10T20:42:17+08:00
```

23 s —— 与同机 clang 14.0.6 的 23.46 s 吻合，说明配置面没有异常（没有触发 GCC 新版本的
`-include cstdint` 那类兼容坑；本次用 gcc-11 而非 GCC 16，本来也不该触发）。

**build 速率**（`.ninja_log` 行数 + `du -sh`，三个时间点）：

| 时间 | `.ninja_log` 行数 | `du -sh` | 来源 |
|---|---|---|---|
| 20:42:17（build 起点） | 0 | 38M | `progress.log` `snapshot pre-build` |
| 20:44:17 | 307 | 71M | `progress.log` `snapshot auto-…` |
| 20:45:15 | 352 | 80M | `snapshot-3.txt` |
| 20:45:42 | 379 | 82M | `snapshot-4.txt`（`[354/3957]` 边已完成，unit 仍 active，MainPID 183282 不变） |
| 20:46:18（本阶段终检） | 404 | 85M | `snapshot-5-final.txt`（`[379/3957]`，MainPID 183282 / NRestarts=0） |

早期边（生成头文件、小 TU）便宜，用**同机同配置的完整构建**做判时基线，比外推早期速率可靠：

- 基线：`build/clang-14.0.6`（同为 g++-11 / `Release` / assertions **ON** / `BUILD_TESTS` **ON** / `-j8`），
  **实测墙钟 3766.3 s = 1:02:46**（`devdoc/clang-matrix-versions.md:79`、`clang-matrix-recipe.md:131`，
  且本轮亲验 `ninja -C build/clang-14.0.6 -n` 输出 `ninja: no work to do.` —— 该基线确实是**跑完的**构建）。
  其 `.ninja_log` 实执行 4402 条边。
- 比例：本树图 17559 边 vs 14.0.6 的 17063 边 = **1.029 倍**。
- 判时：**3766.3 s × 1.029 ≈ 3877 s ≈ 64.6 min**（[估计]，依据如上；不是实测值）。

从 20:42:17 起算，落点约 **21:47**；而本 session 起于 20:41、预算 60 min ⟹ 约 **21:41**。
**结论：build 会跨过本 session 的预算线，这是本阶段的预期终态，不是失败。**
[2/3] 只需 `cat` 证据目录里已经写好的 `build.meta` / `assert.meta` / `chain.state` 即可收口，
不必重跑任何编译。

---

## 4. `chain.state` 的含义（下一位从哪个文件读起）

`chain.state` 是**单行、原子替换**（写 `.tmp` 再 `mv`），任何时刻读到都是完整的一行：

```
2026-12-10T20:42:17+08:00 RUNNING stage=build
```

| 读到的形态 | 含义 | 下一位该做什么 |
|---|---|---|
| `… RUNNING stage=configure` | 还在配置 | 等；看 `configure.log` 尾部 |
| `… RUNNING stage=build` | 全量 ninja 正在跑 | 等；`wc -l build/.ninja_log` 看进度 |
| `… RUNNING stage=assert` | 编译+链接已过，正在取证 | 等几十秒 |
| `… DONE stage=assert assertion_mode=ON` | **全链路收口且断言为 ON** | 直接按 `assert.meta` 验收 |
| `… DONE stage=assert assertion_mode=<非ON> NEEDS_REVIEW` | 编完了但断言不是 ON | 断言那一条标「待复核」，**不要**改口说 ON |
| `… FAILED stage=<x> rc=<n>` | 该段失败 | 看对应 `.log` 尾部；`chain.log` 有 `CHAIN_END` 行 |

**续读顺序**：`chain.state` → `build.meta` → `assert.meta` → （需要细节时）`build.log` 尾部 / `progress.log`。
完整起止与每状态迁移：`chain.log`。

证据目录 `<EV>` = `/home/nick/.gopi/sessions/01a25b37-99c0-70ca-b9d8-bb7316d83a78/`：

```
chain.sh           后台链脚本（本阶段交付物）
configure.log      23 s，rc=0
configure.meta     CONFIGURE_RC/WALL + CMakeCache 三行原文
build.log          ninja -j8 全量输出（运行中）
build.meta         PENDING → 收口后写 BUILD_RC/WALL/ninja_log_lines/du_sh
assert.meta        PENDING → 收口后写 LLVM_CONFIG_ASSERTION_MODE/ASSERTION_VERDICT
chain.state        单行阶段状态
chain.log          状态迁移 + CHAIN_START/CHAIN_END
progress.log       采样器每 120 s 的 .ninja_log 行数 / du -sh / df
snapshot-1..5*.txt systemctl + 本机规格 + 图规模的定点快照（snapshot-5-final.txt 是终检）
```

---

## 5. 收口判据（[2/3] 照此验收，逐条实测）

1. `systemctl --user is-active gopi-clang13-asserts` → `inactive`（`--collect` 已回收单元）或 `active`；
2. `cat <EV>/chain.state` → `DONE stage=assert …`（不是 `RUNNING`/`FAILED`）；
3. `grep -E '^BUILD_RC=' <EV>/build.meta` → `BUILD_RC=0`，并把 `BUILD_WALL_S` 与上表判时对照（偏差写进报告，不修饰）；
4. `/mnt/sda1/gccdev/clangdev/build/clang-13.0.1-asserts/bin/llvm-config --assertion-mode` → **`ON`**
   才可直接验收断言一项；否则把 `assert.meta` 原样记录并把该条标「待复核」；
   —— 交叉证据：`bin/llvm-config --build-mode` 应为 `Release`、`--version` 应为 `13.0.1`；
5. `grep -c '^build ' <build>/build.ninja` 与本文件的 **17559** 对齐（图未被人改过）；
6. 后续可用性抽查：`build/bin/clang --version` 且 `-Xclang -verify` 类断言相关用例不再被 lit 标 Unsupported。

---

## 6. 本阶段明确**没有**做的事

- 没有跑 `check-clang`（那是 [2/3]/[3/3] 的事，且需要断言构建先收口）。
- 没有声称任何断言数字、PASS/FAIL 计数或 build 完成时间 —— `assert.meta` 现在是 `PENDING`。
- 没有在 `build/clang-13.0.1`（伪构建树）上做任何写入，也没有复用它。
- 日志与产物全部落在 `<EV>` 与 `/mnt/sda1`，worktree 里只新增本文件。

---

## 7. 本阶段收尾时的定点读数（`snapshot-5-final.txt`，20:46:18）

```
$ systemctl --user is-active gopi-clang13-asserts
active
MainPID=183282   ActiveState=active   SubState=running   NRestarts=0
ActiveEnterTimestamp=Thu 2026-12-10 20:41:54 CST
ninja_log_lines=404     du_sh=85M
chain.state: 2026-12-10T20:42:17+08:00 RUNNING stage=build
build.meta: PENDING     assert.meta: PENDING
last build line: [379/3957] Building CXX object lib/CodeGen/CMakeFiles/LLVMCodeGen.dir/ExpandPostRAPseudos.cpp.o
```

同一 MainPID 在 20:41:59 / 20:44 / 20:45:42 / 20:46:18 四次读数不变、`NRestarts=0`
—— 单元没有被重启、也没有被 session 结束带走（这正是 §2 的机制验证）。

ninja 自报的 `[354/3957]` 与 `build.ninja` 的 17559 条边不是同一个计数口径
（前者是 ninja 计划内的"脏边"数，含响应文件/自定义命令的聚合），**两个数都按各自口径引用，不互相换算**。

### 交接口令（一行）

> 链没死、没失败、也没编完：unit `gopi-clang13-asserts` 仍 `active`，去
> `/home/nick/.gopi/sessions/01a25b37-99c0-70ca-b9d8-bb7316d83a78/chain.state` 读一行即知进度；
> 见到 `DONE stage=assert …` 再按 §5 验收，别重跑编译。

**本阶段状态：链 active / build 未收口 / 断言待 [2/3] 复核。**
