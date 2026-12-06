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
| 14.0.6 | g++-11 (11.4.0) | **23.46 s** / 239,396 kB | 未测 | 未测 | 未测 | 未测 | 未测 |
| 15.0.7 | 未测 | 未测 | 未测 | 未测 | 未测 | 未测 | 未测 |
| 16.0.6 | 未测 | 未测 | 未测 | 未测 | 未测 | 未测 | 未测 |
| 17.0.6 | 未测 | 未测 | 未测 | 未测 | 未测 | 未测 | 未测 |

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

---

## 3. 已知答案点（p99505 / h3mtxt-opv）

**实测**（`tools/matrix.sh` 跑 `tools/matrix/cases.list` 的四例，`-m fsyntax -s c++20`）：

| 用例 | 期望 | clang13 (13.0.1) | clang14 (14.0.0 包) | clang15 | clang16 | clang17 |
|---|---|---|---|---|---|---|
| `p99505` | 拒绝 | **1 / error** | **1 / error** | 未测 | 未测 | 未测 |
| `h3mtxt-opv` | 拒绝 | **1 / error** | **1 / error** | 未测 | 未测 | 未测 |
| `ctl_hello`（对照，应 ok） | 0 | **0 / ok** | **0 / ok** | 未测 | 未测 | 未测 |
| `neg_illegal`（对照，应拒） | 1 | **1 / error** | **1 / error** | 未测 | 未测 | 未测 |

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

`clang14` 一行指的是**系统包 `/usr/local/bin/clang-14`（14.0.0）**，
不是本矩阵要从源码构建的 `14.0.6`；两者不能混写。

判定规程与「差异 vs 缺陷」的区分见 `devdoc/clang-matrix-recipe.md` §9。
clang15/16/17 三列的空格由收口子任务填。

---

## 4. 证据文件位置（不在 git 内）

- 每版本的 `download.txt` / `extract.txt` / `configure.log` / `build.log` /
  `check-clang.log` 全部落在
  `/home/nick/.gopi/sessions/01a2484c-dcad-775e-ac07-d9c7dc12728a/clang-build-<ver>/`
- 本文件第 1 节的字节数/sha256 来自上述目录的实测记录；
  第 2 节的 configure 数字来自 `clang-build-14.0.6/configure.summary`。
