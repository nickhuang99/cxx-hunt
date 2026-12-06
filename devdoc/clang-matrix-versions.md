# clang 多版本矩阵 · 版本清单（实测）

本文件只写**实测数字**。凡未跑完的格子一律标注为「未测」，不写估计值。
所有命令、日志路径均在文末给出，可逐条复现。

机器：nick-HP，Ubuntu 22.04.5，**8 核** / 14 GB RAM，`/mnt/sda1` 217 GB 可用
统一 prefix 根：`/mnt/sda1/gccdev/clangdev/`
本轮任务：`01a2484c-dcad`（父 epic 已按 TOO_BIG 拆成 5 个串行子任务，
构建成果由子任务逐个补齐；本文件随每个子任务完成追加一行实测值）

---

## 1. 源码获取（已全部完成并校验）

github.com 在本机**直连不可达**（`curl` 返回 `000`，连接超时）；
`api.github.com` 可直连；下载一律走 `https://ghfast.top/` 前缀（实测 ~2.1 MB/s）。

| 版本 | tarball | 字节数 | 与 GitHub API 声明一致 | sha256 |
|---|---|---|---|---|
| 14.0.6 | `llvm-project-14.0.6.src.tar.xz` | 105,618,228 | ✅ | `8b3cfd7bc695bd6cea0f37f53f0981f34f87496e79e2529874fd03a2f9dd3a8a` |
| 15.0.7 | `llvm-project-15.0.7.src.tar.xz` | 110,936,452 | ✅ | `8b5fcb24b4128cf04df1b0b9410ce8b1a729cb3c544e6da885d234280dedeac6` |
| 16.0.6 | `llvm-project-16.0.6.src.tar.xz` | 118,013,488 | ✅ | `ce5e71081d17ce9e86d7cbcfa28c4b04b9300f8fb7e78422b1feb6bc52c3028e` |
| 17.0.6 | `llvm-project-17.0.6.src.tar.xz` | 127,838,860 | ✅ | `58a8818c60e6627064f312dbf46c02d9949956558340938b71cf731ad8bc0813` |

解包后源码树体积（实测 `du -sh`）：

| 版本 | 解包目录 | 体积 |
|---|---|---|
| 14.0.6 | `src/llvm-project-14.0.6.src` | 1.4 G |
| 15.0.7 | `src/llvm-project-15.0.7.src` | 1.5 G |
| 16.0.6 | `src/llvm-project-16.0.6.src` | 1.6 G |
| 17.0.6 | `src/llvm-project-17.0.6.src` | 1.8 G |

> **tarball 命名没有版本断点**（推翻常见说法）：四个 release 上
> `llvm-<v>.src.tar.xz`（LLVM-only，无 `clang/`）与 `llvm-project-<v>.src.tar.xz`
> （monorepo，含 `clang/` `cmake/` `llvm/`）**同时存在**。
> 选 `llvm-project-*` 的理由是它同树含 `clang/`（`-DLLVM_ENABLE_PROJECTS=clang` 的前提），
> 不是版本号。

---

## 2. 构建与安装

| 版本 | 构建器 | configure | build 墙钟 | build 峰值 RSS | install 体积 | `bin/clang++ --version` 首行 | check-clang |
|---|---|---|---|---|---|---|---|
| 14.0.6 | g++-11 (11.4.0)／断言 ON | **23.46 s** / 239,396 kB | **3766.3 s = 1:02:46**（`-j8`；BUILD_RC=0） | **合计 8,313,972 kB（采样）/ 单进程 2,061,988 kB / `time -v` 主进程 1,790,076 kB** | **2,519,582,299 B = 2.4 G**（`du -sb`/`-sh`） | `clang version 14.0.6 (.../clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)` ✅ | **622 s**（29883 tests；Passed 28245 / Skipped 3 / Unsupported 1609 / **Expectedly Failed 26 / Unexpectedly Failed 0**；CHECK_RC=0）✅ |
| 15.0.7 | GCC16.2 (g++ 16.2.0)／断言 ON／`-include cstdint` | **23.39 s 首配 + 7.54 s workaround 重配**（均 rc=0；GNU 16.2.0） | **5022.02 s**（`-j8` 编译 / link jobs=2；BUILD_RC=0） | **合计 9426948 kB（采样）/ 单进程 1905656 kB / time -v 主进程 1912784 kB** | **956018971 B = 918M**（`du -sb`/`-sh`） | `clang version 15.0.7 (/mnt/sda1/gccdev/clangdev/src/llvm-project-15.0.7.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)` ✅ | **1465.07 s**（15570 tests；Passed 29395 / Skipped 31 / Unsupported 1626 / Expectedly Failed 27 / Unexpectedly Failed 0；CHECK_RC=0）✅ |
| 16.0.6 | **GCC 16.2.0** (g++ 16.2.0，`/mnt/sda1/gccdev/install/bin/g++`，需 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`)／断言 ON／`-include cstdint` | **23.42 s**（rc=0；GNU 16.2.0） | **5946.00 s = 1:39:05**（`-j8` 编译 / `LLVM_PARALLEL_LINK_JOBS=2`；BUILD_RC=0） | **合计 12,009,976 kB（采样最终值）/ 单进程 2,326,264 kB / `time -v` 主进程 2,219,992 kB** | **2,771,183,109 B = 2.6 G**（`du -sb`/`-sh`） | `clang version 16.0.6 (/mnt/sda1/gccdev/clangdev/src/llvm-project-16.0.6.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)` ✅ | **394.91 s**（17353 tests；Passed 30316 / Skipped 31 / Unsupported 2889 / Expectedly Failed 26 / Unexpectedly Failed 0（`check-clang.log` 无该行，CHECK_RC=0）；CHECK_RC=0）✅ |
| 17.0.6 | **GCC 16.2.0** (g++ 16.2.0，`/mnt/sda1/gccdev/install/bin/g++`，需 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`)／断言 ON／`-include cstdint` | **27.60 s**（rc=0；cmake 3.22.1 ≥ 17 要求的 3.20） | **5874.39 s = 1:37:54**（`-j8` 编译 / `LLVM_PARALLEL_LINK_JOBS=2`；BUILD_RC=0） | **合计 11,841,624 kB（采样最终值）/ 单进程 2,365,944 kB / `time -v` 主进程 2,233,432 kB** | **2,894,960,720 B = 2.8 G**（`du -sb`/`du -sh`） | `clang version 17.0.6 (/mnt/sda1/gccdev/clangdev/src/llvm-project-17.0.6.src/clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)` ✅ | **416.90 s = 6:56.88**（17927 tests, 8 workers；Passed 31018 / Skipped 32 / Unsupported 3040 / Expectedly Failed 25 / **Unexpectedly Failed 0**（check-clang.log 无该行，CHECK_RC=0）；CHECK_RC=0）✅ |

cmake 命令行（逐字取自 `configure.log`，14.0.6）：

```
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

实测确认行：`-- The CXX compiler identification is GNU 11.4.0`、`-- Configuring done`。

### 本机既有 clang（不属本矩阵构建产物，作对照）

| id | 二进制 | `--version` 首行 |
|---|---|---|
| clang13 | `/mnt/sda1/gccdev/clangdev/install/clang-13/bin/clang++` | `clang version 13.0.1 (https://github.com/llvm/llvm-project 75e33f71c2dae584b13a7d1186ae0a038ba98838)` |

### 14.0.6 全链路实测（已完成；2026-12-06 由 `01a248d0-af96` 回填收口）

| 环节 | 状态 | 实测证据 |
|---|---|---|
| configure | ✅ 完成 | `23.46 s` / 峰值 239,396 kB；CXX=GNU 11.4.0；断言 ON（`CMakeCache`） |
| build | ✅ **3766.3 s = 1:02:46**（`-j8`，BUILD_RC=0） | 2208 步；合计峰值 RSS 8,313,972 kB / 单进程采样 2,061,988 kB / `time -v` 主进程 1,790,076 kB；build 目录 587 MB@1803→705 MB@1958 步 |
| install | ✅ **2 s**（INSTALL_RC=0，峰值 76,424 kB） | 3392 步；install 体积 2,519,582,299 B = 2.4 G（`clang14.du.txt`） |
| `--version` | ✅ 首行含 `14.0.6` | 任意 cwd（`/`）绝对路径复核：`clang version 14.0.6 (.../clang 0b4c75388d8bbbc1780f31e5dc4a746937c59a6e)`；需 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64` |
| check-clang | ✅ **622 s = 10:21.73**（CHECK_RC=0） | 29883 tests / 8 workers；Passed 28245 / Skipped 3 / Unsupported 1609 / **Expectedly Failed 26 / Unexpectedly Failed 0** |

产物落盘证明（本轮任意 cwd 独立复核）：

```
$ df -h /mnt/sda1
/dev/sda1       237G   23G  202G  11% /mnt/sda1
$ du -sh /mnt/sda1/gccdev/clangdev/install/clang-14.0.6
2.4G    /mnt/sda1/gccdev/clangdev/install/clang-14.0.6
```

后台执行链（历史产生方式，数字已落盘，勿重跑）：

```
systemd-run --user --unit=gopi-clang14-chain --collect --same-dir \
  /bin/bash /home/nick/.gopi/sessions/01a2484c-dcad-775e-ac07-d9c7dc12728a/wrk/chain14b.sh
```

脚本按「等前一个 build 结束 → 补建 → install → `clang++ --version` → `du` →
check-clang → 抓 Summary」串行执行，每步写 `.meta` 到 `$EVIDENCE/wrk/`。
`chain14.state` 末行实测 `DONE CHECK_RC=0`。证据已逐文件复制到本 session
`/home/nick/.gopi/sessions/01a248d0-af96-7d0b-b369-998702cba611/wrk/`，
check-clang 的 lit Summary 抽取到 `check-clang.lit-summary.txt`
（原 `check-clang.summary.txt` 为 `MISSING_LASTTESTLOG`——LastTest.log 已被
后续构建覆盖，故以 `check-clang.log` 的 lit 输出为权威来源）。

> Rerun 判据：`wrk/chain14.state` 末行是 `DONE CHECK_RC=0` —— **实测已满足**。
> 不要重跑 build（单项就要 1:02:46）。

---

## 3. 已知答案点（p99505 / h3mtxt-opv）

**实测**（`tools/matrix.sh` 跑 `tools/matrix/cases.list` 的四例，`-m fsyntax -s c++20`）：

| 用例 | 期望 | clang13 (13.0.1) | clang14-sys (14.0.0 包) | clang14 (14.0.6 源码) | clang15 | clang16 | clang17 |
|---|---|---|---|---|---|---|
| `p99505` | 拒绝 | **1 / error** | **1 / error** | 未测 | 未测 | 未测 | 未测 |
| `h3mtxt-opv` | 拒绝 | **1 / error** | **1 / error** | 未测 | 未测 | 未测 | 未测 |
| `ctl_hello`（对照，应 ok） | 0 | **0 / ok** | **0 / ok** | 未测 | 未测 | 未测 | 未测 |
| `neg_illegal`（对照，应拒） | 1 | **1 / error** | **1 / error** | 未测 | 未测 | 未测 | 未测 |

诊断首行（原文取自 `matrix-baseline/diag/*.err`，未截断）：

- `p99505.clang13.err` / `.clang14.err`（两者逐字相同）：
  ```
  cases/orig/p99505_mem_decltype.C:2:3: error: no matching function for call to object of type '(lambda at cases/orig/p99505_mem_decltype.C:2:3)'
  ```
  结论：**clang 13 与 14 都拒绝**，与 13→14 的版本差异无关（不是矩阵能区分出来的点）。

- `h3mtxt-opv.clang13.err`：
  ```
  cases/openpr/h3mtxt_opv.C:33:48: error: non-type template argument is not a constant expression
      using AlternativeImpl = std::conditional_t<isInline<T>(), ...
  ```
  结论：**clang 13/14 都拒绝**，报的是「非类型模板实参不是常量表达式」——
  与预期一致，是**类作用域 consteval 静态成员模板在定义前被别名模板使用**导致的。
  （对照：同一用例在 MSVC 上被接受，在 g++-13.4 上也被拒绝。）

**列名已按 registry 改名**：上一轮的 `clang14` 列实际是系统包
`/usr/local/bin/clang-14`（**14.0.0**），现改名为 `clang14-sys` 保留对照；
新的 `clang14` 列专指本矩阵**源码构建的 14.0.6**（install 就绪后才有值）。
两者版本号不同，**不能混写**——`tools/matrix.sh` 的 registry 已同步。

判定规程与「差异 vs 缺陷」的区分见 `devdoc/clang-matrix-recipe.md` §9。
clang15/16/17 三列的空格由收口子任务填。

---

## 4. 证据文件位置（不在 git 内）

- 每版本的 `download.txt` / `extract.txt` / `configure.log` / `build.log` /
  `check-clang.log` 原始产生在
  `/home/nick/.gopi/sessions/01a2484c-dcad-775e-ac07-d9c7dc12728a/clang-build-<ver>/`
- 本文件第 1 节的字节数/sha256 来自上述目录的实测记录；
  第 2 节的 configure 数字来自 `clang-build-14.0.6/configure.summary`。
- **14.0.6 全链路证据已逐文件复制到本 session**
  `/home/nick/.gopi/sessions/01a248d0-af96-7d0b-b369-998702cba611/wrk/`
  （`build14.meta` / `build14.time` / `rss14.max` / `rss14.single.max` /
  `rss14.samples` / `install14.meta` / `clang14.version.txt` /
  `clang14.du.txt` / `check-clang.meta` / `check-clang.time` /
  `check-clang.log` / `check-clang.lit-summary.txt` / `chain14.state`），
  并在任意 cwd 独立复核 `clang++ --version`、`df -h /mnt/sda1`、`du -sh`。

- **17.0.6 全链路证据已逐文件落在本 session**
  `/home/nick/.gopi/sessions/01a248d0-afdb-7552-887f-534c11610ad0/wrk/`
  （`configure.log` / `configure.meta` / `build.log` / `build.meta` /
  `build.summary` / `rss17.total.max` / `rss17.single.max` / `install.log` /
  `install.meta` / `install.du` / `version.txt` / `check-clang.log` /
  `check-clang.lit-summary.txt` / `check.meta` / `chain17.state` /
  `cache-verify.txt`），并由 CMakeCache 逐行核实 prefix 绝对路径 /
  ASSERTIONS=ON / LINK_JOBS=2 / GCC16.2 编译器；`df -h /mnt/sda1`、`du -sh`
  与任意 cwd `/` 下的 `clang++ --version` 复核见 `cache-verify.txt` 与本轮
  `task-report.md`。check-clang 的 lit Summary 抽自 `check-clang.log` 第 4-11 行
  （`LastTest.log` 被后续构建覆盖，未用）。
