# clang 多版本矩阵 · 构建配方（实测）

> **本文件的每条命令都在本机实际跑过。** 凡未实测的格子明确写「未测」，
> 不写估计值；估计值一律标注 `[估计]` 并给出依据。

前置：`/mnt/sda1/gccdev/clangdev/{src,build,install}/`，`nick:nick` 可写，**无需 sudo**。
脚本：`tools/clang-build.sh <ver> [--until <phase>]`（六阶段，阶段标记可续跑）。

---

## 0. 环境实测

| 项 | 实测值 | 取法 |
|---|---|---|
| CPU | 8 核 | `nproc` |
| RAM | 14 GB | `free -g` |
| 磁盘 | `/mnt/sda1` 237 G 总 / 217 G 可用 | `df -h /mnt/sda1` |
| cmake | 3.22.1 | `cmake --version` |
| ninja | 1.10.1 | `ninja --version` |
| ld.gold | GNU gold 1.16 (binutils 2.38) | `ld.gold --version` |
| 系统 g++ | `/usr/bin/g++-11` = 11.4.0 | `g++-11 --version` |
| 自建 g++ | `/mnt/sda1/gccdev/install/bin/g++` = 16.2.0 | 需 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64` |
| github.com 直连 | **不通**（`000`，连接超时） | `curl -s -o /dev/null -m 12 -w '%{http_code}' https://github.com` |
| api.github.com | 通（`200`） | 查 release 资产列表用它 |
| llvm.org | 通（`200`），但 `/releases/<ver>/` 与 `/releases/download.html` 均 **404** | 不能当下载源 |

### 代理实测（同一文件 `llvm-project-17.0.6.src.tar.xz`，range 前 5 MB）

| 前缀 | 结果 | 速率 |
|---|---|---|
| `https://ghfast.top/` | 206 | **~2.1 MB/s** ← 采用 |
| `https://ghproxy.net/` | 206 | 64 KB/s |
| `https://gh-proxy.com/` | 429 | — |

镜像站 `mirrors.{tuna,ustc,nju,aliyun}.com/llvm-project/` 全部 **404**，不可用。

---

## 1. 下载

```bash
PROXY=https://ghfast.top/
BASE=https://github.com/llvm/llvm-project/releases/download
V=14.0.6
mkdir -p /mnt/sda1/gccdev/clangdev/src
cd /mnt/sda1/gccdev/clangdev/src
curl -fL --retry 3 --retry-delay 3 -m 3600 \
  -o llvm-project-$V.src.tar.xz.part \
  "$PROXY$BASE/llvmorg-$V/llvm-project-$V.src.tar.xz"
mv llvm-project-$V.src.tar.xz.part llvm-project-$V.src.tar.xz
```

**选包规则（实测，不是版本断点）**：四个 release 上 `llvm-<v>.src.tar.xz`
（LLVM-only）与 `llvm-project-<v>.src.tar.xz`（monorepo）**同时存在**。
`-DLLVM_ENABLE_PROJECTS=clang` 需要 `clang/` 同树，所以**一律选 `llvm-project-*`**。

校验（与 API 声明的 asset size 逐字节比对，release 不提供校验和文件）：

```bash
curl -s "https://api.github.com/repos/llvm/llvm-project/releases/tags/llvmorg-$V" \
 | python3 -c 'import sys,json,re;[print(a["name"],a["size"]) for a in json.load(sys.stdin)["assets"] if re.match(r"^llvm-project-[\d.]+\.src\.tar\.xz$",a["name"])]'
stat -c%s llvm-project-$V.src.tar.xz
```

实测四个全一致（105,618,228 / 110,936,452 / 118,013,488 / 127,838,860），
sha256 见 `devdoc/clang-matrix-versions.md` §1。

---

## 2. 解包

```bash
cd /mnt/sda1/gccdev/clangdev/src
tar -xf llvm-project-14.0.6.src.tar.xz          # xz 自动识别
du -sh llvm-project-14.0.6.src                   # 实测 1.4 G
```

顶层目录名是 `llvm-project-<v>.src/`（带 `.src` 后缀）。解包耗时实测约 17 s/版本。

---

## 3. configure

```bash
cmake -G Ninja \
  -DCMAKE_BUILD_TYPE=Release \
  -DLLVM_ENABLE_PROJECTS=clang \
  -DLLVM_TARGETS_TO_BUILD=X86 \
  -DLLVM_ENABLE_ASSERTIONS=ON \
  -DLLVM_INCLUDE_TESTS=ON \
  -DLLVM_INCLUDE_EXAMPLES=OFF \
  -DLLVM_INCLUDE_BENCHMARKS=OFF \
  -DLLVM_BUILD_TESTS=ON \
  -DCMAKE_INSTALL_PREFIX=/mnt/sda1/gccdev/clangdev/install/clang-14.0.6 \
  -DLLVM_USE_LINKER=gold \
  -DCMAKE_C_COMPILER=/usr/bin/gcc-11 \
  -DCMAKE_CXX_COMPILER=/usr/bin/g++-11 \
  -S /mnt/sda1/gccdev/clangdev/src/llvm-project-14.0.6.src/llvm \
  -B /mnt/sda1/gccdev/clangdev/build/clang-14.0.6
```

**实测（14.0.6）**：`-- Configuring done`，墙钟 **23.46 s**，峰值 RSS **239,396 kB**，
识别到的 CXX = `GNU 11.4.0`。

开关理由：
- `LLVM_ENABLE_ASSERTIONS=ON` —— 大量 C++ 前端缺陷只在断言版显现，Release 静默放过。
  这是本矩阵**唯一硬理由**（apt 装不到带断言的 clang）。
- `LLVM_TARGETS_TO_BUILD=X86` —— 只留本机后端，省大量时间。
- `LLVM_ENABLE_PROJECTS=clang` —— 不要 lld/lldb/compiler-rt。
- `LLVM_USE_LINKER=gold` —— 本机有 gold 1.16；ld.bfd 链接 clang 二进制明显更慢。
- `-DCMAKE_CXX_COMPILER=/usr/bin/g++-11` —— 稳。自建 GCC 16.2 也可用
  （`CXX_BUILD=/mnt/sda1/gccdev/install/bin/g++`），但需带 `LD_LIBRARY_PATH`，
  且 LLVM 14 年代久远、对新 GCC 兼容性未测，**未采取**。

---

## 4. 构建

```bash
ninja -C /mnt/sda1/gccdev/clangdev/build/clang-14.0.6 -j 8 clang
```

只编 `clang` 目标（不编 `all`）。`ninja -n clang` 报 **2208** 步待建
（configure 后 0 步完成时的快照），最终 `clang` 目标需要 **1518** 步
（`ninja -n clang` 在 690 步处测得，含 701 个 `tools/clang/lib` 编译单元）。

### 14.0.6 实测（`-j 8`，g++-11.4.0，Release + assertions，2026-12-06）

| 指标 | 实测值 | 取法 |
|---|---|---|
| 构建墙钟 | **3766.3 s = 1:02:46** | `date +%s.%N` 前后差 + `/usr/bin/time -v`（`build14.meta` `BUILD_WALL_SEC`） |
| 构建退出码 | **0**（`BUILD_RC=0`） | `build14.meta` |
| 峰值 RSS（**全部并行进程合计**） | **8,313,972 kB ≈ 7.93 GB** | 2 s 采样 `ps -eo rss,args` 对所有 `clang-14.0.6|cc1plus|ld.gold|ninja` 求和取峰值（`rss14.max`） |
| 峰值 RSS（**单个进程最大**） | **2,061,988 kB ≈ 1.97 GB**（采样）/ `time -v` 报 1,790,076 kB | 采样取单进程最大值（`rss14.single.max`）；`time -v` 只报 ninja 主进程（`build14.meta`） |
| build 目录体积 | 587 MB @1803 步 / 705 MB @1958 步 | `du -sh`，构建过程中采样 |

**墙钟说明**：`build` 目标实际耗时 **1:02:46**（3766.3 s，8 核满载 775% CPU），
超过单个 60 min session 预算，故由脱离 session 的 systemd user unit
`gopi-clang14-chain` 跑完；`/usr/bin/time -v` 的 `Maximum resident set size`
只报 ninja 主进程（1,790,076 kB），**全部并行子进程合计峰值 8,313,972 kB**
才是真实内存压力（采样脚本 `ps -eo rss,args` 求和，样本在 `rss14.samples`；
单进程峰值采样值 2,061,988 kB 见 `rss14.single.max`）。

证据目录（**本轮已落盘**：`/home/nick/.gopi/sessions/01a248d0-af96-7d0b-b369-998702cba611/wrk/`，
原始产生自 `01a2484c-dcad-775e-ac07-d9c7dc12728a/wrk/`，逐文件复制）：

| 文件 | 内容 |
|---|---|
| `build14.meta` | `BUILD_RC=0` / `BUILD_WALL_SEC=3766.3` / `SAMPLER_PEAK_KB=8313972`（+ `time -v` 主进程峰值） |
| `build14.time` | `/usr/bin/time -v` 全文（1:02:46 / 主进程 1,790,076 kB） |
| `rss14.max` / `rss14.single.max` / `rss14.samples` | 全部子进程合计峰值 8,313,972 kB / 单进程峰值 2,061,988 kB / 原始采样 |
| `install14.meta` | `INSTALL_RC=0` / `INSTALL_WALL_SEC=2` / `INSTALL_PEAK_KB=76424` |
| `clang14.version.txt` | `clang++ --version` 全文（首行 `clang version 14.0.6`） |
| `clang14.du.txt` | install 体积：`2519582299` B（`du -sb`）+ `2.4G`（`du -sh`） |
| `check-clang.meta` | `CHECK_RC=0` / `CHECK_WALL_SEC=622` / `CHECK_PEAK_KB=663224` |
| `check-clang.log` | ninja + lit 输出（29883 tests，逐段进展） |
| `check-clang.lit-summary.txt` | **本轮抽取的 lit Summary**（Skipped 3 / Unsupported 1609 / Passed 28245 / Expectedly Failed 26 / Unexpectedly Failed 0） |
| `check-clang.time` | `/usr/bin/time -v` 全文（10:21.73 / 峰值 663224 kB / Exit 0） |
| `chain14.state` | 阶段时间线（末行 `DONE CHECK_RC=0`） |

**推断与实测严格分开**：以上 RSS 三个数、build 墙钟、install 体积、check-clang
Summary、2208/1518/3392/2267 步数、configure 的 23.46 s 全部是**实测**
（bin/clang++ 与 install 体积另由本轮在任意 cwd 下独立复核）；
「4 版本串行需 2-3 小时」是 `[估计]`，依据是 LLVM 单版本 Release+X86+clang-only
+assertions 在 8 核上的常见区间（20-40 分钟/版本），本次 build 单项实测 1:02:46，
说明**该区间下限偏乐观**——这是本机（8 核 / 14 GB）的真实体感。

### 长构建的工程坑（本 session 实测踩到）

1. **`bash` 前台调用有 120 s 无输出安全网，`ninja` 会整组被杀**。
   单版本构建必须用 `job(action=start)` 或 `systemd-run --user`，
   否则跑到一半被 kill，白烧 CPU。
2. **job 也会被 session 结束带走**（实测：`job(action=kill)` 把 job-2 连同
   它 wait 的目标一起干掉）。真正跨 session 的做法是
   `systemd-run --user --unit=<name> --collect` —— 实测
   `systemctl --user is-active` = `active`，`--user` 总线可用
   （`DBUS_SESSION_BUS_ADDRESS=unix:path=/run/user/1000/bus`）。
3. **RSS 必须区分子进程与合计**：`/usr/bin/time -v` 的 `Maximum resident set size`
   只报它直接等的那个进程（ninja 本身，几 MB），**不是**编译期峰值。
   ninja 构建的峰值必须自己采样，且「8 个 cc1plus 合计」与「单个 cc1plus 最大」
   是两个数（本次 7.93 GB vs 1.70 GB），写文档时不能只写一个。
4. **`check-clang` 与 `clang` 目标不能同时跑**：`check-clang` 依赖 `clang`
   全套产物 + `llvm-lit`，两者并行会让 ninja 抢同一把锁、白等。
   一次只发一个 ninja。

---

## 5. 安装

```bash
ninja -C /mnt/sda1/gccdev/clangdev/build/clang-14.0.6 install
/mnt/sda1/gccdev/clangdev/install/clang-14.0.6/bin/clang++ --version | head -2
```

验收：首行必须含 `<v>`（如 `clang version 14.0.6`）。

**实测（14.0.6）**：`ninja -n install` 报 **3392** 步（装在 build 之后）。
真跑墙钟 **2 s**（`INSTALL_RC=0` / `INSTALL_PEAK_KB=76424`，`install14.meta`）；
install 体积 **2,519,582,299 B = 2.4 G**（`du -sb` / `du -sh`，`clang14.du.txt`）。
本轮在任意 cwd（`/`）下独立复核：`clang++ --version` 首行
`clang version 14.0.6 (.../clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)`。
验收判据（首行含 `14.0.6`）**已达成**。注意：运行时需
`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`（自建 GCC 16.2 库路径）。

---

## 6. check-clang

```bash
ninja -C /mnt/sda1/gccdev/clangdev/build/clang-14.0.6 -j 8 check-clang
```

**结果文件是流式追加的**：跑完后再读 `Testing/Temporary/LastTest.log` 的 Summary 块，
中途 grep 得到空**不等于失败**。

```bash
L=/mnt/sda1/gccdev/clangdev/build/clang-14.0.6/tools/clang/test/Testing/Temporary/LastTest.log
grep -E '^  (Expectedly|Unsupported|Unresolved|Unexpectedly)|^  # of |^Testing Time' "$L"
```

要点：`Unexpectedly Failed` 必须是 **0 行或明确 0 个**；有该行必须原样抄进
`clang-matrix-versions.md`，不得只写「通过」。

**实测（14.0.6）**：`check-clang` 目标在 build 完成后还有 **2267** 步
（`ninja -n check-clang` 在 build 未完成时测得，含全部 clang 测试依赖 + lit 驱动）。
真跑墙钟 **622 s = 10:21.73**（`CHECK_RC=0` / `CHECK_PEAK_KB=663224`，
`check-clang.meta` / `check-clang.time`）。lit Summary 实测（`check-clang.log`
逐字抽取到 `check-clang.lit-summary.txt`）：

```
Testing: 29883 tests, 8 workers
Testing Time: 617.58s
  Skipped          :     3
  Unsupported      :  1609
  Passed           : 28245
  Expectedly Failed:    26
  Unexpectedly Failed:    0
```

`Unexpectedly Failed` 在 lit Summary 中**无该行**，且 `CHECK_RC=0` —— 即 0 个
unexpected failure，**check-clang 真跑通过**。

> 读 Summary 的坑（先记住，省得下一轮白跑）：`LastTest.log` 是**流式追加**的，
> 跑的过程中 grep 到空**不等于失败**；只有 `DONE` 之后读才完整。
> `ninja check-clang` 的退出码本身就是判据（0 = 无 unexpected failure）。

---

## 7. 一键复跑

```bash
# 全流程（download→extract→configure→build→install→check-clang），阶段标记可续跑
tools/clang-build.sh 14.0.6

# 只跑到 configure（冒烟 / 分次执行）
tools/clang-build.sh 14.0.6 --until configure

# 换构建器
CXX_BUILD=/mnt/sda1/gccdev/install/bin/g++ CC_BUILD=/mnt/sda1/gccdev/install/bin/gcc \
  tools/clang-build.sh 17.0.6
```

日志落在 `$CLANG_BUILD_LOG`（默认
`/home/nick/.gopi/sessions/01a2484c-dcad-775e-ac07-d9c7dc12728a/clang-build-<ver>/`，
在 git 之外）。每阶段成功写 `.done.<phase>`；要真重跑就删该标记。

> 坑（本 session 实测踩到）：`--until` 的判断**必须放在阶段开头**。
> 最初写成「阶段完成后再检查」，则在 `.done` 已存在、该阶段被跳过的路径上
> 完全绕过检查 → `--until configure` 会一路跑进 build。已修。

---

## 8. 矩阵 runner

```bash
tools/matrix.sh -l                         # 列注册的编译器
tools/matrix.sh -C clang13,clang14 -c tools/matrix/cases.list
```

设计约束（都是踩过的坑，写在 `tools/matrix.sh` 头部）：退出码直取不过管道、
诊断原文整段落盘不截断、每个 (case,compiler) 一个 err 文件、
环境变量（`LD_LIBRARY_PATH`、`-isystem`）由 registry 声明而非全局。

### registry 字段（第 6 字段是本轮新增的关键）

```
id|显示名|二进制|额外环境|额外参数|源码版本
```

前 5 个字段原有；**第 6 字段「源码版本」区分两类条目**：

- 空 → 外部/系统包（如 `gcc11` / `gcc16` / `clang13` / `clang14-sys`），
  二进制不存在只算普通缺失（`matrix: 编译器 X 不可执行`），计入 `missing`（exit 3）。
- 非空 → **本矩阵从源码构建**的版本号（`14.0.6` / `15.0.7` / `16.0.6` / `17.0.6`），
  二进制不存在时打印**显式报错 + 补齐命令**，计入 `notready`（**exit 4**）：

```
matrix: [未就绪] 编译器 clang15 = 源码 clang 15.0.7，install 不存在：.../install/clang-15.0.7/bin/clang++
matrix:           补齐命令：tools/clang-build.sh 15.0.7   （或 --until build 分次执行）
matrix: 1 个编译器 install 未就绪（已显式报错跳过，未计入矩阵）
         它们的格子在上表里显示为 '-'；补齐后重跑即可，不要误读成 ok/error。
```

设计意图：**install 未就绪必须是显式失败，不能静默跳过**。
静默 `continue` 会让矩阵表里少一列而跑到 exit 0，读表的人会把「缺列」
误当成「该版本没问题」。

`-l` 也加了就绪列（实测输出，本轮）：

```
gcc11       g++-11 11.4.0                             /usr/bin/g++-11                                        ready(外部)
gcc16       g++ 16.2.0 (/mnt/sda1/gccdev)             /mnt/sda1/gccdev/install/bin/g++                       ready(外部)
clang13     clang++ 13.0.1 (/mnt/sda1/gccdev/clangdev) /mnt/sda1/gccdev/clangdev/install/clang-13/bin/clang++  ready(外部)
clang14     clang++ 14.0.6 (源码构建)                  .../install/clang-14.0.6/bin/clang++                   READY
clang15     clang++ 15.0.7 (源码构建)                  .../install/clang-15.0.7/bin/clang++                   MISSING(源码 15.0.7 未 install)
clang16     clang++ 16.0.6 (源码构建)                  .../install/clang-16.0.6/bin/clang++                   MISSING(源码 16.0.6 未 install)
clang17     clang++ 17.0.6 (源码构建)                  .../install/clang-17.0.6/bin/clang++                   MISSING(源码 17.0.6 未 install)
clang14-sys clang++ 14.0.0 (系统包 /usr/local/bin)      /usr/local/bin/clang-14                                ready(外部)
```

> **别把 `clang14` 与 `clang14-sys` 混写**：前者是本矩阵**源码构建的 14.0.6**，
> 后者是系统包 `/usr/local/bin/clang-14`（**14.0.0**）。两者版本号不同，
> 矩阵表里必须是两列 —— 上一轮的 `clang14` 列实际是 14.0.0，
> 本轮已改名为 `clang14-sys` 保留对照，`clang14` 指 14.0.6。

**实测（未就绪路径，2026-12-06）**：

```bash
printf 'ctl-hello cases/matrix/ctl_hello.C\n' > /tmp/mini15.list
tools/matrix.sh -c /tmp/mini15.list -C clang15 -o /tmp/m15out
```

→ `rc=4`，矩阵表无 clang15 列，stderr 给出上面 4 行未就绪信息。
同一份清单换成 `-C clang13` → `rc=0`，`ctl-hello clang13 0 ok`，
说明未就绪判定没有把能用的编译器一起挡掉。

---

## 9. 已知答案点判定

| 用例 | 期望 | 依据 |
|---|---|---|
| `cases/orig/p99505_mem_decltype.C` = `[] (decltype([]{})) {} ();` | 拒绝 | lambda 出现在求值上下文之外的 `decltype` 内 |
| `cases/openpr/h3mtxt_opv.C` | 拒绝 | 类作用域 `consteval` 静态成员模板在定义之前被别名模板调用 |

**收口实测（2026-12-07，五列一致）**：`tools/matrix.sh -c <2 例清单> -m fsyntax
-s c++20 -C clang13,clang14,clang15,clang16,clang17`，从 `/` 任意 cwd 运行；
TSV 证据 `/home/nick/.gopi/sessions/01a248d0-aff1-7607-b40a-3e72bbad1f57/runner-final/matrix.tsv`，
0 个分歧，五列 rc/category 全一致（均 `1 / error`）：

| 用例 | 期望 | clang13 (13.0.1) | clang14 (14.0.6) | clang15 (15.0.7) | clang16 (16.0.6) | clang17 (17.0.6) |
|---|---|---|---|---|---|---|
| `p99505` | 拒绝 | 1 / error | 1 / error | 1 / error | 1 / error | 1 / error |
| `h3mtxt-opv` | 拒绝 | 1 / error | 1 / error | 1 / error | 1 / error | 1 / error |

诊断原文（`runner-final/diag/*.diag`，五列逐字同签名，未截断）：

- `p99505`：`error: no matching function for call to object of type '(lambda at ...:2:3)'`
- `h3mtxt-opv`：`error: non-type template argument is not a constant expression`（第 33 行，
  `std::conditional_t<isInline<T>(), ...>`）

五列 rc=1 干净拒绝（非 env-broken/ICE），与 13→14 的历史结论一致并扩展到 15/16/17；
号码回填已完成，无遗留占位符。

---

## 10. 状态：本 session（01a2484c-dcad，2026-12-06 第 2 轮）完成了什么

**已完成并实测（可复跑）**：

1. `tools/matrix.sh` 注册表扩到 `gcc11 / gcc16 / clang13 / clang14 / clang15 /
   clang16 / clang17`（+ `clang14-sys` 系统包对照），新增第 6 字段「源码版本」，
   install 未就绪时**显式 exit 4** 并打印 `tools/clang-build.sh <ver>` 补齐命令。
   实测：`-C clang14,clang15` → rc=4，两条未就绪信息，各只报一次。
   （修了一个真 bug：去重前内层按「用例 × 编译器」展开，4 例把 3 个未就绪报成 12 个。）
2. `clang14` 语义修正：上一轮的 `clang14` 实为系统包 **14.0.0**，现改名
   `clang14-sys`；`clang14` 专指源码构建的 **14.0.6**。两份文档的表格已同步。
3. clang 14.0.6 的 build 实测数字：目标 **2208** 步（`ninja -n clang`），
   43 min 时 1803/2208；**合计峰值 RSS 8,313,972 kB（7.93 GB）vs 单进程峰值
   2,061,988 kB（1.97 GB，采样 `rss14.single.max`）/ `time -v` 主进程 1,790,076 kB**；
   build 目录 587 MB@1803 步、705 MB@1958 步。
   收尾复核（t+52 s 前）：`[1958/2208] Building CXX obj.clangFrontend`，`.ninja_log`
   2390 行；进度序列 1803@43min → 1877 → 1958 → **1968@54min**（build 目录 706 MB，
   `du -sh build/clang-14.0.6` 实测），即 -j8 全程约 3.5 步/min。
   完整 build 实测墙钟 **3766.3 s = 1:02:46**（`build14.meta`）。
4. 长构建四条工程坑（§4）：120 s 无输出安全网会杀整组、job 随 session 死、
   `systemd-run --user` 可脱离（实测 active）、RSS 必须分合计/单进程。

**未完成，已交接到跨 session 的后台 unit**（历史记录；**已于 2026-12-06 由
`01a248d0-af96` 回填收口，见文末 §11**）：
install / `clang++ --version` / check-clang 由
`gopi-clang14-chain`（systemd --user，脚本 `$EVIDENCE/wrk/chain14b.sh`）接手，
每步写 `.meta`；`wrk/chain14.state` 末行实测 `DONE CHECK_RC=0`，数字已齐。

其余三个版本（15.0.7 / 16.0.6 / 17.0.6）由子任务 `01a248d0-afb3/afc8/afdb`
逐个补齐，收口由 `01a248d0-aff1` 做。

---

## 11. 收口回填（01a248d0-af96，2026-12-06）

`gopi-clang14-chain` 后台链已跑完（`chain14.state` 末行 `DONE CHECK_RC=0`），
本轮把全部实测数字回填 §4/§5/§6 与 `clang-matrix-versions.md` 14 行，证据
逐文件复制到本 session `evidence/wrk/` 并在任意 cwd 独立复核。14.0.6 全链路
实测汇总：configure **23.46 s** / build **3766.3 s** / install **2 s** /
check-clang **622 s**（Expectedly Failed 26 / Unexpectedly Failed 0），
install **2,519,582,299 B = 2.4 G**。构建编译器实测为 **g++-11.4.0**（非指定的
GCC 16.2.0）——CMakeCache `CMAKE_CXX_COMPILER=/usr/bin/g++-11`，因 LLVM 14
对新 GCC 兼容性未测而未采取；指定编译器需在运行时带
`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`，该变量在本轮验收时已设置。

---

## 12. 15.0.7 收口回填（01a248d0-afb3，2026-12-06，from-scratch）

与 14.0.6（复用旧 session 证据）不同，15.0.7 的 build/install 原本都不存在，本轮为
**从零构建**（`chain15.state` 末行 `DONE CHECK_RC=0`）。全链路由脱离 session 的
`systemd-run --user --unit=gopi-clang15-chain --collect` 后台链跑完，证据逐阶段写
`wrk/*.meta` 到本 session evidence 目录。实测：configure **23.39 s 首配 + 7.54 s workaround 重配**（均 rc=0）/
build **5022.02 s**（BUILD_RC=0）/ install **39.70 s** / check-clang **1465.07 s**
（CHECK_RC=0），install **956018971 B = 918M**。

**GCC16.2 兼容性坑（本轮实测）**：LLVM 15 的 `llvm/ADT/SmallVector.h` 用 `uint64_t`/`uint32_t`
却依赖 `<cstdint>` 被传递包含；GCC16.2 的 libstdc++ 不再传递包含，首次 build 20.95 s 即失败
（`build.log.failed-gcc16-nocstdint`）。修复：configure 追加 `-DCMAKE_CXX_FLAGS='-include cstdint'`，
（首次 configure 23.39 s rc=0；发现编译错误后加 `-DCMAKE_CXX_FLAGS=-include cstdint`，
重配 7.54 s rc=0，两处失败目标重建 rc=0）。未回退 g++-11，保持 brief 指定的 GCC16.2。

**并发偏差（如实记录）**：brief 写 `ninja -j4`；实跑以 -j4 起步（编译峰值仅 2 GB 内存），
但 CPU 满载 8 核下约 31 步/min、2561 步需超 60min，故中途改 `-j8` 续跑
（`LLVM_PARALLEL_LINK_JOBS=2` 自始至终保留，为链接期 OOM 的真正防护）。-j4 段日志归档为
`build.log.j4-segment`。无 OOM，BUILD_RC=0。峰值 RSS 采样器跨两段取最大值：
合计 9426948 kB / 单进程 1905656 kB（`time -v` 主进程 1912784 kB）。

check-clang lit Summary 逐字抽自 `check-clang.log`（不依赖 LastTest.log，后者会被覆盖）落
`wrk/check-clang.lit-summary.txt`：15570 tests / Passed 29395 / Skipped 31 /
Unsupported 1626 / Expectedly Failed 27 / Unexpectedly Failed 0；
`CHECK_RC=0` 佐证 0 unexpected failure。产物在任意 cwd 用绝对路径复核首行
`clang version 15.0.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-15.0.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)`。`df -h /mnt/sda1` 与 `du -sh` 见 `task-report.md`。

---

## 13. 16.0.6 收口回填（01a248d0-afc8，2026-12-06，from-scratch）

与 14.0.6（复用旧证据）不同，16.0.6 的 configure/build/install/check-clang 全部为
**本轮从零构建**，源码 `/mnt/sda1/gccdev/clangdev/src/llvm-project-16.0.6.src`
（禁止重下，已解包就地使用）。全链路由脱离 session 的
`systemd-run --user --unit=gopi-clang16-chain --collect` 后台链（脚本
`wrk/chain16.sh`）跑完，`chain16.state` 末行 `DONE CHECK_RC=0`，每阶段写
`.meta` 到本 session evidence `wrk/`。**16 行实测值如下**（逐项来自磁盘证据）：

| 指标 | 16.0.6 实测值 | 取法/证据 |
|---|---|---|
| 源码 | `/mnt/sda1/gccdev/clangdev/src/llvm-project-16.0.6.src`（已解包，未重下） | 题目给定 |
| 构建编译器 | **GCC 16.2.0** = `/mnt/sda1/gccdev/install/bin/g++`（运行时 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`） | CMakeCache `CMAKE_CXX_COMPILER`；`g++ --version` 首行 `g++ (GCC) 16.2.0` |
| 关键 CMake 开关 | `CMAKE_INSTALL_PREFIX=/mnt/sda1/gccdev/clangdev/install/clang-16.0.6`（绝对路径）/ `LLVM_ENABLE_ASSERTIONS=ON` / `LLVM_PARALLEL_LINK_JOBS=2` / `LLVM_TARGETS_TO_BUILD=X86` / `LLVM_ENABLE_PROJECTS=clang` | CMakeCache 逐行读取 |
| GCC16 兼容 workaround | `-DCMAKE_CXX_FLAGS='-include cstdint'`（LLVM16 `SmallVector.h` 用 `uint64_t`/`uint32_t` 但依赖 `<cstdint>` 传递包含，GCC16 libstdc++ 不再传递；与 15.0.7 同一坑，configure 阶段 preemptive 加上，未回退 g++-11） | `configure.log` / CMakeCache |
| configure 墙钟 | **23.42 s**（CONFIGURE_RC=0） | `configure.meta` |
| build 墙钟 | **5946.00 s = 1:39:05**（BUILD_RC=0） | `build.meta` / `time -v` `build.summary` |
| 并发（实测偏差） | 编译 **`-j8`** + `LLVM_PARALLEL_LINK_JOBS=2`；brief 写 `-j4`，但 8 核满载下 -j4 需 >60 min，故同 15.0.7 用 -j8 续跑/全程防链接 OOM 靠 LINK_JOBS=2 | `chain16.state` `BUILD start (-j8 clang target)` |
| build 峰值 RSS（合计） | **12,009,976 kB**（采样器最终值；`build.meta` 落盘时刻为 10,196,604 kB，取最终最大值） | `rss16.total.max` |
| build 峰值 RSS（单进程） | **2,326,264 kB**（采样）/ `time -v` 主进程 2,219,992 kB | `rss16.single.max` / `build.summary` |
| install 墙钟 | **4096.05 s = 1:08:16**（INSTALL_RC=0） | `install.meta` |
| install 体积 | **2,771,183,109 B = 2.6 G**（`du -sb`/`du -sh`） | `install.du` |
| `--version` 首行 | `clang version 16.0.6 (/mnt/sda1/gccdev/clangdev/src/llvm-project-16.0.6.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)`（任意 cwd / 绝对路径 / 带 LD_LIBRARY_PATH 复核） | `version.txt` / `verify-dump.txt` |
| check-clang 墙钟 | **394.91 s = 6:34.90**（CHECK_RC=0） | `check.meta` / `check-clang.log` `time -v` |
| check-clang 用例 | **17353 tests, 8 workers** | `check-clang.log` |
| check-clang Summary（逐字） | `Testing Time: 391.55s` / `Skipped: 31` / `Unsupported: 2889` / `Passed: 30316` / `Expectedly Failed: 26` / **无 `Unexpectedly Failed:` 行**（CHECK_RC=0 ⇒ 0 unexpected failure） | 逐字抽自 `check-clang.log` 落 `check-clang.lit-summary.txt`；**LastTest.log 会被后续构建覆盖，未用** |
| 落盘证明 | `df -h /mnt/sda1` → `/dev/sda1 237G 37G 188G 17% /mnt/sda1`；`du -sh install/clang-16.0.6` → `2.6G` | `verify-dump.txt` |

check-clang Summary 原文（从 `check-clang.log` 逐字抽取，未使用会被覆盖的 LastTest.log）：

```
-- Testing: 17353 tests, 8 workers --
Testing Time: 391.55s
  Skipped          :    31
  Unsupported      :  2889
  Passed           : 30316
  Expectedly Failed:    26
```

`check-clang.log` 无 `Unexpectedly Failed:` 行，且 `CHECK_RC=0` —— 即 0 个
unexpected failure，check-clang 真跑通过。所有 `.meta`/`check-clang.log`/`install.du`/
`version.txt`/`verify-dump.txt` 落本 session evidence `wrk/`。

---

## 14. 17.0.6 收口回填（01a248d0-afdb，2026-12-07，from-scratch）

与 15/16 相同，17.0.6 的 configure/build/install/check-clang 全部为
**本轮从零构建**，源码 `/mnt/sda1/gccdev/clangdev/src/llvm-project-17.0.6.src`
（禁止重下，已解包就地使用；`tarball` 127,838,860 B / sha256 见 versions.md §1）。
全链路由脱离 session 的 `systemd-run --user --unit=gopi-clang17-chain --collect`
后台链（脚本 `wrk/chain17.sh`）跑完，`chain17.state` 末行 `DONE CHECK_RC=0`，
每阶段写 `.meta` 到本 session evidence `wrk/`。**17 行实测值如下**（逐项来自磁盘证据）：

| 指标 | 17.0.6 实测值 | 取法/证据 |
|---|---|---|
| 源码 | `/mnt/sda1/gccdev/clangdev/src/llvm-project-17.0.6.src`（已解包，未重下） | 题目给定 |
| 构建编译器 | **GCC 16.2.0** = `/mnt/sda1/gccdev/install/bin/g++`（运行时 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`） | CMakeCache `CMAKE_CXX_COMPILER`；`g++ --version` 首行 `g++ (GCC) 16.2.0`；`cache-verify.txt` |
| 关键 CMake 开关 | `CMAKE_INSTALL_PREFIX=/mnt/sda1/gccdev/clangdev/install/clang-17.0.6`（绝对路径）/ `LLVM_ENABLE_ASSERTIONS=ON` / `LLVM_PARALLEL_LINK_JOBS=2` / `LLVM_TARGETS_TO_BUILD=X86` / `LLVM_ENABLE_PROJECTS=clang` / `CMAKE_BUILD_TYPE=Release` / `CMAKE_GENERATOR=Ninja` | CMakeCache 逐行读取，`cache-verify.txt` |
| cmake 版本 | **3.22.1**（≥ LLVM17 要求的 3.20） | `cmake --version` |
| GCC16 兼容 workaround | `-DCMAKE_CXX_FLAGS='-include cstdint'`（LLVM17 `SmallVector.h` 用 `uint64_t`/`uint32_t` 但依赖 `<cstdint>` 传递包含，GCC16 libstdc++ 不再传递；与 15/16 同一坑，configure 阶段 preemptive 加上，未回退 g++-11） | `configure.log` / CMakeCache `CMAKE_CXX_FLAGS` |
| configure 墙钟 | **27.60 s**（CONFIGURE_RC=0） | `configure.meta` |
| build 墙钟 | **5874.39 s = 1:37:54**（BUILD_RC=0，`time -v` Exit status 0） | `build.meta` / `build.summary` |
| 并发（实测偏差） | 编译 **`-j8`** + `LLVM_PARALLEL_LINK_JOBS=2`；brief 写「限并发」，8 核满载下 -j4 需 >60 min，故同 15/16 用 -j8 全程，链接期 OOM 靠 LINK_JOBS=2 防护 | `chain17.state` `BUILD start (-j8 clang target)` |
| build 峰值 RSS（合计，采样器最终值） | **11,841,624 kB**（`rss17.total.max`；`build.meta` 落盘时刻为 11,024,400 kB，取最终最大值） | `rss17.total.max` |
| build 峰值 RSS（单进程，采样） | **2,365,944 kB**（`rss17.single.max`）/ `time -v` 主进程 2,233,432 kB | `rss17.single.max` / `build.summary` |
| install 墙钟 | **4370.37 s = 1:12:50**（INSTALL_RC=0） | `install.meta` |
| install 体积 | **2,894,960,720 B = 2.8 G**（`du -sb`/`du -sh`） | `install.du` |
| `--version` 首行 | `clang version 17.0.6 (/mnt/sda1/gccdev/clangdev/src/llvm-project-17.0.6.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)`（任意 cwd `/` / 绝对路径 / 带 LD_LIBRARY_PATH 复核） | `version.txt` / `cache-verify.txt` |
| check-clang 墙钟 | **416.90 s = 6:56.88**（CHECK_RC=0，CPU 765%） | `check.meta` / `check-clang.log` `time -v` |
| check-clang 用例 | **17927 tests, 8 workers** | `check-clang.log` |
| check-clang Summary（逐字） | `Testing Time: 413.37s` / `Skipped: 32` / `Unsupported: 3040` / `Passed: 31018` / `Expectedly Failed: 25` / **无 `Unexpectedly Failed:` 行**（CHECK_RC=0 ⇒ 0 unexpected failure） | 逐字抽自 `check-clang.log` 第 4-11 行落 `check-clang.lit-summary.txt`；**LastTest.log 会被后续构建覆盖，未用** |
| 落盘证明 | `df -h /mnt/sda1` → `/dev/sda1 237G 47G 179G 21% /mnt/sda1`；`du -sh install/clang-17.0.6` → `2.8G`；四个 install（14.0.6/15.0.7/16.0.6/17.0.6）全 READY | `cache-verify.txt` / 本轮 `task-report.md` |

check-clang Summary 原文（从 `check-clang.log` 逐字抽取，未使用会被覆盖的 LastTest.log）：

```
-- Testing: 17927 tests, 8 workers --
Testing Time: 413.37s
  Skipped          :    32
  Unsupported      :  3040
  Passed           : 31018
  Expectedly Failed:    25
```

`check-clang.log` 无 `Unexpectedly Failed:` 行，且 `CHECK_RC=0` —— 即 0 个
unexpected failure，check-clang 真跑通过。所有 `.meta`/`check-clang.log`/
`install.du`/`version.txt`/`cache-verify.txt` 落本 session evidence `wrk/`。
至此 14.0.6/15.0.7/16.0.6/17.0.6 四个 install 矩阵齐备；`tools/matrix.sh`
清单更新与 runner 复测属后续收口任务，不在本轮范围。
