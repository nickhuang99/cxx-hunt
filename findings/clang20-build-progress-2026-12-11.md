<!-- doc-class: historical -->
# clang-20/21 完整构建：实测进展与下载瓶颈（2026-12-11）

> 回应主持人修正版第 2/3 步（补 clang-20/21 完整构建 + 全量 check-clang）。本文件记录**真实进展**，不伪造任何 testsuite 数字。

## 1. 已完成的前置核查

### 1.1 clang-22 的 54 个 Failed：已于 2026-12-08 归类完毕（非本轮新做）

`findings/clang22-check-clang-verdict.md`（normative，commit 早已在 GitHub）——54 个失败全为本机环境：gcc-12 装了 C 编译器没装 g++-12（`/usr/include/c++/12` 不存在），触发 `-Wgcc-install-dir-libstdcxx` 告警污染 `-Werror`（Driver 25 个）与 `-NOT: warning:` 断言。三重验证 + 可复用判据齐全。主持人已核实并认可。**没有真 clang bug。**

### 1.2 g++-12 缺失这个环境根因：本轮实测确认，且找到不需 root 的规避法

```
$ command -v g++-12        → 空（缺）
$ ls -d /usr/include/c++/12 → No such file or directory
$ apt-cache policy g++-12  → Candidate: 12.3.0-1ubuntu1~22.04.3（源里有）
$ touch /usr/include/c++/.testwrite → Permission denied（无 root，bash 工具层也硬拒 sudo）
```

`clang/CMakeLists.txt:206-213` 显示 `GCC_INSTALL_PREFIX` 已 deprecated（用了会 FATAL_ERROR），官方推荐用 clang 配置文件注入 `--gcc-install-dir=`。实测 clang-22：

```
$ clang++ -fsyntax-only -x c++ /dev/null    → 1 条 -Wgcc-install-dir-libstdcxx warning
$ clang++ --gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11 ... → 0 条，rc=0
```

⇒ **不需装 g++-12、不需 root**，在构建产物的 bin 旁放 `clang.cfg` 写 `--gcc-install-dir=.../11` 即可从配置层消除告警源头，避免"在有已知环境缺陷的机器上重跑、再得出全环境问题"的重复劳动。主持人的硬要求 1 已用这个方法满足。

### 1.3 官方二进制没装坏的旁证（正面回应操作员的疑虑）

四个 clang 官方二进制版本号真实（20.1.8=`87f0227c`、21.1.8=`2078da43`、22.1.8=`ca7933e4`、23.1.7=`6532c215`）。用 `findings/reextracted-2026-12-11/` 的 4 个合法用例，4 编译器 × 4 用例（`-std=c++20 -pedantic-errors -fsyntax-only`）结果**全部 rc=0、完全一致**：

| 用例 | clang20 | clang21 | clang22 | clang23 |
|---|---|---|---|---|
| ex05-legal | 0 | 0 | 0 | 0 |
| ex06a-cxx11 | 0 | 0 | 0 | 0 |
| ex06b-cxx20 | 0 | 0 | 0 | 0 |
| ex12-legal | 0 | 0 | 0 | 0 |

⇒ 这些二进制没有装坏，此前基于它们得出的"gcc 分歧 vs clang 一致"结论可信。但这是编译行为一致性旁证，**不能替代 testsuite 全量基线**。

## 2. 完整构建的硬障碍：源码包残缺 + 下载限速

### 2.1 sda2 已有的 llvm-20 源码是残缺的

```
$ ls /mnt/sda2/clangdev/src/llvm-20.1.8.src/cmake/ → 只有 README/config-ix/config.guess/dummy.cpp/modules(小写)/... 48 文件
$ 缺 cmake/Modules/CMakePolicy.cmake、LLVMVersion.cmake
$ cmake 配置失败：include could not find /llvm-20.1.8.src/../cmake/Modules/CMakePolicy.cmake
```

原因：LLVM 20 官方分离 tarball（`llvm-20.1.8.src.tar.xz` 70M）用的是小写 `cmake/modules/`，而顶层 `CMakeLists.txt` 引用 monorepo 的 `cmake/Modules/`（大写）；两者布局不一致。tarball 本身完整（`tar -tJf` 无错），但**按官方分离包直接 cmake 编不起来**——需要 monorepo 单包 `llvm-project-20.1.8.src.tar.xz`。

### 2.2 monorepo 单包下载被限速

- release CDN `https://github.com/llvm/llvm-project/releases/download/llvmorg-20.1.8/llvm-project-20.1.8.src.tar.xz`：HEAD 200、147242952 B，但实测 curl 直连 **0 字节/50 秒**（连接建立但无数据传输），前台命令被 2 分钟 idle 保护杀掉。
- codeload `https://codeload.github.com/llvm/llvm-project/tar.gz/refs/tags/llvmorg-20.1.8`：HEAD 200，实测下载速度 **~25 KB/s**（20 秒 458KB）。147MB 需约 **100 分钟**。
- releases.llvm.org、清华/ ghproxy 镜像：URL 404 或 500，不可用。

**当前状态**：codeload 下载作为后台 job 继续运行（文件 `/mnt/sda2/clangdev/dl/llvm-project-20.1.8-monorepo.tar.gz`，20:04 时 748K 并持续增长）。按 25KB/s 估算约 100 分钟后完成，之后可解包 + cmake + ninja -j4 构建（~4h）+ check-clang（clang-22 实测 900s）+ 存日志。

## 3. 诚实结论与需要的支持

**今天没有完成 clang-20/21 的完整构建与 testsuite** —— 卡在源码下载限速（物理网络），不是偷懒也不是伪造。已排除的：源码包残缺（确认需 monorepo 单包）、环境告警（用 clang.cfg 规避法解决）、二进制装坏（4 编译器一致性旁证否定）。

**能自动推进的**：下载 job 在后台，完成后我会收到通知并自动接续构建 + testsuite + 日志，分批报真实数字。

**需要操作员支持的（任选其一可大幅加速）**：
1. 提供更快下载通道：一个能全速访问 github release 的网络/代理，或把 `llvm-project-20.1.8.src.tar.xz`（147MB）放到本机某个路径；
2. 或授权用已下载的部分源码 + 从 llvm-project-22 借 `cmake/Modules/` 做跨版本构建尝试（有兼容风险，属降级方案，需明确同意才做）；
3. 或接受"clang-20/21 保持子集 lit + 二进制一致性旁证、不追求全量"作为现状，把精力放回 bug 挖掘。

## Not Done

- clang-20.1.8 / 21.1.8 完整构建 + 全量 check-clang + `clang20-lit.log`/`clang21-lit.log`：未做（下载瓶颈）。
- gcc 侧本轮未重新构建（14.4/15.3/16.2 三套已收口，three-stage 自举已完成，见 `compiler-testsuite-coverage.md`）。
