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

只编 `clang` 目标（不编 `all`）。

**实测（14.0.6）**：未测 —— 本 session 预算 60 分钟，四版本串行需 2-3 小时
`[估计]`（依据：LLVM 单版本 Release+X86+clang-only+assertions 在 8 核上通常 20-40 分钟）。
于是父 epic 按 **TOO_BIG** 拆成 5 个串行子任务，构建由子任务逐个补齐并回填本节。

---

## 5. 安装

```bash
ninja -C /mnt/sda1/gccdev/clangdev/build/clang-14.0.6 install
/mnt/sda1/gccdev/clangdev/install/clang-14.0.6/bin/clang++ --version | head -2
```

验收：首行必须含 `<v>`（如 `clang version 14.0.6`）。

**实测**：未测（同上，待子任务）。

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

**实测**：未测（同上，待子任务）。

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

**实测**：注册表当前只有 `gcc11 gcc16 clang13 clang14`，**尚未扩到 clang14/15/16/17
四个新构建**（等 install 齐备后由收口子任务改为 clang13/14/15/16/17 并跑通）。

---

## 9. 已知答案点判定

| 用例 | 期望 | 依据 |
|---|---|---|
| `cases/orig/p99505_mem_decltype.C` = `[] (decltype([]{})) {} ();` | 拒绝 | lambda 出现在求值上下文之外的 `decltype` 内 |
| `cases/openpr/h3mtxt_opv.C` | 拒绝 | 类作用域 `consteval` 静态成员模板在定义之前被别名模板调用 |

**实测**（`tools/matrix.sh -c <4 例清单> -C clang13,clang14`，输出落
`/home/nick/.gopi/sessions/01a2484c-dcad-775e-ac07-d9c7dc12728a/matrix-baseline/matrix.tsv`）：

| 用例 | 期望 | clang13 | clang14（系统包 14.0.0） |
|---|---|---|---|
| `p99505` | 拒绝 | 1 / error | 1 / error |
| `h3mtxt-opv` | 拒绝 | 1 / error | 1 / error |
| `ctl_hello` | ok | 0 / ok | 0 / ok |
| `neg_illegal` | 拒绝 | 1 / error | 1 / error |

诊断原文（`matrix-baseline/diag/*.err`，未截断）：

- `p99505`：`error: no matching function for call to object of type '(lambda at ...:2:3)'`
- `h3mtxt-opv`：`error: non-type template argument is not a constant expression`（第 33 行，
  `std::conditional_t<isInline<T>(), ...>`）

两条对照（`ctl_hello` 必须 ok、`neg_illegal` 必须非零）都如期，
说明 runner 的 rc 直取与分类没有把 ok 当 error 或反之。

**未测**：clang 15/16/17 三列——四个新 install 尚未生成。
号码回填由收口子任务做。

---

## 10. 状态：本 session 完成了什么

已完成并实测（可复跑）：

1. 四个 tarball **下载完成**、字节数与 GitHub API 声明**逐一比对一致**、sha256 记录在案。
2. 四份源码**解包完成**（1.4 / 1.5 / 1.6 / 1.8 G）。
3. `llvm-project-14.0.6` 的 **configure 实跑通过**（23.46 s / 239 MB）。
4. `tools/clang-build.sh`（六阶段、可续跑、`--until` 分次执行）与
   `tools/matrix.sh`（含 registry 与用例清单）落库。

未完成（父 epic 已 TOO_BIG 拆为 5 个串行子任务，原因见 §4）：
build / install / check-clang 四版本、matrix registry 扩到 5 个 clang、
矩阵实测、`clang-matrix-versions.md` 的空格回填。
