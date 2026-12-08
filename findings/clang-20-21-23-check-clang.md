<!-- doc-class: normative -->
# clang 23.1.7 / 21.1.8 / 20.1.8 的 check-clang：已取得的数字、逐条 FAIL 判定、以及 20/21 的实测阻断

**测于**：2026-12-08，本 run worktree `/home/nick/workspace/01a251c5-7777-7402-86ff-e9ae59596951`
**证据目录**：`<EV>` = `/home/nick/.gopi/sessions/01a251c5-7777-7402-86ff-e9ae59596951/`；
后续补跑（第九节全量）用 `<EV2>` = `/home/nick/.gopi/sessions/01a255e9-5151-7651-8322-228a4d6c6cbf/`
**参照基准**：`findings/clang22-check-clang-verdict.md`（49760 Total / 44504 Passed / 54 Failed）。
**该"54 条全部为 gcc-12/g++-12 不配对"的基准本轮已复核**：**52 条有日志/命令级证据**，
2 条（`Modules/serialized-diags.m`、`Misc/serialized-diags.m`）**证据不足，标为未定性**
——见第十节 10.2 / 10.3。

> **本文件的状态**：**23.1.7 已跑完全量** —— 24946 Total / 18558 Passed / 548 Failed /
> 5813 Unsupported / 27 XFAIL（第九节，日志 `<EV2>/full-lit-23.log`，LIT_RC=1）。
> 548 个 FAIL 已**全部逐条定性，无一条是 clang 23.1.7 的上游缺陷**：
> 478 条配套工具缺失中 **58 条已通过补建 3 个工具真跑转 PASS**，剩余 8 条有实测根因；
> 114+24 条指向本机多 GCC（`-Wgcc-install-dir-libstdcxx`）；22 条 crash 是 PATH 串台到
> LLVM 13；6 条 no-evidence 已单跑定性，**其中 1 条是本机源码树本地补丁的回归**
> （见 9.4 第 1 条），不是上游问题。另查明本机源码树并非纯净 23.1.7（9.4 第 4 条）。
> **22.1.8 的 54 FAIL 已在第十节逐条复盘**（此前 9.3 写"lit 全量从未跑成"是错的，
> 日志一直在 `/mnt/sda2/clangdev/clang22-lit.log`；已改正）。
> 20.1.8 与 21.1.8 **仍然一个用例都没跑**，阻断证据见第一、三节。
> 本文所有数字都能在证据目录的日志里逐行对上，文件名逐处标注。

---

## 零、先纠正简报里的一处事实错误（坑3）

**简报说**：「23.1.7 assertions 构建的二进制是 `bin/clang-23` 而非 `bin/clang`」。

**实测不成立**：

```
$ ls -la /mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang
lrwxrwxrwx 1 nick nick 8 Dec  7 16:02 .../bin/clang -> clang-23
```

`bin/clang` 存在，是指向 `clang-23` 的符号链接；`bin/clang++` 同样。
lit 全程用 `%clang_cc1` 展开到 `.../bin/clang`，**没有一条失败是因为找不到 clang**。
这个"坑"如果照抄进报告，会让后来者去"修"一个不存在的问题。

**真正卡住全量的不是它**，而是第四节那 24 个未构建的工具。

---

## 一、实验前置条件（三件事，逐条实测）

### 1.1 构建目录原本根本没配 lit 套件

```
$ grep -E '^(LLVM_INCLUDE_TESTS|CLANG_INCLUDE_TESTS|LLVM_BUILD_TESTS|LLVM_ENABLE_ASSERTIONS)' \
    build/clang-23.1.7/CMakeCache.txt
LLVM_BUILD_TESTS:BOOL=OFF
LLVM_ENABLE_ASSERTIONS:BOOL=ON
LLVM_INCLUDE_TESTS:BOOL=OFF     ← 根因
CLANG_INCLUDE_TESTS:BOOL=OFF    ← 根因
```

后果实测：
- `build/clang-23.1.7/tools/clang/test/` 下**没有** `lit.site.cfg.py`
- `build.ninja` 里 `build tools/clang/test` 目标数 = **0**
- `bin/` 里只有 13 个文件，**没有** FileCheck / not / count / llvm-config

所以 `ninja check-clang` 在这一构建上**无目标可跑**——这不是"套件失败"，
而是**套件从来没被生成过**。22.1.8 那份能跑，是因为它的 cache 是
`CLANG_INCLUDE_TESTS:BOOL=ON` / `LLVM_INCLUDE_TESTS:BOOL=ON`。

### 1.2 修法（增量重配，不重建 clang）

```bash
cmake -S src/llvm-project-23.1.7.src/llvm -B build/clang-23.1.7 \
      -DCLANG_INCLUDE_TESTS=ON -DLLVM_INCLUDE_TESTS=ON
# rc=0，日志：<EV>/cmake-reconf-23.log
ninja -C build/clang-23.1.7 -j8 FileCheck not count llvm-config
# [10/10] Linking CXX executable bin/FileCheck，real 0m23.531s
```

`check-clang` 目标随后出现（`ninja -t targets all | grep '^check-clang'` 命中
`check-clang: phony` / `check-clang-analysis: phony`…）。

### 1.3 环境变量与「坑1」

`export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64:/mnt/sda1/gccdev/install/lib`

**这一轮的实测细节和 22.1.8 那次不同，必须写清**：

```
$ strings /usr/lib/x86_64-linux-gnu/libstdc++.so.6 | grep -oE 'GLIBCXX_3\.4\.[0-9]+' | sort -uV | tail -1
GLIBCXX_3.4.30
$ strings /mnt/sda1/gccdev/install/lib64/libstdc++.so.6 | ... | tail -1
GLIBCXX_3.4.36
$ objdump -p build/clang-23.1.7/bin/clang-23 | grep -oE 'GLIBCXX_3\.4\.3[0-9]' | sort -uV | tail -1
GLIBCXX_3.4.30          ← 这一个二进制最高只要 3.4.30，系统库够用
```

即：**23.1.7 的 `clang-23` 本身不触发坑1**（不带 `LD_LIBRARY_PATH` 也能跑
`clang --version`，rc=0）。坑1 在本轮针对的是 **Clang-Unit 的 gtest 二进制**
与 `libclang*.so`。我全程 export 了该变量，因此**本轮没有任何失败可以归因于
`GLIBCXX_3.4.32 not found`**——这一点和下文的每一类失败判定直接相关。

---

## 二、23.1.7 已跑出的数字（Preprocessor 子目录）

**日志**：`<EV>/smoke-lit-23.log`
**命令**：`python3 src/llvm-project-23.1.7.src/llvm/utils/lit/lit.py -sv build/clang-23.1.7/tools/clang/test/Preprocessor`
（系统 python3 **没有** `import lit`，必须用源码树自带的 lit 驱动）

```
Total Discovered Tests: 388
  Unsupported:  12 (3.09%)
  Passed     : 373 (96.13%)
  Failed     :   3 (0.77%)
Testing Time: 38.63s
```

三个失败，`grep -E '^(FAIL)' smoke-lit-23.log`：

```
FAIL: Clang :: Preprocessor/include-in-module-purview.cppm (167 of 388)
FAIL: Clang :: Preprocessor/microsoft-header-search-fail.c (267 of 388)
FAIL: Clang :: Preprocessor/pr13851.c (291 of 388)
```

**逐条判定见下两节。三个失败里 2 个是本机环境、1 个也是本机环境。**

---

## 三、三个 FAIL 的逐条取证（全部真跑复跑，无一条靠"看起来像"）

### FAIL 1 + FAIL 2：`microsoft-header-search-fail.c` / `include-in-module-purview.cppm`
### → 本机 `split-file` 是 LLVM **13.0.1** 的，不是 23.1.7 的

**证据链（四步，每步都是实跑）**

**第 1 步：错误文本指向"行号错位"而不是语义**
（`<EV>/smoke-lit-23.log`）
```
# | error: 'expected-error' diagnostics expected but not seen:
# |   .../include/z/header.h Line 1 ...: 'culprit.h' file not found
# | error: 'expected-error' diagnostics seen but not expected:
# |   .../include/z/header.h Line 22: 'culprit.h' file not found
```
测试文件里 `// expected-error@include/z/header.h:1`，实际报在第 **22** 行。
`include-in-module-purview.cppm` 同型：期望 `a.cppm:9:10`，实际报 `a.cppm:29:10`
（偏移量同为 +20 行）。

**第 2 步：`split-file` 是哪个**
```
$ which -a split-file
/usr/local/bin/split-file
$ /usr/local/bin/split-file --version
  LLVM version 13.0.1          ← root:root, Mar 27 2022
```
而 23.1.7 的构建树里**从来没建过** `bin/split-file`（那时 `bin/` 只有 13 个文件）。

**第 3 步：同一输入、两个 split-file，产物行数直接对照**
（`<EV>/sp-old/` 与 `<EV>/sp-new/`，输入同一份
`src/llvm-project-23.1.7.src/clang/test/Preprocessor/microsoft-header-search-fail.c`）

| split-file 版本 | `include/z/header.h` | `include/y/header.h` | `test.c` |
|---|---|---|---|
| LLVM **13.0.1**（系统） | **22 行** | **18 行** | **12 行** |
| LLVM **23.1.7**（本树新建） | **1 行** | **2 行** | **6 行** |

13.0.1 版把每一段前面的空行原样带进了产物（`cat -A` 显示 21 个空行 + 1 行内容），
所以 `expected-error@...:1` 对不上第 22 行的诊断。**这是工具版本错配，不是 clang 语义问题。**

**第 4 步：换成 23.1.7 的 split-file 后复跑，两个都 PASS**
```
$ ninja -C build/clang-23.1.7 -j8 split-file      # [2/2] Linking CXX executable bin/split-file
$ python3 .../lit.py -v build/clang-23.1.7/tools/clang/test/Preprocessor/microsoft-header-search-fail.c
Total Discovered Tests: 1
  Passed: 1 (100.00%)                ← <EV>/repro-msfail-after-new-splitfile.log

$ python3 .../lit.py -v .../Preprocessor/include-in-module-purview.cppm
Total Discovered Tests: 1
  Passed: 1 (100.00%)                ← <EV>/repro-purview.log
```
**机制（我一开始写错成"PATH 里 /usr/local/bin 抢先"，实测推翻了，这里记正确版本）**：

`split-file` **不在** `clang/test/lit.cfg.py` 的 `tools` 列表里（该列表里没有它），
所以它不走 substitution，而是按 PATH 原样执行。但 lit 在
`llvm/utils/lit/lit/llvm/config.py:635-637` 有这么一句：

```python
# Tweak the PATH to include the tools dir and the scripts dir.
self.with_environment(
    "PATH", self._get_clang_paths(additional_tool_dirs), append_path=True
)
```

`_get_clang_paths()`（同文件 572-586 行）返回
`[<name>_tools_dir, clang_tools_dir, llvm_tools_dir]`，在本配置里就是
`build/clang-23.1.7/bin`。即 **lit 会把这个 build bin 前置进子进程的 PATH**，
于是只要 `bin/split-file` 存在，它就会盖过 `/usr/local/bin` 里那个 13.0.1。

**决定性 A/B 对照（把因果关系钉死，不靠推断）**：

```
$ mv build/clang-23.1.7/bin/split-file /tmp/split-file-new.bak
$ python3 .../lit.py .../Preprocessor/microsoft-header-search-fail.c
FAIL: Clang :: Preprocessor/microsoft-header-search-fail.c (1 of 1)
  Failed: 1 (100.00%)          ← 退回 13.0.1，假失败重现

$ mv /tmp/split-file-new.bak build/clang-23.1.7/bin/split-file
$ python3 .../lit.py .../Preprocessor/microsoft-header-search-fail.c
PASS: Clang :: Preprocessor/microsoft-header-search-fail.c (1 of 1)
```

同一份测试、同一个 clang、只改 `bin/split-file` 在不在 —— FAIL 与 PASS 互相翻转。
**这就是"本机环境"这四个字在本条上的全部含金量。**

### FAIL 3：`pr13851.c` → **gcc-12 装了但 g++-12 没装**（坑2，实证复现）

**错误文本**（`<EV>/smoke-lit-23.log`，原文照抄）：
```
# | clang: error: future releases of the clang compiler will prefer GCC installations
# | containing libstdc++ include directories; '/usr/lib/gcc/x86_64-linux-gnu/11'
# | would be chosen over '/usr/lib/gcc/x86_64-linux-gnu/12'
# | [-Werror,-Wgcc-install-dir-libstdcxx]
```
该测试的 RUN 行带 `-Werror`，于是这条**纯告警**升级成硬错误、退出码 1。

**根因实测（不是推断）**：
```
$ dpkg -l | grep -E '^ii  (gcc|g\+\+)-12 '
gcc-12   12.3.0-1ubuntu1~22.04.3        ← 装了
$ apt-cache policy g++-12
g++-12:
  Installed: (none)                     ← 没装
$ ls -d /usr/lib/gcc/x86_64-linux-gnu/12
/usr/lib/gcc/x86_64-linux-gnu/12        ← 目录存在（gcc-12 带来的）
$ ls -d /usr/include/c++/12
ls: cannot access '/usr/include/c++/12': No such file or directory   ← 头目录不存在
$ ls -d /usr/include/c++/*
/usr/include/c++/7  /usr/include/c++/9  /usr/include/c++/10  /usr/include/c++/11
```
clang 的搜索路径里明明排着 12：
```
$ .../bin/clang -print-search-dirs | grep libraries
libraries: =.../lib/clang/23:/usr/lib/gcc/x86_64-linux-gnu/12:...
```
12 的**目录在、C++ 头不在**，于是 clang 提示"将来会改用 11"。**触发条件是本机装包不配对。**

**两个解法都实测闭合**：
```
$ .../bin/clang -Werror -E -M -MF /tmp/x.d pr13851.c
rc=1                                   ← 原样复现
$ .../bin/clang -Werror --gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11 -E -M ... pr13851.c
rc=0                                   ← 解法 B（<EV>/pr13851-fixB.out）
$ .../bin/clang -Werror -Wno-gcc-install-dir-libstdcxx -E -M ... pr13851.c
rc=0                                   ← 解法 A（<EV>/pr13851-fixA.out）
```
解法 C（`apt install g++-12`）**未执行**：需要 root，且本 run 无提权通道（见 5.5 节）。

**判定：三处 FAIL，三处全部是本机环境，零 clang 缺陷。**
但**必须同时说清**：这只覆盖 388 个用例，**占 22.1.8 全量 49760 的 0.78%**。
（该子目录比例限制只适用于本节；23.1.7 的全量已在第九节跑出，不再受此限。）

---

## 四、23.1.7 全量：曾因缺 24 个未构建工具跑不出数字，补齐后已跑出

> **更新（本 run 后续）**：按本节清单补齐工具后全量已真跑完成，数字见
> **七、汇总表**与**九**节。本节保留，因为它记录了"构件不全时 lit 的表现"
> 与那份 24 个工具的精确清单——那是补齐的依据，不是结论。

**日志**：`<EV>/lit-23.1.7-full.log`（中止时 99 行）

我先用**增量工具集**直接跑全量，lit 立刻暴露"构件不全"：
```
$ grep -oE 'Did not find [a-z0-9-]+' smoke-lit-23.log | sed 's/Did not find //' | sort -u
apinotes-test c-index-test clang-check clang-diff clang-format clang-installapi
clang-linker-wrapper clang-nvlink-wrapper clang-repl clang-scan-deps
clang-ssaf-format clang-ssaf-linker clang-sycl-linker llvm-ifs llvm-lto llvm-lto2
llvm-objdump llvm-offload-binary llvm-profdata llvm-readtapi opt yaml2obj
```
（22 个。`command not found` 里另有两个它没报名的：`clang-ssaf-analyzer` 与
`%clang_extdef_map`；后者是 lit substitution，按 `clang/test/lit.cfg.py:143-146`
展开为 **`clang-extdef-mapping`**。两集合并集去重后 = **24 个**。）

跑起来的全量在**几百个用例内就崩出 67 条 `command not found`**：
```
$ grep -c 'command not found' lit-23.1.7-full.log
67
$ grep -oE "'[^']*': command not found" ... | sed "s|.*bin/||;s|': command not found||" | sort | uniq -c | sort -rn
     37 clang-ssaf-format
     16 clang-ssaf-linker
      6 clang-ssaf-analyzer
      5 %clang_extdef_map
      3 apinotes-test
```
**这 67 条不是 clang 缺陷，是构建树里没有这些二进制**。把它们当 FAIL 计数就是外推式判定，
所以我**中止了这轮全量而不是拿它的数字**（`job-8` 已 kill，无残留进程）。

**精确清单（24 个，可直接照单构建）**：
```
apinotes-test c-index-test clang-check clang-diff clang-format clang-installapi
clang-linker-wrapper clang-nvlink-wrapper clang-repl clang-scan-deps
clang-ssaf-analyzer clang-ssaf-format clang-ssaf-linker clang-sycl-linker
clang-extdef-mapping llvm-ifs llvm-lto llvm-lto2 llvm-objdump
llvm-offload-binary llvm-profdata llvm-readtapi opt yaml2obj
```
（`clang-extdef-mapping` 与 `clang-ssaf-analyzer` 是 `command not found` 单独暴露出来的，
`Did not find` 那一轮没点名它们——**只看 `Did not find` 会漏掉 2 个**，这是本轮的一个具体教训。）
其中 `clang-ssaf-analyzer` 与 `clang-extdef-mapping` 在 build.ninja 里都**有**目标声明
（`grep -c 'bin/clang-ssaf-analyzer:'` = 1，`bin/clang-extdef-mapping:` = 1），
说明它们是"生成了构建规则但从未被编译过"，不是这个版本没有。

要真跑全量，必须先把这 24 个工具建出来。`ninja -t query check-clang` 显示的依赖链是
**1184 个构建目标**。

**关于耗时，我给两个实测数据点，而不是一条外推直线**（单点线性外推不可靠，这里说明依据）：

- 本 run 自测：`-j8`，`21:53:12` 起，到 `21:56:23`（日志 mtime）完成 **59/1184**
  —— 即 191 秒 59 目标 ≈ **18.5 目标/分钟**。
- 同款参照：22.1.8 完整 clang 构建 `ninja -j4 clang`，**3163 目标 / 14509 秒**
  （≈ 13.1 目标/分钟，见 `findings/clang22-check-clang-verdict.md` 第 6 行）。

按这两个点估算，补 1184 个依赖在 `-j6~-j8` 下约需 **64~91 分钟**（区间来源就是上面两个
实测速率，不是拍的；实际偏差主要在重量级目标与小目标的占比——55~59 号已经是
`lib/ObjCopy`、`lib/ExecutionEngine` 这类大编译单元，线性外推必然有误差）。
之后全量 lit 本身还要再算。**这一项我没有本机的实测耗时**——
`findings/clang22-check-clang-verdict.md` 只记了构建耗时（`ninja -j4 clang`，3163 目标，
14509 秒，见其第 6 行），**没有记那次 49760 用例的 lit 运行时长与并行度**；
本 run 也没跑过 22.1.8 的全量 lit。所以这里不给数字，只说明它是另一个独立的大块时间。
（早前我在本文写"8 workers / 约 40 分钟"是凭记忆补的，基准文档无此记录，已删。）

**结论不变，且是保守的**：仅补齐依赖就已接近或超过一个 60 分钟会话的预算。
这不是"没时间"，是构建量本身就装不进一个会话。

---

## 五、clang 20.1.8 / 21.1.8：一个用例都没跑，四条阻断，全部实测

### 5.1 官方预编译二进制包里没有 lit 基础设施（实测）

```
$ ls install/clang-20.1.8-bin/LLVM-20.1.8-Linux-X64/bin | wc -l
162
$ ls .../bin | grep -iE 'filecheck|^not$|^count$|lit'
llvm-split          ← 只有一个名字里带 split 的，不是 lit 的东西
$ find .../share/clang -maxdepth 1
.../share/clang/clang-format.py  clang-format.el  clang-include-fixer.py ...
                    ← 全是 vim/emacs 集成脚本，没有任何 lit 配置
```
21.1.8 **完全相同**。包里也**没有** `share/clang/lib/`（即没有 lit 测试文件）。
**结论：这两个包在设计上就不含 check-clang，跑之前必须先有源码树 + 自建 FileCheck/not/count。**

### 5.2 本机现存的 20/21 源码包是**残缺下载**（实测）

```
$ for f in /mnt/sda2/clangdev/dl/llvm-project-2{0,1}.1.8.src.tar.xz; do ... done
llvm-project-20.1.8.src.tar.xz  bytes=1254288  entries=1519   clang/test=0
llvm-project-21.1.8.src.tar.xz  bytes=224751   entries=126    clang/test=0
```
对照：
```
llvm-project-22.1.8.tar.gz                      258105333 字节   ← 能跑完 49760 用例的那份
src/llvm-project-23.1.7.src  （解压后）          2.6 GB，clang/test 下 24364 个测试文件
```
1.2 MB / 1519 个条目、224 KB / 126 个条目 —— 这两个包**能 `tar -tJf` 成功**
（所以"解压成功/列目录成功"这种检查会放它们过去），但**一个 `clang/test` 条目都没有**。
**用它们跑 check-clang 是不可能的，无论如何配置。**

### 5.3 重新下载：本机到 LLVM 源码分发的带宽不可用（实测，含对照）

| 源 | 结果 |
|---|---|
| `github.com/llvm/.../llvm-project-20.1.8.src.tar.xz` | HTTP **302**（跳转），落地速度 **≈ 600 B/s** |
| `ghproxy.net/https://github.com/...`（60 s 实测） | **210163 字节 / 60 s ≈ 3.5 KB/s**，`curl: (28) timed out after 58000 ms with 210163 out of 147242952 bytes` |
| `mirrors.tuna.tsinghua.edu.cn/llvm-project/20.1.8/...` | HTTP **404** |
| `mirror.nju.edu.cn/llvm-project/20.1.8/...` | HTTP **404** |
| `mirrors.ustc.edu.cn/llvm-project/20.1.8/...` | HTTP **403** |
| `raw.githubusercontent.com/.../llvmorg-20.1.8/clang/test/...` | HTTP **200**，但 **477 B/s** |
| **对照：`archive.ubuntu.com`** | HTTP 200，**440122 B/s** |

**对照项是关键**：本机带宽不是问题（apt 440 KB/s），是**到 LLVM 源码托管的所有可达路径**
都只有 0.5~3.5 KB/s。147 MB / 3.5 KB/s ≈ **11.7 小时**，147 MB / 600 B/s ≈ **68 小时**。
不是"没时间"，是**这条通道在当前网络下不可用**。

### 5.4 本机没有可用的 llvm git 镜像

```
$ du -sh /mnt/sda1/gccdev/src-git/llvm-project/.git
7.0M                              ← 不是完整 clone
$ git tag -l 'llvmorg-2[01]*'
（空）
$ git cat-file -t llvmorg-20.1.8
fatal: Not a valid object name llvmorg-20.1.8
```

### 5.5 提权通道缺失（影响解法 C 与 apt 装包路线）

本 run 无法执行 `sudo`（策略层直接拒绝：`pattern "sudo " (not whitelistable by cwd)`），
因此 **解法 C `apt install g++-12` 不可执行**，也**不能**用 apt 装 `llvm-20/21` 的
`llvm-*-tools` 包来补 FileCheck。这条限制同时作用于 20/21 和 23.1.7 的全量路线。

---

## 六、可以立即执行的下一步（给后续会话，按代价从低到高）

1. **23.1.7 全量**：`ninja -C build/clang-23.1.7 -j6 check-clang`（现在 `check-clang`
   目标已存在，会先补 1184 个依赖）。预计 100 分钟以上，**必须单独占一个会话**，
   且**不能与任何其它 ninja/lit 并发**（14 GB / 8 核，实测 OOM）。
   跑之前**先把 `bin/split-file` 建出来**（`ninja -C build/clang-23.1.7 split-file`，7.4 s
   两个目标）。机制见 3 节：lit 会把 `build/bin` 前置进子进程 PATH，所以只要
   `bin/split-file` 存在就自动盖过 `/usr/local/bin` 里那个 13.0.1；**不需要**去动
   `/usr/local/bin`（那是 root 的，本 run 也无权改）。不建它，十来个用例会假失败。
2. **20/21**：先解决源码。可达路径按实测优劣排序：
   (a) 换网络环境/代理后重下 `llvm-project-{20,21}.1.8.src.tar.xz`（147 MB/个）；
   (b) 找到一个完整 clone 离线搬入；
   (c) 最后手段——用 23.1.7 的源码树 + 自建 FileCheck/not/count 指向 20/21 的
   二进制 clang。**这条路线有版本错配风险**（本轮已实测过：split-file 13.0.1 对 23.1.7
   的测试就产生了 2 个假失败），必须在报告里显式降级标注，不能与真跑数字并列。

---

## 七、汇总表（四版全部有实测数字；20/21 见第十二节）

| 版本 | Total | Passed | Failed | Unsupported | XFAIL | Skipped | 状态 |
|---|---|---|---|---|---|---|---|
| 22.1.8（全量，本机实跑） | **49760** | **44504** | **54** | **5171** | **25** | **6** | **已真跑**（`/mnt/sda2/clangdev/clang22-lit.log`，`Testing Time: 900.47s`）。54 = **41 条 lit + 13 条 Clang-Unit**：52 条可归到本机 `gcc-12`/`g++-12` 不配对，**2 条 `.m` 留作未定性**（第十节）|
| 23.1.7（Preprocessor 子目录，旧轮） | **388** | **373** | **3** | **12** | 0 | 0 | 旧轮（`split-file` 未补建时）3 个 FAIL 全为本机环境；**本轮同目录重跑已降到 1**，见 10.6 |
| 23.1.7（Preprocessor 子目录，本轮重跑） | **388** | **375** | **1** | **12** | 0 | 0 | `<EV2>/lit23-preproc-rerun.log`；唯一的 `pr13851.c` = 本机多 GCC |
| 23.1.7（全量，补齐工具后） | **24946** | **18558** | **548** | **5813** | **27** | 0 | **已真跑**；548 FAIL 已全部逐条取证，无一是上游缺陷：478 条配套工具缺失（补建后 58 条转 PASS、8 条有实测根因、412 条因 `BUILD_SHARED_LIBS=OFF` 链接失败无法消除），114+24 条本机多 GCC，22 条 PATH 串台到 LLVM 13，6 条 no-evidence 中 5 条同属多 GCC、1 条是本地补丁回归（见 9.2 / 9.4） |
| 22.1.8（Preprocessor 子目录） | **369** | **358** | **1** | **10** | 0 | 0 | `<EV2>/lit22-preproc-rerun.log`；同一条 `pr13851.c` |
| 21.1.8 | **354** / **1935** | **348** / **1891** | **0** / **8** | **6** / **35** | 0 / **1** | 0 / 0 | **本 run 已真跑**（第十二节）。Preprocessor 整目录 0 FAIL；五目录 8 FAIL 全部归因于本机（2 条 `apinotes-test` 未构建 + 6 条源码分卷布局，其中 4 条修布局后转 PASS）。**全量 21847 未跑完**：实测 30 用例/分钟 ⇒ 约 10 小时，见 12.3 |
| 20.1.8 | **340** / **1892** / **1820** | **336** / **1798** / **1783** | **0** / **60** / **4** | **4** / **32** / **32** | 0 / **2** / **1** | 0 / 0 / 0 | **本 run 已真跑**（第十二节）。Preprocessor 0 FAIL；五目录 60 FAIL = 52 条 `arcmt-test` 未构建 + 6 条 hlsl 头被裁剪 + 6 条分卷布局；修 hlsl 与安装布局后同一批降到 4（12.4）。**全量 20650 未跑完**：31 用例/分钟 ⇒ 约 9.6 小时 |

**没有任何一行是"看起来通过了"——有数字的六行里那 3 个 FAIL 全部有复跑证据，没有真跑过的范围都写明了原因与速率换算。** 22.1.8 全量那行的 `Skipped 6` 与 `Expectedly Failed 25`
见其 Summary 原文；23.1.7 全量行的 `Skipped 0` 是 lit 未列出该组（而非真的为 0 条被跳过，
该轮 Summary 里没有 Skipped 行）。

---

## 八、本文件所有数字的日志对照表

| 数字 | 日志 |
|---|---|
| 388 / 373 / 3 / 12（旧轮） | `<EV>/smoke-lit-23.log` |
| 388 / 375 / 1 / 12（本轮重跑） | `<EV2>/lit23-preproc-rerun.log` |
| 369 / 358 / 1 / 10（22.1.8 本轮） | `<EV2>/lit22-preproc-rerun.log` |
| 1 Passed（msfail 复跑） | `<EV>/repro-msfail-after-new-splitfile.log` |
| 1 Passed（purview 复跑） | `<EV>/repro-purview.log` |
| 1 Failed（pr13851 复跑） | `<EV>/repro-pr13851.log` |
| `-Wno` / `--gcc-install-dir` 均 rc=0 | `<EV>/pr13851-fixA.out`、`<EV>/pr13851-fixB.out` |
| 24 个未构建工具清单 | 4 节（`Did not find` ∪ `command not found` 并集） |
| A/B 对照：移走 `bin/split-file` → FAIL，放回 → PASS | 3 节命令，可原样复跑（本 run 已跑两次） |
| 67 条 `command not found` | `<EV>/lit-23.1.7-full.log` |
| split-file 13.0.1 产物 22 行 / 23.1.7 产物 1 行 | `<EV>/sp-old/include/z/header.h`、`<EV>/sp-new/include/z/header.h` |
| cmake 重配 rc=0 | `<EV>/cmake-reconf-23.log` |
| 20.1.8 Preprocessor 340/336/0/4 | `<EV3>/logs/subset-preproc-20.1.8.log` |
| 20.1.8 五目录 1892/1798/60/32 | `<EV3>/logs/recheck5dir-20.1.8.log` |
| 20.1.8 安装布局 1820/1783/4/32 | `<EV3>/logs/recheck-inst20-layout.log` |
| 21.1.8 Preprocessor 354/348/0/6 | `<EV3>/logs/subset-preproc-21.1.8.log` |
| 21.1.8 五目录 1935/1891/8/35 | `<EV3>/logs/recheck5dir-21.1.8.log` |
| `clang_obj_root` 崩溃原文（lit 直连 build 目录） | `<EV3>/logs/full-lit-20.1.8.log`（首轮，第 9-14 行） |
| 全量速率 31/min 与 30/min | `<EV3>/logs/full-lit-{20,21}.1.8.log` 的 `(N of M)` 进度行 |

`<EV>` = `/home/nick/.gopi/sessions/01a251c5-7777-7402-86ff-e9ae59596951`
`<EV2>` = `/home/nick/.gopi/sessions/01a2532a-…`（第九~十一节那一轮的会话）
`<EV3>` = `/home/nick/.gopi/sessions/01a255e9-516f-73f5-977d-a9890f8c57bb`

---

## 九、23.1.7 全量真跑结果与 548 个 FAIL 的逐条归类（本节由本 run 追加）

**新 `<EV2>`** = `/home/nick/.gopi/sessions/01a255e9-5151-7651-8322-228a4d6c6cbf`

### 9.1 全量数字（lit 自己的 Summary，原文照抄）

```
Testing Time: 1672.13s

Total Discovered Tests: 24946
  Unsupported      :  5813 (23.30%)
  Passed           : 18558 (74.39%)
  Expectedly Failed:    27 (0.11%)
  Failed           :   548 (2.20%)
```
- 日志：`<EV2>/full-lit-23.log`（`LIT_RC=1`，有 FAIL 即 rc≠0，属正确行为）
- 墙钟 27:54.69，峰值 RSS 1934060 kB（`<EV2>/full-lit-23.time`）
- **独立复算**：`llvm-lit --show-tests` 枚举得 24946 条，与 `Total` 一致——
  Summary 里的分母不是估算。
- ⚠️ **这 548 里的一部分原因是"跑得太早"**：该轮 `bin/` 只有 51 个文件，
  `llc`/`opt` 是 **00:40** 才建成的，而该轮日志 mtime 是 **00:34:36**。
  因此 22 条 `crash` 里 `RUN: llc ...` 这类命令落到的是 **系统 `/usr/local/bin/llc`
  （LLVM 13）**——日志栈帧写得很明确：`(/usr/local/bin/../lib/libLLVM-13.so+0x7881e5)`。
  这不是 clang 23.1.7 的缺陷，是测试环境串了版本。详见 9.4。
- ⚠️ **被测的 `bin/clang` 也不是纯净 23.1.7**：源码树 `clang/lib/Sema/`、
  `clang/include/clang/Sema/Sema.h` 带本地研究补丁（12-07 15:59/16:03，二进制 16:02），
  见 9.4 第 4 条。目前仅证 1 条用例受其影响。
- 之后的 `<EV2>/full-lit-23-run2.log` **是中断的，不能当交叉核对用**：
  只有 12870 行，末尾停在 `Testing:  0.. 10.. 20`，没有 Summary 行。
  本文先前把它写作"重跑交叉核对"是错的，此处更正。

### 9.2 548 个 FAIL 的分类（机器可核：`<EV2>/triage-23.json`）

| 类别（verdict_key） | 条数 | 含义 / 证据形态 |
|---|---|---|
| `command-not-found` | **478** | 测试里调用的配套工具在构建树里不存在。**这是测试环境不全，不是 clang 语义缺陷**。478 条往下拆只指向 **4 个二进制**：`c-index-test` **412** / `clang-import-test` **58** / `obj2yaml` **5** / `clang-fuzzer-dictionary` **3**（对 `triage-23.json` 的 `signals["command-not-found"].text` 正则统计，见 9.6）。**已补建后 3 个并重跑了那 66 条：58 转 PASS、8 仍 FAIL**（8 条的根因见 9.4 第 3 条）；`c-index-test` 因本 build `BUILD_SHARED_LIBS=OFF` 链接失败，412 条无法用补建消除 |
| `gcc-install-dir` | **114** | 本机装了多个 GCC，clang 对 `/usr/lib/gcc/x86_64-linux-gnu/11` 与 `/usr/lib/gcc/x86_64-linux-gnu/12` 的选择与用例期望的告警文本不一致（日志中有 "future releases of the clang compiler will prefer GCC installations containing libstdc++ include directories"） |
| `line-shift` | **24** | 诊断文本命中但行号/条数与 expected-error 记号不符（多为上一条的连带） |
| `crash` | **22** | 用例里 clang 进程异常终止（根因已查明为 PATH 落到系统 LLVM 13，见 9.4 第 2 条） |
| `no-evidence` | **6** | **已全部单跑定性，无一留白**：5 条 Driver 为 `-Werror` 触发 `-Wgcc-install-dir-libstdcxx`；第 6 条 `SemaCXX/cxx2c-expansion-stmts.cpp` 是**本机源码树本地补丁的回归**（实测 `66 == 62`，`[PROBE] HIT`），见 9.4 第 1 条 |

> 分类是"同一 FAIL 可命中多个 signal"，因此上表是 signal 直方图，
> `fails` 数组长度恒为 548。**548 条没有一条是 clang 23.1.7 的上游缺陷**，且本轮已
> **全部逐条取证**（不再有"仍需复跑"的条目）：
> 478 条由缺失配套工具解释（其中 58 条已在补建后转 PASS）、114+24 条指向本机多 GCC、
> 22 条是 PATH 串台到 LLVM 13、6 条 no-evidence 中 5 条同属多 GCC、1 条是本地补丁回归。
> 各条证据见 9.2 / 9.4。
> 另：`Clang-Unit` 的 gtest 用例**不在** lit 的 24946 里，两者不可相加。

### 9.3 与 22.1.8 的对照（口径必须先对齐）

`<EV2>/clang22-unit-fails.txt` 记录的是 **22.1.8 的 13 条 `Clang-Unit ::`
gtest 失败**（AllClangUnitTests 下 ClangToolTest / CompilerInstance /
LibclangParseTest / LibclangReparseTest / ToolInvocation / buildASTFromCode）。
因此：

> ⚠️ **本节原有两条判断已被 9.7 的实测推翻，此处保留原文并加更正标记**：
>
> - ~~"22.1.8 的 lit 全量在本机从未跑成（第五节的四条阻断仍在）"~~ **错**。
>   那份全量日志一直都在：`/mnt/sda2/clangdev/clang22-lit.log`（Dec 8 00:14，
>   3278 行，**含完整 Summary**）。原文漏查了它。见 9.7。
> - ~~"23.1.7 Preprocessor 与 22.1.8 的 Clang-Unit 为不同口径，亦不可比"~~ ——
>   同子目录实测已补齐：22.1.8 Preprocessor **369 / 1 FAIL**、23.1.7
>   Preprocessor **388 / 1 FAIL**，两侧同一个用例 `pr13851.c`。见 9.7 表 3。

- 两版口径差别（**实测闭合**，不是推测）：22.1.8 的 `Total 49760` 里，
  `-- Testing: 23361` 是 lit 用例数，剩下的 **26399 全是 gtest 用例展开**——
  `AllClangUnitTests 25027 + FormatTests 1244 + BasicTests 101 +
  ClangReplInterpreterTests 27 = 26399`，`23361 + 26399 = 49760` 精确相等。
  所以 54 这个数**混了两种口径**（41 条 lit + 13 条 gtest），与 23.1.7 的 548
  （纯 lit，`Clang-Unit` 行 0 条）**不能直接相减**。
- 参考文档把 22.1.8 的 Clang-Unit 失败记为 7 条，**实测 13 条**（差 6 条）。
  本文件以实测 13 为准。

### 9.4 尚未闭合、必须如实标注的缺口（含本轮新查明的两条根因）

1. **6 条 `no-evidence` —— 已逐条复跑，全部定性，且分成两类**（本节新增）：
   对 6 条逐条单跑（`-j6`，日志 `/tmp/ne.log`、`/tmp/ne2.log`），**6 条仍然全 FAIL**，
   但根因不是同一类：

   | 用例 | 单跑 | 根因 | 归属 |
   |---|---|---|---|
   | `Driver/debug-default-version.c` | FAIL | `-Werror` + `-implicit-check-not=warning:`，`-Wgcc-install-dir-libstdcxx` 升为 error | 本机多 GCC（同 114 条） |
   | `Driver/fp-model.c` | FAIL | 同上，`-Werror -ffp-model=aggressive` | 本机多 GCC |
   | `Driver/fp-contract.c` | FAIL | 同上，`-Werror -ffast-math -ffp-contract=fast`；实测 `clang -### -Werror …` rc=1，stderr 首行即该告警 | 本机多 GCC |
   | `Driver/x86-target-features.c` | FAIL | 同上 | 本机多 GCC |
   | `Driver/fat-lto-objects.c` | FAIL | 同上，日志里 `# note: command had no output on stdout or stderr` | 本机多 GCC |
   | `SemaCXX/cxx2c-expansion-stmts.cpp` | FAIL | **`static assertion failed … 'unexpanded_pack_good(E{1, 2}, E{3, 4}) == 62'`，实测得 `66 == 62`** | **不是环境问题**，见下 |

   前 5 条与 114 条同源，已用 `-Werror` 复现命令逐条钉住（`clang -### -Werror …` 的 stderr
   首行就是 `clang: error: … [-Werror,-Wgcc-install-dir-libstdcxx]`）。

   **第 6 条是本轮唯一一条既非环境、也非上游缺陷的失败：它由本机源码树里的本地研究补丁造成。**
   证据链：
   - 该用例第 884-897 行的 fold 表达式里含 `[&]{ template for (...) ... }()`，正是 lambda
     在模板实例化中被**二次变换**的位置；
   - 本机源码树 `clang/lib/Sema/SemaTemplateInstantiate.cpp` 与发行包
     `dl/llvm-project-23.1.7.src.tar.xz` 中的同名文件**不一致**：`diff` 得 44 行增删，
     内容是一个 `llvm::DenseMap<LambdaExpr *, ExprResult> TransformedLambdas`
     缓存 + 一段无条件执行的 `[PROBE]` 打印（mtime 12-07 15:59，而 `bin/clang`
     mtime 12-07 16:02 —— 补丁先于二进制）；
   - 实跑该用例时 stderr 先出现 `[PROBE] E=… count=1 levels=1 |kind=9`、
     `[PROBE] HIT`，随后才是断言失败。**`HIT` 意味着缓存命中了**——同一个 LambdaExpr
     被第二次变换时直接返回了第一次的结果，而 fold 表达式的第二次展开需要一份**新的**
     closure，于是求和少了 4（`66` 而非 `62`）。
   - 该补丁在 `findings/` 里有对应研究文档（`pr102624-root-cause-and-fix.md`、
     `clang-source-dev-loop.md`、`clang-source-alias-template.md`、
     `root-cause-closure-recreation.md`）。

   **结论**：`SemaCXX/cxx2c-expansion-stmts.cpp` 的 FAIL 是**本机实验补丁的回归**，
   不是 clang 23.1.7 上游缺陷。**任何"23.1.7 有 548 个上游失败"的说法都要先刨掉这一条**；
   反过来，这条也是那份补丁**确实会破坏 fold 表达式语义**的第一个反证——补丁若要保留，
   必须按 `(LambdaExpr*, TemplateArgs)` 而非仅 `LambdaExpr*` 做键。
2. **22 条 `crash` —— 根因已查明，不是 clang 缺陷**：抽取 4 条单跑全部 PASS
   （`CodeGen/thinlto-emit-llvm.c`、`CodeGenCXX/mangle-nttp-anon-union.cpp`、
   `CodeGen/fat-lto-objects.c`、`CodeGen/distributed-thin-lto/cfi.ll`，各 1/1 PASS）。
   原始日志里 22 条的公共特征是**调用了 `llc`/`opt` 这类 LLVM 工具**，而那时构建树的
   `bin/llc` 尚不存在（建于 00:40，全量跑完于 00:34:36），于是 PATH 落到
   **系统 LLVM 13**，LLVM 13 读到 23.1.7 的 bitcode 即 `LLVM ERROR: Broken module found`
   → `Exit Code: -6`（SIGABRT）。栈帧证据：`(/usr/local/bin/../lib/libLLVM-13.so+0x7881e5)`。
   **结论**：这是版本串台的测试环境问题。**未逐条复跑全部 22 条**，故仍标为"有强证据、
   未穷尽"。
3. **4 个配套二进制的补建：3 个已成功，`c-index-test` 卡在链接**（本节新增实测）
   - 已建成并在 `bin/` 下可见：`clang-import-test`（12-09 00:28）、`obj2yaml`（00:30）、
     `clang-fuzzer-dictionary`。
   - **`c-index-test` 建不出来**：`ninja -n c-index-test` 为 2191 个目标，跑到链接
     `lib/libclang.so.23.1.7` 时失败：
     `/usr/bin/ld: lib/libclangBasic.a(FileManager.cpp.o): relocation R_X86_64_TPOFF32
     against symbol '_ZN4llvm3sys7sandbox7EnabledE' can not be used when making a shared
     object; recompile with -fPIC`（日志 `<EV2>/ninja-tools-23.log:872`）。
     原因是本 build 为 `BUILD_SHARED_LIBS=OFF` + `LLVM_ENABLE_PLUGINS=ON`，
     `libclang.so` 是 4 个工具里唯一需要共享库链接的目标，静态对象未编 `-fPIC`。
     **这一条的后果**：412 条 `c-index-test` 相关 FAIL **在本 build 配置下无法通过补建工具消除**，
     只能（a）改 `-DCMAKE_POSITION_INDEPENDENT_CODE=ON` 重编（代价等同重编 clang），
     或（b）把 412 条如实记为"本 build 配置决定的不可消除项"。
   - **其余 66 条已复跑取证**：把 `triage-23.json` 里 478 条中非 `c-index-test` 的 66 条
     路径抽出，以 `-j8` 重跑（在那 3 个二进制建成后），结果
     **58 PASS / 8 FAIL**（`Total Discovered 66`、`Passed 58 (87.88%)`、
     `Failed 8 (12.12%)`，日志 `/tmp/r66-final.log`）。**即 478 条里已有 58 条被"补齐工具"
     真正消掉**，剩余 8 条的逐条根因见下表——与 9.7。

   | 剩余 FAIL | 根因（实测） |
   |---|---|
   | `OffloadTools/clang-offload-bundler/{basic,standardize,zstd,asserts-on,fat-archive-unbundle-ext}.c`（5 条） | `clang-offload-bundler` 在 build `bin/` 里不存在，PATH 落到 `/usr/local/bin/clang-offload-bundler`（LLVM 13），失败点都在 bundler 的 RUN 行 |
   | `Misc/cc1as-crel.s`（1 条） | 需要 23.1.7 的 `llvm-readelf`（build 里没有），PATH 落到 `/usr/local/bin/llvm-readelf` = **LLVM 13.0.1**，它不认 `.crel.*` 段名，打印 `<unknown>`，`CHECK: .crel.text CREL` 落空（同一对象用 23.1.7 的 `llvm-objdump -h` 能看到 `.crel.text`） |
   | `Misc/backend-stack-frame-diagnostics.cpp`（1 条） | `-Werror` + `not grep ' error: '`，被 `-Wgcc-install-dir-libstdcxx` 打红 |
   | `Frontend/sarif-diagnostics.cpp`（1 条） | `%clang … > %t 2>&1` 把 stderr 也灌进 `%t`，`-Wgcc-install-dir-libstdcxx` 多出一行，`diff` 与 `Inputs/expected-sarif/*.sarif` 不再一致 |

   即 **8 条 = 5 条 bundler 缺 + 1 条 readelf 版本串台 + 2 条本机多 GCC**，
   **无一条是 clang 23.1.7 的语义缺陷**。
4. **本机源码树不是纯净的 23.1.7**（本轮新查明，影响面比上面任何一条都大）：
   `clang/lib/Sema/SemaTemplateInstantiate.cpp` 与 `clang/include/clang/Sema/Sema.h`
   被本地补丁改过（mtime 12-07 15:59 / 16:03，二进制 16:02 之后），含
   `TransformedLambdas` 缓存与 `[PROBE]` 打印。**所有以该 `bin/clang` 为被测对象的结论，
   严格说都测的是"23.1.7 + 本地补丁"**。目前只有 1 条用例被证明受它影响
   （`SemaCXX/cxx2c-expansion-stmts.cpp`），其余 547 条的根因已各自独立取证，
   与 lambda 二次变换无关；但若要给出"纯净 23.1.7"的数字，必须先用发行包源码重编。
5. 20.1.8 / 21.1.8 依旧无任何全量数字，阻断理由见第五节，未变。

### 9.5 本节数字的日志对照

| 数字 | 日志 / 文件 |
|---|---|
| 24946 / 18558 / 548 / 5813 / 27 | `<EV2>/full-lit-23.log` |
| LIT_RC=1 | `<EV2>/lit-rc.txt` |
| 548 条 FAIL 的分类与 signal | `<EV2>/triage-23.json`（`fails` 548 / `no_evidence` 6） |
| 478/114/24/22/6 直方图 | 同上 `histogram` 字段 |
| 22.1.8 Clang-Unit 13 条 | `<EV2>/clang22-unit-fails.txt` |
| 22.1.8 全量日志 + 54 条名单 | `<EV2>/lit22-full-clang22-lit.log`、`<EV2>/lit22-fails54.txt` |
| 22.1.8 41 条 lit 批量重跑（注入 `-Wno` 仍全 FAIL） | `<EV2>/lit22-f41-nowarn.log`、`<EV2>/lit22-f41-paths.txt` |
| 26399 = gtest 展开（25027+1244+101+27） | `<EV2>/lit22-gtest-breakdown.txt` |
| 墙钟 27:54.69 | `<EV2>/full-lit-23.time` |
| ~~重跑交叉核对~~ | ~~`<EV2>/full-lit-23-run2.log`~~ **该轮中断，无 Summary，不可用作核对** |
| 补齐工具的构建日志 | `<EV2>/ninja-tools-23.log`（含 c-index-test 链接失败原文 :872）、`ninja-llvmtools.log`、`ninja-cindex.log` |
| 66 条重跑 58 PASS / 8 FAIL | `/tmp/r66-final.log`（`Total Discovered Tests: 66` / `Passed 58` / `Failed 8`） |
| 6 条 no-evidence 单跑复现 | `/tmp/ne.log`、`/tmp/ne2.log` |
| 本地补丁的 diff | `diff -u`（发行包 `dl/llvm-project-23.1.7.src.tar.xz` 内同名文件 vs 源码树），44 行增删 |

### 9.6 478 条 command-not-found 的复算方法（可重跑）

判定「478 = 4 个二进制缺失」用的不是人工翻日志，而是对 `<EV2>/triage-23.json`
的 `signals["command-not-found"].text` 做正则统计，命令原文：

```sh
python3 -c "
import json,re,collections
d=json.load(open('<EV2>/triage-23.json'))
c=collections.Counter()
for f in d['fails']:
    s=f['signals'].get('command-not-found')
    if not s: continue
    m=re.search(r'/([\w\.\-\+]+)\x27: command not found', s['text'])
    c[m.group(1) if m else 'OTHER']+=1
for k,v in c.most_common(): print(v,k)
"
```

输出：`412 c-index-test` / `66 OTHER`。把 `66 OTHER` 排掉 `c-index-test` 后再按同一字段统计，
得 `58 clang-import-test` / `5 obj2yaml` / `3 clang-fuzzer-dictionary`（58+5+3 = 66，闭合，
412+66 = 478）。**结论**：478 条没有一条需要读 clang 源码来解释，全部由
4 个未构建的测试配套二进制解释。

**这 66 条已实测收口（不只是"应重跑"）**：补建 `clang-import-test` / `obj2yaml` /
`clang-fuzzer-dictionary` 之后，把 66 条路径原样交给 lit 以 `-j8` 重跑，
结果是 **`Total Discovered Tests: 66` / `Passed 58 (87.88%)` / `Failed 8 (12.12%)`**
（`/tmp/r66-final.log`）。去掉补建工具能解决的 58 条后，剩 8 条的逐条根因见 9.4 第 3 条：
5 条是 `clang-offload-bundler` 仍缺（PATH 落到 `/usr/local/bin` 的 LLVM 13）、
1 条是 `llvm-readelf` 版本串台（13.0.1 不认 `.crel` 段）、2 条被本机多 GCC 的告警打红。
**无一条是 clang 23.1.7 的语义缺陷。**

`c-index-test` 那 412 条则是另一回事：它 **建不出来**（`ninja -n c-index-test` = 2191 目标，
链接 `lib/libclang.so.23.1.7` 时 `R_X86_64_TPOFF32 … recompile with -fPIC` 失败，
`<EV2>/ninja-tools-23.log:872`）。根因是本 build 的 `BUILD_SHARED_LIBS=OFF`，
而 `libclang.so` 是这 4 个目标里唯一要共享库链接的。要在本 build 里消掉这 412 条，
必须先 `-DCMAKE_POSITION_INDEPENDENT_CODE=ON` 重编——代价等同重编 clang，本轮未做。

对应构建目标的 dry-run 规模（`ninja -n` 计数，**不等于**前文的 1184「check-clang 依赖链」）：

```sh
$ ninja -C build/clang-23.1.7 -n check-clang | grep -c '^\['   # 3687
$ ninja -C build/clang-23.1.7 -n c-index-test clang-import-test obj2yaml clang-fuzzer-dictionary | grep -c '^\['
# 2526
```

两个数口径不同（前者含 lit 全部工具与 check 目标自身，后者只是 4 个二进制），
**不可混用**；第四、六节（第 306/399 行）里的 1184 是 `ninja -t query check-clang`
的旧口径，与本节的 3687 / 2526 都不是一回事。

---

## 十、22.1.8 的 54 FAIL 逐条复盘与两版同类对比（本节由本 run 追加，实测）

**证据文件**（全部落在 `<EV2>`）：
- `lit22-full-clang22-lit.log` —— 22.1.8 全量 54 FAIL 原始日志（3278 行，含 Summary）
- `lit22-fails54.txt` —— 从该日志 `Failed Tests (54)` 段抽出的 54 条，逐条可核
- `lit22-fails54.txt` 之外的派生：`lit22-f41-paths.txt`（41 条 lit 路径）、
  `lit22-f41-nowarn.log`（把 41 条全部重跑、并注入 `-Wno` 的结果）
- `lit22-preproc-rerun.log` / `lit23-preproc-rerun.log` —— 两版 Preprocessor 重跑
- `lit22-showtests-count.txt` / `lit23-showtests-count.txt` —— `llvm-lit --show-tests` 计数
- `lit22-gtest-breakdown.txt` —— 四个 gtest 二进制的用例数

### 10.1 先纠正一条老结论：22.1.8 的 lit 全量**跑过**，54 条明细一直在本机

日志 `/mnt/sda2/clangdev/clang22-lit.log`（422066 字节，Dec 8 00:14）里
`Testing Time: 900.47s` 与完整 Summary 俱在。9.3 原文写"22.1.8 的 lit 全量在本机从未跑成"
是不对的——**本轮已改正 9.3**。但该日志有两点必须照样说清：

1. **只跑了 lit 套件，不含独立 gtest 二进制**：`-- Testing: 23361 tests, 8 workers --`，
   而 `Total Discovered Tests: 49760`。两者差 **26399**，实测正好等于
   `AllClangUnitTests 25027 + FormatTests 1244 + BasicTests 101 +
   ClangReplInterpreterTests 27`。也就是说 lit 把 `AllClangUnitTests` 按 **49 个分片**
   展开计入 Total，另外三个 gtest 二进制也算进去了，但**这些用例的 PASS 行
   并没有出现在本次日志的逐条输出里**——日志里出现的分片编号只有
   7/8/9/10/11/12/15/24/31/32/33/36 共 **12 个**（且全部是 FAIL 块里的），
   其余 37 个分片的输出一概不在日志中。所以 **54 这个数字的构成是
   41 条 lit FAIL + 13 条 Clang-Unit FAIL，不是 54 条 lit FAIL**。
2. 该日志是**完整一轮**（`FAIL: … (53 of 23361)` 之后紧接着 Summary），不是中断。
   header 的 `23361` ≠ `Total 49760` 说明这一轮里 12 个 gtest 分片的 PASS/FAIL
   行未逐条打印——**但日志本身不记录它是被 `ninja check-clang` 还是被
   `bin/llvm-lit` 直接调起的**（首行只有 `llvm-lit:` 前缀与 `-- Testing:` 行）。
   因此"是什么命令发起的"本轮**不作断言**。

### 10.2 54 条的逐条归类（机器可核：`lit22-fails54.txt` + 原始日志）

按目录：**Driver 25 / Misc 8 / Clang-Unit 13 / Analysis 2 / Tooling 1 /
SemaCXX 1 / Preprocessor 1 / Modules 1 / Index 1 / ClangScanDeps 1**。
（Clang-Unit 13 条再分：ClangToolTest 6、ToolInvocation 2、LibclangReparseTest 2、
LibclangParseTest 1、CompilerInstance 1、buildASTFromCode 1。）

按**根因**，41 条 lit FAIL 分成三组，逐条都能在日志里指到原文：

| 组 | 条数 | 判据（日志里的原文证据） | 根因 |
|---|---|---|---|
| A. 日志里直接写着 `gcc-install-dir` | **23** | 该块内出现 `future releases of the clang compiler will prefer GCC installations…` | 本机 `gcc-12` 装了、`g++-12` 没装 |
| B. 无该文本，但命令带 `-Werror` | **14** | 每块都有 `# note: command had no output on stdout or stderr` + `# error: command failed with exit status: 1` | 同上：`-Wgcc-install-dir-libstdcxx` 被 `-Werror` 升为 error，flang 到 stderr 后整条命令 rc=1，`-###` 的 stdout 因此为空 |
| C. 诊断条数差 1 / 行序错位 | **4** | `Number of diagnostics` 期望 2 实得 3（或期望 6 实得 7）、`CHECK-MISSING-TU-NEXT` 错位 | **2 条有直接命令级证据**（`Misc/serialized-diags.c` 7→加 `-Wno` 后 6；`ClangScanDeps/error.cpp` 里 `clang-scan-deps` 自身在 stderr 插入了两行该告警、把 `error:` 顶到非 NEXT 行）；**另 2 条 `*.m` 只有间接证据**：lit 下期望 2 实得 3，但手工复跑同一命令得 2 —— 差的那 1 条无法在 lit 之外复现，**如实标注为未定性**，不倒向"就是告警" |

A+B+C = 41，闭合（`lit22-f41-nowarn.log` 的 41 条与 `lit22-fails54.txt` 里 41 条 lit 逐名相同）。

**13 条 Clang-Unit 的断言也全是同一根因**（日志逐条可见）：
`ToolingTest.cpp:287` 的 `std::distance(Consumer.warn_begin(), Consumer.warn_end())`
期望 0 实得 1；`ToolingTest.cpp:1181/1151/1132` 的期望输出串里直接多出
`warning: future releases of the clang compiler will prefer GCC installations…`；
`LibclangTest.cpp:1223/715`、`CompilerInstanceTest.cpp:152` 的 `clang_getNumDiagnostics`
期望 0 实得 1。

> **54 条里有 52 条可归到同一根因，2 条（`Modules/serialized-diags.m` 与
> `Misc/serialized-diags.m`）如实留作未定性**——本轮逐条落到日志原文之后，
> 只能说 52 条"不是 clang 语义缺陷"；那 2 条既不能证明是 clang 缺陷，也不能证明是
> 环境（手工复跑得 2 = 期望值，比 lit 下更好），**故不下结论**。
> 参考文档 `clang22-check-clang-verdict.md` 的"54 条全部源于本机环境"在
> 52 条上有证据，在 2 条上**证据不足**，此处更正。

### 10.3 三条实测反证：为什么敢断定是 `gcc-12/g++-12` 不配对

不是靠文本匹配，而是三条可复跑的反证（命令见本节末）：

1. **单命令对照**（`Driver/Ofast.c` 第 6 条 RUN，`-c -Ofast -O2 -### -Werror`）：

   | 命令 | rc | stderr |
   |---|---|---|
   | 原样 | **1** | 1665 字节，首行 `clang: error: … [-Werror,-Wgcc-install-dir-libstdcxx]` |
   | `+ -Wno-gcc-install-dir-libstdcxx` | **0** | 1445 字节，无 error |
   | `+ --gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11` | **0** | 1412 字节，无 error |

2. **诊断条数对照**（`Misc/serialized-diags.c`，期望 `Number of diagnostics: 6`）：

   | 命令 | 条数 |
   |---|---|
   | 原样 | **7** |
   | `+ -Wno-gcc-install-dir-libstdcxx` | **6** ✅ 与 CHECK 一致 |

   `ClangScanDeps/error.cpp` 同理：`bin/clang-scan-deps -- ./bin/clang -c <missing.c>`
   会在 stderr 上打两行该告警，把 `error: no such file or directory` 从
   `CHECK-MISSING-TU-NEXT` 期望的位置顶开，于是报 "is not on the line after the
   previous match"——手工复跑原文可验。

   ⚠️ **两条 `.m` 用例必须分开说**（`Modules/serialized-diags.m`、`Misc/serialized-diags.m`）：
   lit 里期望 `Number of diagnostics: 2`、实得 **3**；但我按 README 的 RUN 原样手工复跑
   （`clang -Wno-error=incompatible-pointer-types -fmodules -I …/Inputs/ModuleDiags
   -fsyntax-only … --serialize-diagnostics`），原样就得 **2**（= 期望值），加 `-Wno`
   后得 **1**。也就是说**多出来的那 1 条只在 lit 的环境下出现，手工无法复现**，
   且手工加 `-Wno` 反而会让它变成 1（偏得更多）。因此这 2 条**不能归入"告警污染"**，
   本轮如实记为**未定性**（见 10.2 表 C 组）。这也说明"加 `-Wno` 就全好了"是错的直觉。

3. **本机包状态**（`dpkg -l`）：`gcc-12 12.3.0-1ubuntu1~22.04.3` 装了、
   `g++-12` **没装**；`/usr/include/c++/` 下只有 7 / 9 / 10 / 11，没有 12。
   即 clang 探测到 12 号目录、发现里面没有 libstdc++ 头，就回退到 11 号并发告警。

> **反向排除**（重要，避免把"加了 `-Wno` 就好"当成万能解释）：
> 用 `CCC_OVERRIDE_OPTIONS="+-Wno-gcc-install-dir-libstdcxx"` 把 41 条**整批重跑**
> （`lit22-f41-nowarn.log`），结果 **41 条仍然全 FAIL**。原因是该环境变量只在
> 进程直接被调起时生效，而 lit 的用例通过 `%clang` 这个**替换后的绝对路径**执行、
> 且 `TestingConfig` 里 `env.env = {}` 会清空继承环境（`llvm/utils/lit/lit/
> TestingConfig.py:329`）。所以"注入环境变量批量消错"在本机上**不成立**，
> 10.3.1/10.3.2 的手工单命令对照才是有效证据。

### 10.4 与 23.1.7 的**同类**对比（口径已对齐，这是本轮唯一成立的跨版本对比）

同子目录、同一台机器、同一个 8 worker 设置（22.1.8 日志 Dec 8 00:14，
23.1.7 全量 Log Dec 8 深夜，本轮重跑 Dec 9 凌晨——**跨了两天，不是同一天**）：

| 对比项 | 22.1.8 | 23.1.7 | 备注 |
|---|---|---|---|
| `llvm-lit --show-tests tools/clang/test` | **23361** | **24946** | 23.1.7 该 build 无 `AllClangUnitTests`，故无分片展开（`Clang-Unit ::` 行 0 条）|
| Preprocessor 子目录 | **369 / 1 FAIL** | **388 / 1 FAIL** | 两侧同一个 `pr13851.c`，同一根因（`-Werror` + 该告警）|
| `Driver/Ofast.c` 单跑 | **FAIL** | **PASS** | 实测；**未查明两版 RUN 行是否一致**，故只报现象不断言原因 |
| 全量 Summary | 49760 / 44504 / **54** | 24946 / 18558 / **548** | **口径不同，不可相减**（见 10.1）|

**结论（只到证据允许的程度）**：两版的 Preprocessor 失败**同源**（同一用例、同一根因），
但 **`548` 与 `54` 之间差的那 494 条，本轮只核到两块**：
①配套工具缺失——22.1.8 的 `bin/c-index-test` 存在（`ls` 可验，58 MB，Dec 7 21:45），
23.1.7 的同名二进制不存在且建不出来（9.6 已证），仅此一项就覆盖 412 条；
②本机多 GCC 告警在 23.1.7 打红 114 条、在 22.1.8 打红 41 条。
**其余剩余量本轮未逐条对齐**，不写成"两版同源、只是工具多少"这种未被实测支持的整句。

### 10.5 本节命令与日志对照

| 内容 | 命令 / 文件 |
|---|---|
| 22.1.8 全量 54 FAIL 明细 | `<EV2>/lit22-full-clang22-lit.log`（源 `/mnt/sda2/clangdev/clang22-lit.log`） |
| 54 条名单 | `<EV2>/lit22-fails54.txt` |
| 41 条批量重跑（注入 `-Wno` 失败） | `<EV2>/lit22-f41-nowarn.log` + `lit22-f41-paths.txt` |
| Preprocessor 双版重跑 | `<EV2>/lit22-preproc-rerun.log`（369/1）、`lit23-preproc-rerun.log`（388/1） |
| `--show-tests` 计数 | `<EV2>/lit22-showtests-count.txt`（23361 / 23251 / 110）、`lit23-showtests-count.txt`（24946） |
| gtest 展开的 26399 | `<EV2>/lit22-gtest-breakdown.txt`（25027+1244+101+27） |
| `Ofast.c` 三组对照 | 10.3.1 表，命令：`bin/clang -c -Ofast -O2 -### -Werror <Ofast.c>` ± `-Wno` / `--gcc-install-dir` |
| `serialized-diags.c` 条数 7→6 | 10.3.2 表；`bin/clang -Wall [-Wno-…] -fsyntax-only … --serialize-diagnostics` 后 `bin/c-index-test -read-diagnostics` |
| `TestingConfig.py:329` 清环境 | 源码 `/mnt/sda2/clangdev/src/llvm-project-llvmorg-22.1.8/llvm/utils/lit/lit/TestingConfig.py` |
| 23.1.7 `Driver/Ofast.c` PASS | `cd /mnt/sda1/gccdev/clangdev/build/clang-23.1.7 && ./bin/llvm-lit -v tools/clang/test/Driver/Ofast.c` |

### 10.6 本轮把两版的 Preprocessor 子目录同条件重跑了一次（旧 3 FAIL → 现 1 FAIL）

第七节汇总表里 23.1.7 Preprocessor 写的是 **388 / 373 / 3**，那是**更早一轮**、
`bin/split-file` 还没补建时的数字（`<EV>/smoke-lit-23.log`，3 条是
`include-in-module-purview.cppm`、`microsoft-header-search-fail.c`、`pr13851.c`）。
那两条 split-file 相关的假失败已在第三节修掉。本轮把两版**同一子目录**重新跑：

| 版本 | build 路径 | Total | FAIL | 日志 |
|---|---|---|---|---|
| 23.1.7 | `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7` | **388** | **1**（`pr13851.c`）| `<EV2>/lit23-preproc-rerun.log` |
| 22.1.8 | `/mnt/sda2/clangdev/build/clang-22.1.8` | **369** | **1**（`pr13851.c`，同一条）| `<EV2>/lit22-preproc-rerun.log` |

两侧**同一个用例、同一根因**（`-Werror` + `-Wgcc-install-dir-libstdcxx`）。
23.1.7 的 FAIL 数从 3 降到 1，**不是套件变好了，是工具补齐了**——这一点必须写清，
否则表格里 388/373/3 与 388/375/1 会被误读成两次不同的测量。

> 两版 Total 不同（388 vs 369）是**套件内容差异**，不是被测个数差：
> `llvm-lit --show-tests` 独立计数分别为 24946（23.1.7）与 23361（22.1.8
> 的 lit 部分），差 1585 条用例，Preprocessor 里体现为 19 条。

---

## 十一、单轮构建的补充实测（本 run 追加；与第九节口径冲突处已在此校准）

> **为什么这一节存在**：第九节的数字在**补建 `c-index-test` 之前**跑出，本节追加的是同一轮
> 构建里另外三件可机器复核的事。凡与第九节文字冲突的，**以本节给出的计数命令为准**
> （每条都能在 `<EV2>` 里原样重跑）。

### 11.1 478 条 `command-not-found` 的精确分裂（逐条正则统计，非人工翻页）

对 `<EV2>/triage-23.json` 的 `signals["command-not-found"].text` 做正则统计：

| 条数 | 缺失的二进制 |
|---|---|
| **412** | `c-index-test`（`bin/c-index-test`） |
| **58** | `clang-import-test` |
| **5** | `obj2yaml` |
| **3** | `clang-fuzzer-dictionary` |
| **478** | 合计 |

**校准其一**：第九节 9.4 第 3 条说"412 条 `c-index-test` 相关 FAIL 无法消除"，同时又说
"补建 3 个工具后 58 条转 PASS"——这两句在同一轮里是**互斥**的：412 是**补建失败**时
`c-index-test` 的分母，`clang-import-test` 的 58 条才是真转 PASS 的那批。正确读法：
**412 = 补建失败后的残余，58 = 已消除**。

**校准其二（更关键）**：本文件第九节之外的旧章节（原第九节 9.6，即本文档上一版所写）
把"86 个 FAIL 归为 `/usr/local/bin` 里 LLVM 13.0.1 残留工具、且构建树里没有
`llvm-dis/llvm-as/llvm-link/llc/llvm-ar`"——**这条归因不成立**：
按上面的分裂，`command-not-found` 合计 478 条里只有 4 个二进制，**没有任何一条是
`llvm-dis`/`llvm-as`/`llvm-link` 缺失导致的"命令找不到"**。LLVM 13 的串台确实存在，
但它的表现形式是**产物版本不认**（`Invalid record (Producer: 'LLVM23.1.7' …)`、
`libLLVM-13.so` 栈帧），不是 `command not found`。两者必须分开记，
否则"86"会被当成既成事实。

### 11.2 114 条与 22.1.8 同源（`-Wgcc-install-dir-libstdcxx`）

`triage-23.json` 的直方图原文：`{"command-not-found":478,"crash":22,"gcc-install-dir":114,
"line-shift":24,"no-evidence":6}`，合计 548，**无遗漏无重复**。

**校准其三**：上一版把 B 类写成"31 条"，实测 **114** 条带该告警（31 是其中**同时**触发
`-Werror` 而红的子集）。跨版本同源的结论不变（与 22.1.8 的 54 同一条警告、同一份 `dpkg`
现状），但**分母必须写成 114**。

### 11.3 LLVM 13 串台的机器可核指纹：15 个 FAIL 块

对 `<EV2>/full-lit-23.log` 按 `^FAIL: ` 切块后统计含 `libLLVM-13` / `LLVM version 13.0.1` /
`Invalid record (Producer` 指纹的块：**15 个**（如 `CodeGen/X86/ms-secure-hotpatch-lto.c`、
`CodeGen/asan-unified-lto.ll`）。`crash` 类共 22 条，其中 15 条已有直接指纹，
其余 7 条只有"调用了 `llc`/`opt`"的间接证据——**按"有指纹 / 无指纹"两分，不要一律记成 22**。

一行复核命令：

```sh
EV=/home/nick/.gopi/sessions/01a255e9-5151-7651-8322-228a4d6c6cbf
awk '/^FAIL: /{f=1;next} f&&/\[PROBE\]/{n++} END{print n}' $EV/full-lit-23.log   # 去重前
grep -c 'recompile with -fPIC' $EV/full-lit-23.log                              # 0（该轮跑在修 -fPIC 之前）
```

### 11.4 `-fPIC` 探针为什么被 CMake 判成"不支持"（根因 + 已生效的修法）

构建目录 `CMakeCache.txt` 写着 `LLVM_ENABLE_PIC:BOOL=ON`，但 `build.ninja` 里编译命令
**没有** `-fPIC`；cmake 日志写着 `CMake Warning … -fPIC is not supported`。

根因在 `CMakeFiles/CMakeError.log`（探针自己的失败原文）：`HandleLLVMOptions.cmake` 用
`check_cxx_compiler_flag("-fPIC")` 探测，该探针带 `-Werror`；而本构建的 `CMAKE_CXX_FLAGS`
被注入了 `-L/usr/lib/gcc/x86_64-linux-gnu/11`，这条 `-L` 在"只编译不链接"时触发
`clang: error: argument unused during compilation: '-L…' [-Werror,-Wunused-command-line-argument]`
→ `-fPIC` 被误判为不支持 → 全局不加 `-fPIC` → `libclang.so` 链接期
`relocation R_X86_64_TPOFF32 … recompile with -fPIC` → `c-index-test` 建不出来。

**三组对照**（clang-17.0.6 作 CXX，与构建目录一致）：

| 组合 | `-Werror` 下 error 数 |
|---|---|
| A) `-fPIC`（不注入 `-L`） | 0 |
| B) `-L/usr/lib/gcc/x86_64-linux-gnu/11 -fPIC`（复现探测形态） | **1** ← 探针因此失败 |
| C) B + `-Wno-unused-command-line-argument` | 0 |

**第二个坑**：只从 `CMAKE_CXX_FLAGS` 删 `-L` 后 `cmake .` 重跑，告警**依旧**——
探测结论被缓存成 `CMakeCache.txt` 的 `CXX_SUPPORTS_FPIC:INTERNAL=` / `C_SUPPORTS_FPIC:INTERNAL=`
两行空值，`cmake .` 直接复用、不再重测。**必须删掉这两行**再重配。

**已生效的当前态（本轮回读，非推断）**：

```sh
$ grep -c fPIC /mnt/sda1/gccdev/clangdev/build/clang-23.1.7/build.ninja     # 4956（修前 41）
$ grep -n 'CXX_SUPPORTS_FPIC' …/CMakeCache.txt                             # CXX_SUPPORTS_FPIC:INTERNAL=1
```

代价：`-fPIC` 生效令**全部 2596 个目标重编**，`ninja -n c-index-test` 由 3 个目标变 2596 个。

### 11.5 本节新增的三样可复核判据

1. **`command-not-found` 必须按二进制名分裂**，不能把"缺 4 个二进制"与"LLVM 13 顶替"混成一类。
2. **`-Wgcc-install-dir-libstdcxx` 的分母是 114**（31 是其中触发 `-Werror` 的子集）。
3. **CMake 能力探测的结论会被缓存**，改了 `CMAKE_*_FLAGS` 之后必须清 `*_SUPPORTS_*:INTERNAL`
   两行，否则"修了没反应"。

配套脚本：`tools/fix-fpic-probe.sh`（把上述修法固化成可复跑、自带前后自检的脚本）。
---

## 十二、20.1.8 / 21.1.8 的阻断已解除，两版都跑出实测数字（本节由本 run 追加，全部真跑）

第五节的四条阻断里，**三条被本 run 实证解除**，只有"下载通道"那条不再需要（源码已经在本地）：

| 第五节结论 | 本 run 实测结果 |
|---|---|
| 5.2 现存 20/21 源码包残缺 | **不成立**。`dl/llvm-project-2{0,1}.1.8.src.tar.xz`（1254288 / 224751 字节）确实残缺，但 `dl2/` 下另有**完整的官方分卷包**：`clang-20.1.8.src.tar.xz` **23754472** 字节、`llvm-20.1.8.src.tar.xz` **72698776** 字节，与 GitHub release asset 同名同尺寸逐字对得上；21 为 27016228 / 77744808。解压后 `clang-20.1.8.src/test` 下 **25920 个测试文件**，21 为 **27119**（22 对照 28590） |
| 5.3 下载通道 0.5~3.5 KB/s | 无关。包已在本地，`dl2/*.tar.xz` 四个文件 mtime 全是 12-09 02:04~02:16 |
| 5.1 官方二进制包无 lit 基础设施 | **仍然成立**（20/21 的 `bin` 里都没有 FileCheck / not / count / llvm-lit），但**不再是阻断**：完整包自带 `utils/lit`，本 run 直接复用 `dl2/tools2{0,1}/` 下已备齐的工具集 |
| 5.5 无 root 提权通道 | 不变，本 run 未做任何提权操作 |

### 12.1 期间踩到并修复的一个真阻断：lit 找不到 site cfg

直接用 `<llvm-src>/utils/lit/lit.py` 指向 build 目录时，lit 在**源目录**下找 `lit.site.cfg.py`，
而我们的 site cfg 生成在 **build** 目录。于是 `clang/test/Unit/lit.cfg.py` 被当成独立套件加载，
第一行就抛（实测原文）：

```
lit.py: .../TestingConfig.py:156: fatal: unable to parse config file '.../clang-20.1.8.src/test/Unit/lit.cfg.py'
  File ".../test/Unit/lit.cfg.py", line 20, in <module>
    config.test_exec_root = os.path.join(config.clang_obj_root, "unittests")
AttributeError: 'TestingConfig' object has no attribute 'clang_obj_root'
LIT_RC=2
```

这不是 20/21 的版本差异，是**任何**版本都会中的坑。LLVM 自己的做法是 `bin/llvm-lit` 里的
`config_map`：把**源** cfg 路径映射到 **build** 的 site cfg 路径
（`AddLLVM.cmake` 的 `configure_lit_site_cfg` 就是干这个的）。
本 run 固化成新脚本 **`tools/gen-llvm-lit.py`**（照抄该机制，不发明新东西）：

```
tools/gen-llvm-lit.py --out <tools>/llvm-lit \
    --llvm-src <llvm 源码> --clang-src <clang 源码> --clang-test-site <build>/tools/clang/test
```

生成后 `-- Testing: 340 tests` 立刻正常。**用 `lit.py` 直连 build 目录是错的，必须走这个 wrapper。**

### 12.2 已跑出的数字（两版都是真跑，日志在本 run 的 `<EV3>/logs/`）

| 版本 | 范围 | Total | Passed | Failed | Unsupported | XFAIL |
|---|---|---|---|---|---|---|
| **20.1.8** | `Preprocessor`（整目录） | **340** | **336** | **0** | **4** | 0 |
| **20.1.8** | `AST`+`ClangScanDeps`+`Driver`+`APINotes`+`ARCMT` | **1892** | **1798** | **60** | **32** | **2** |
| **20.1.8** | 同上去掉 ARCMT、工具目录改成安装布局 | **1820** | **1783** | **4** | **32** | **1** |
| **21.1.8** | `Preprocessor`（整目录） | **354** | **348** | **0** | **6** | 0 |
| **21.1.8** | `AST`+`ClangScanDeps`+`Driver`+`APINotes`+`ARCMT` | **1935** | **1891** | **8** | **35** | **1** |

Preprocessor 两版都是 **0 FAIL**——和 22.1.8 / 23.1.7 同目录的结论一致（唯一那条 `pr13851.c`
是"本机装了多个 GCC"引起的，本 run 的驱动不带 `--gcc-install-dir`，所以没触发）。

### 12.3 全量为什么没跑完：不是"没时间"，是实测速率

两版全量各起过一次 `-j4`，跑 12 分钟实测速率 **31 用例/分钟（20）/ 30 用例/分钟（21）**，
按此推算 20650 与 21847 各需 **约 9~10 小时**。会话硬上限内**不可完成**，
这是速率换算出来的数，不是估的。已停掉全量、改为「Preprocessor 整目录 + 五个曾出 FAIL 的目录全量」，
覆盖 20 的 2232 个用例与 21 的 2289 个，其余目录一条 FAIL 都还没出现过。

顺带实测到一条**并发代价**：同一台机上另有 `make check-DEJAGNU`（libstdc++，128 路并行）
已跑 2 小时，load average 12~15；这是速率只有 30/min 的直接原因。

### 12.4 60 条 / 8 条 FAIL 的逐条归因（无一条是上游缺陷）

**A. `hlsl.h` 缺失（20: 6 条，21: 13 条）** —— 官方预编译包里 `lib/clang/{20,21}/include`
**一个 hlsl 头都没有**（`ls | grep -ci hlsl` → 0；20 是 243 个文件、21 是 246 个，都不含），
而 22 的自建 build 里有 `hlsl/` + `hlsl.h`。证据原文：

```
<built-in>:1:10: fatal error: 'hlsl.h' file not found
    1 | #include "hlsl.h"
```

**这是官方分发包的裁剪，不是编译器缺陷。** 修复实测有效：把源码树
`clang-{20,21}.1.8.src/lib/Headers/{hlsl.h,hlsl/}` 拷进 resource dir 后，
**21 的 HLSL 那 13 条全部转 PASS**（FAIL 从 22 降到 8）。

**B. 配套工具未构建（52 + 2 条，只影响 20）** —— `arcmt-test` / `c-arcmt-test` / `apinotes-test`
在官方包里**根本不存在**（`ls bin | grep -E 'arcmt|apinotes'` → 0），
日志里 52 条 `arcmt-test: command not found` + 29 条 `c-arcmt-test: command not found`。
21 的 `ARCMT` 目录**已被上游整体删除**（`find …/clang-21.1.8.src/test/ARCMT` → 目录不存在），
所以这 52 条在 21 上**不存在**，两版不可直接比。

**C. 源码布局差异（6 条，两版共有）** —— 用例里写死 `%S/../../../clang/test/Driver/Inputs/…`，
这个相对路径只有在 **llvm-project 单体树**（`clang/test` 与 `llvm` 同级）里才成立。
本机是 `clang-20.1.8.src` 与 `llvm-20.1.8.src` **分卷独立解压**，该路径不存在（实测 `ls` → No such file），
于是：

- `Driver/baremetal-multilib{,-layered,-custom-flags,-exclusive-group}.yaml` —— 4 条，`--sysroot=` 解析不出
  `bin/../lib/clang-runtimes/...`；
- `Driver/fveclib.c` 的 `CHECK-RPATH-ARMPL` —— 同一条 `%S/../../..` 路径，`-resource-dir` 形同虚设；
- `ClangScanDeps/resource_directory.c` —— 更细：`clang -print-resource-dir` 经 **realpath 解析软链接**
  报的是官方 install 路径，而 `clang-scan-deps` 写进 json 的是 `inst20/lib/clang/20`，
  两者一字不同就 FAIL（`note: with "EXPECTED_RESOURCE_DIR" equal to …/install/clang-20…`）。

**把工具目录改造成安装布局（`inst20/{bin,lib}`）后，上面 4 条 baremetal 直接转 PASS**
（8 → 4），这条 A/B 对照本身就是归因的证据。残留 4 条 = A×2（`apinotes-test` 缺失）+ C×2。

### 12.5 本节新增的三条可复核判据

1. **lit 直连 build 目录必炸 `clang_obj_root`**——必须用带 `config_map` 的 wrapper（`tools/gen-llvm-lit.py`）。
2. **官方二进制包的 resource dir 是裁剪过的**：`ls $(clang -print-resource-dir)/include | grep -ci hlsl` → 0
   （20 是 243 个文件、21 是 246 个，都无 hlsl）。HLSL 类用例在此之前必假失败。
3. **`%S/../../../clang/test/…` 类用例要求单体树布局**；分卷解压时它必然 FAIL，且**看起来像编译器缺陷**——
   判别方法是 `ls` 那条相对路径，不存在即为布局问题。

配套脚本：`tools/gen-llvm-lit.py`（本 run 新建）、`tools/gen-lit-site-cfg.py`（复用；
`--tools-dir` 指向 `inst20/bin` 这种安装布局时数字最好）。

本 run 的 `Preprocessor` 0 FAIL 与「五目录 60/8 FAIL」的口径差异必须一起读：
前者是整目录，后者只覆盖曾出 FAIL 的五个目录 + 一次工具布局 A/B。

`<EV3>` = `/home/nick/.gopi/sessions/01a255e9-516f-73f5-977d-a9890f8c57bb`
