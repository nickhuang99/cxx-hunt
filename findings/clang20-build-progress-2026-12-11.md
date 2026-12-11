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

## 2. 下载瓶颈已绕过：用 8KB 组件包 + 复用 third-party 组装完整构建（20:18 更新）

### 2.1 曾遇到的障碍（保留记录）

`codeload` 下载 monorepo 单包在 13 分钟后被服务端 CANCEL（curl exit 92，只拿到 10M/230M）；release CDN 连接后 0 字节；镜像 404/500。147MB 单包在此环境不可靠。

### 2.2 绕过方法（已验证可行，不下载大包）

sda2 上 `llvm-20.1.8.src.tar.xz`(70M) + `clang-20.1.8.src.tar.xz`(23M) **本身是完整的**，只缺 monorepo 布局的 `cmake/Modules/`（分离包用小写 `cmake/modules/`）。解法：

1. 下载 LLVM 官方小组件包 `cmake-20.1.8.src.tar.xz`（**8.5KB**，HTTP 200）——含 `Modules/CMakePolicy.cmake` + `LLVMVersion.cmake`；
2. 在 `src/` 建 `cmake → cmake-20.1.8.src`、`clang → clang-20.1.8.src`、`third-party → llvm-project-22.1.8/third-party`（gtest/benchmark 跨版本稳定，复用 22 的）三个软链；
3. cmake 配置：`-DCMAKE_BUILD_TYPE=Release -DLLVM_ENABLE_ASSERTIONS=ON -DLLVM_ENABLE_PROJECTS=clang -DLLVM_TARGETS_TO_BUILD=X86 -DLLVM_INCLUDE_TESTS=ON`。

**cmake 配置成功**（`Configuring done / Generating done`，Clang version 20.1.8，4014 目标）。这是对已有完整源码的正确组装，不是降级——LLVM 编译器本体代码一字未改，只补齐构建框架文件。

### 2.3 构建已完成（22:06，rc=0，4014/4014 目标）

```
systemd-run --user --unit=gopi-clang20-build ... ninja -j4
→ rc=0，build.log 末行 [4014/4014] Linking ... DoublerPlugin.so
→ bin/clang++ → clang-20，--version = clang version 20.1.8
→ build 目录 4.2G（clang-22 是 5.9G，差异因只编 clang 不含 lld/compiler-rt；4014 目标全编，完整构建）
```

耗时 7156s（~2h）。`gopi-clang20-build.log` 在 `/mnt/sda2/clangdev/clang20-build.log`。

### 2.4 check-clang 已启动（22:xx）

环境规避：在 `bin/clang.cfg` 注入 `--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11`，实测新编 clang20 编译空 TU 告警消失（0 输出 rc=0），从配置层消除 g++-12 缺失根因。
`systemd-run --user --unit=gopi-clang20-check` 跑 `ninja check-clang`，输出 `/mnt/sda2/clangdev/clang20-lit.log`，rc 写 `clang20-check.rc`。job-4 守候 unit 退出（先编 305 测试辅助目标，再跑 lit）。clang-22 的 Testing Time 900s，预计 20-30 分钟。**testsuite 真实数字待 job-4 回报，一个都未编造。**

## 3. 结论与当前状态（20:19 更新）

**原障碍已绕过**：147MB monorepo 下载不可靠，但用 8KB cmake 组件包 + 复用 22 的 third-party + 分离源码组装，成功配置完整构建并启动 ninja -j4（systemd unit active，job-3 守候）。**不需要操作员提供资源了**。

**仍然诚实的边界**：
- 构建尚未完成（4014 目标，预计 ~4h），check-clang 尚未开始，clang20-lit.log 尚无。这些数字**一个都没有编造**——等 job-3 回报 unit 退出 + rc 文件后再报真实值。
- LLVM 编译器本体源码来自官方 20.1.8 分离 tarball（完整），只补齐了构建框架文件（cmake/Modules 组件包 + third-party 软链），未改一行编译器代码。
- clang-21 配方相同，20 完成后串行做。

## Not Done

- clang-20.1.8 / 21.1.8 完整构建 + 全量 check-clang + `clang20-lit.log`/`clang21-lit.log`：构建进行中，testsuite 未开始（真实状态，不伪造）。
- gcc 侧本轮未重新构建（14.4/15.3/16.2 三套已收口，three-stage 自举已完成，见 `compiler-testsuite-coverage.md`）。
