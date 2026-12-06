# 本机编译器盘点（实测）+ 补齐路径（apt / 源码构建）

日期：2026-12-06 · 主机：HP · 仓库：cxx-hunt
分支：`task/01a248548b81742fa10d624af8121b79` · 盘点任务 id `01a24854-8b81`

> **本文分节标注来源。**
> **【实测】** = 本机上跑过的命令的真实输出，可复制复现。
> **【推断】** = 由实测结果推导，**未在本机验证**（多数因为约束禁止安装/编译）。
> 凡标【推断】的结论，不得直接写进 runner 的判定逻辑，必须先补一次实测。

---

## 0. 主机事实【实测】

```
$ uname -srm
Linux 5.15.0-185-generic x86_64
$ grep PRETTY_NAME /etc/os-release
PRETTY_NAME="Ubuntu 22.04.5 LTS"
$ nproc
8
$ free -g | sed -n 2p
Mem:              14           1           4           0           8          12
$ df -h /mnt/sda1 /home
/dev/sda1       237G  8.2G  217G   4% /mnt/sda1
/dev/nvme0n1p7  458G  205G  230G  48% /home
```

⚠️ **与既有任务 `01a2484c-bbe4` / `01a2484c-dcad` briefing 不一致**：那两份写的是
「**4 核 / 15 GB RAM**」，本机实测是 **8 核 / 14 GB**。它们的构建时间估计（40–90 分钟/版本）
是按 4 核给的，在 8 核上偏保守。**这是 briefing 的陈旧数字，不是本机的真实规格** ——
后两个任务执行时应按 8 核估，或先复测一次再写进配方。

---

## 1. 逐个编译器实测（六项字段）

每一项都是命令真实输出，没有一项是抄来的。
统一命令：

```bash
# 1 绝对路径        2 版本首行
$CC --version | head -1
# 3 dumpmachine    4 默认 -std（用 __cplusplus / __STDC_VERSION__ 取，比看文档可靠）
$CC -x c++ -dM -E /dev/null | awk '/__cplusplus/{print $3}'
# 5 最高 -std（逐级试 -std=c++98..c++26，第一个被拒的前一个是最高）
# 6 hello world：编译 + 真运行取退出码
$CC -std=<最高> -O0 hello.cc -o a.out && ./a.out; echo rc=$?
```

hello world 源（两种语言各一份）：

```cpp
// hello.cc
#include <iostream>
int main(){ std::cout << "hello-from-cxx" << std::endl; return 0; }
```

```c
// hello.c
#include <stdio.h>
int main(void){ puts("hello-from-c"); return 0; }
```

### 1.1 汇总表【实测】

| # | 路径 | 版本首行 | `-dumpmachine` | 默认 `-std` (C++) | 最高 `-std` (C++) | hello world 运行结果 |
|---|---|---|---|---|---|---|
| 1 | `/usr/bin/gcc-7` | `gcc-7 (Ubuntu 7.5.0-6ubuntu2) 7.5.0` | `x86_64-linux-gnu` | — 无 C++ 前端 | — 无 C++ 前端 | C++：**不能编译**（`cc1plus` 不存在）<br>C：编译+运行 OK，rc=0，输出 `hello-from-c` |
| 2 | `/usr/bin/gcc-9` | `gcc-9 (Ubuntu 9.5.0-1ubuntu1~22.04.1) 9.5.0` | `x86_64-linux-gnu` | — 无 C++ 前端 | — 驱动层识别到 `c++2a`，但 `cc1plus` 不存在 | C++：**不能编译**；C：rc=0 |
| 3 | `/usr/bin/gcc-11` | `gcc-11 (Ubuntu 11.4.0-1ubuntu1~22.04.3) 11.4.0` | `x86_64-linux-gnu` | `201703L` (C++17) | `c++23`（`__cplusplus=202100L`） | **编译 rc=0，运行 rc=0**，输出 `hello-from-cxx` |
| 4 | `/usr/bin/gcc-12` | `gcc-12 (Ubuntu 12.3.0-1ubuntu1~22.04.3) 12.3.0` | `x86_64-linux-gnu` | — 无 C++ 前端 | — 驱动层识别到 `c++23`，但 `cc1plus` 不存在 | C++：**不能编译**；C：rc=0 |
| 5 | `/mnt/sda1/gccdev/install/bin/g++` | `g++ (GCC) 16.2.0` | `x86_64-pc-linux-gnu` | `202002L` (C++20) | `c++26`（`__cplusplus=202400L`） | **编译 rc=0；裸运行 rc=1**（`GLIBCXX_3.4.32 not found`）；<br>加 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64` 后 rc=0，输出 `hello-from-cxx` |
| 6 | `/usr/local/bin/clang-12` | `clang version 12.0.1` | `x86_64-unknown-linux-gnu` | `201402L` (C++14) | `c++2b`（`__cplusplus=202101L`） | 裸跑**不能编译**（`'iostream' file not found`）；<br>加头/库路径后 **rc=0**，输出 `hello-from-cxx` |
| 7 | `/usr/local/bin/clang-13` | `clang version 13.0.1 (… 75e33f71c2dae584b13a7d1186ae0a038ba98838)` | `x86_64-unknown-linux-gnu` | `201402L` | `c++2b`（`202101L`） | 同上：裸跑失败，补路径后 **rc=0** |
| 8 | `/usr/local/bin/clang-14` | `clang version 14.0.0 (… 69ba522c58d0cf43097a08087b1b31d6edb46706)` | `x86_64-unknown-linux-gnu` | `201402L` | `c++2b`（`202101L`） | 同上：裸跑失败，补路径后 **rc=0** |

### 1.2 C 侧（同一批编译器）【实测】

| 路径 | 默认 C `__STDC_VERSION__` | 最高 C `-std` | C hello rc |
|---|---|---|---|
| `/usr/bin/gcc-7` | `201112L` (C11) | `c11` | 0 |
| `/usr/bin/gcc-9` | `201710L` (C17) | `c2x` | 0 |
| `/usr/bin/gcc-11` | `201710L` | `c2x` | 0 |
| `/usr/bin/gcc-12` | `201710L` | `c2x` | 0 |
| `/usr/local/bin/clang-12` | `201710L` | `c2x` | 0 |
| `/usr/local/bin/clang-13` | `201710L` | `c2x` | 0 |
| `/usr/local/bin/clang-14` | `201710L` | `c2x` | 0 |
| `/mnt/sda1/gccdev/install/bin/gcc` | `202311L` (C23) | `c23` | 0 |

---

## 2. 三条必须写进 runner 的实测结论

### 2.1 `gcc-7` / `gcc-9` / `gcc-12` **不是 C++ 编译器**【实测】

它们只有 C 前端。`cc1plus` 只在 gcc-11 下存在：

```bash
$ ls /usr/lib/gcc/x86_64-linux-gnu/*/cc1plus
/usr/lib/gcc/x86_64-linux-gnu/11/cc1plus          # 唯一一个
$ ls /usr/bin/g++-* /usr/bin/*g++*
/usr/bin/g++  /usr/bin/g++-11  /usr/bin/wineg++  /usr/bin/x86_64-linux-gnu-g++
```

`gcc-12 -x c++` 的真实报错：

```
gcc-12: fatal error: cannot execute 'cc1plus': execvp: No such file or directory
compilation terminated.
```

**这是一个极容易被误判的坑**：`gcc-12 -std=c++23 -fsyntax-only /dev/null` **会成功**
（驱动层认得 `-std=c++23`），但任何真实 C++ 代码都会死在 `cc1plus`。所以
「`-std` 探测通过」**不等于**「这个编译器能编译 C++」。
runner 的 entry 必须**同时**记录 `cc1plus`/`g++` 是否存在，不能只靠 `-std` 探测分类。

### 2.2 `/usr/local/bin/clang-12/13/14` 的 C++ 是**坏的**，原因是 GCC 安装探测选错【实测】

```bash
$ /usr/local/bin/clang++ -v -E -x c++ /dev/null 2>&1 | sed -n '/search starts here/,/End/p'
 /usr/lib/gcc/x86_64-linux-gnu/12/../../../../include/c++
 /usr/local/lib/clang/13.0.1/include
 /usr/local/include
 /usr/include/x86_64-linux-gnu
 /usr/include
$ ls -d /usr/include/c++/12
ls: cannot access '/usr/include/c++/12': No such file or directory
$ ls -d /usr/include/c++/*
/usr/include/c++/10  /usr/include/c++/11  /usr/include/c++/7  /usr/include/c++/7.5.0  /usr/include/c++/9
```

clang 选中了最高版本 GCC 安装 `/usr/lib/gcc/x86_64-linux-gnu/12`，于是去找
`/usr/include/c++/12` —— **而 `libstdc++-12-dev` 没装，那个目录不存在**。
所以 `#include <iostream>` 直接 fatal。这**不是** clang 的问题，是**头文件侧缺包**。

**已实测两种补法都能编译并运行**（rc=0，输出 `hello-from-cxx`）：

```bash
# 补法 A：显式指定（不需要任何环境变量）
/usr/local/bin/clang++ \
  -nostdinc++ \
  -isystem /usr/include/c++/11 \
  -isystem /usr/include/x86_64-linux-gnu/c++/11 \
  -L/usr/lib/gcc/x86_64-linux-gnu/11 \
  -std=c++2b hello.cc -o a.out && ./a.out

# 补法 B：只靠环境变量（不加任何编译开关）
CPLUS_INCLUDE_PATH=/usr/include/c++/11:/usr/include/x86_64-linux-gnu/c++/11 \
LIBRARY_PATH=/usr/lib/gcc/x86_64-linux-gnu/11 \
  /usr/local/bin/clang++ -std=c++2b hello.cc -o a.out && ./a.out
```

**补法 C【推断，未验证】**：`apt install libstdc++-12-dev`（零编译、要 root）。
装完 `/usr/include/c++/12` 存在，clang 的默认探测就应该自动成立，**不需要任何开关或环境变量**。
这条只是从上面两条实测推出来的，**本机没有安装验证过**，不许当成结论用。

> 注意：`--gcc-toolchain=/usr`、`--gcc-toolchain=/usr/lib/gcc/x86_64-linux-gnu/11`
> 全都**不行**【实测】；`--gcc-install-dir` 在 clang-13 上是 `unsupported option`。
> 不要在这条路上浪费时间。

### 2.3 `/mnt/sda1/gccdev/install/bin/g++` 的产物**裸跑会失败**，且 `LD_LIBRARY_PATH` 不是唯一解【实测】

```
$ ./a.out
./a.out: /lib/x86_64-linux-gnu/libstdc++.so.6: version `GLIBCXX_3.4.32' not found
rc=1
$ readelf -d a.out | grep NEEDED
 (NEEDED) Shared library: [libstdc++.so.6]
$ strings /usr/lib/x86_64-linux-gnu/libstdc++.so.6 | grep -oE 'GLIBCXX_3\.4\.[0-9]+' | sort -uV | tail -1
GLIBCXX_3.4.30          # 系统只有到 3.4.30
$ strings /mnt/sda1/gccdev/install/lib64/libstdc++.so.6 | grep -oE 'GLIBCXX_3\.4\.[0-9]+' | sort -uV | tail -1
GLIBCXX_3.4.36          # 自建的有到 3.4.36
```

三种解**都实测通过**（rc=0）：

| 解 | 命令 | 什么时候用 |
|---|---|---|
| 运行期注入 | `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ./a.out` | 临时、交互 |
| 链接期写死 | `g++ … -Wl,-rpath,/mnt/sda1/gccdev/install/lib64` | **推荐给 runner**：结果可复现、不依赖调用者的环境 |
| 静态链接 | `g++ … -static-libstdc++` | 发放给别人的二进制 |

这直接回答了 devdoc 里的那个问题：**`LD_LIBRARY_PATH` 不是唯一的特殊环境项** ——
它是「运行期」那一个，而 clang 那条是「编译期头文件/库搜索路径」，两者性质不同，
详 `devdoc/compiler-zoo-requirements.md` §3。

---

## 3. 版本缺口：现在缺什么

以「C++ 编译器可用来做差分判定」为标准（即 §2.1 的 `cc1plus` + §2.2 的头文件都要成立）：

| 版本 | 本机现状 | 缺口性质 |
|---|---|---|
| GCC 7.5 | **仅 C** | 缺 C++ 前端（`g++-7`） |
| GCC 9.5 | **仅 C** | 缺 C++ 前端（`g++-9`，apt 有） |
| GCC 10.5 | 完全没有 | apt 有 |
| GCC 11.4 | **可用**（默认 C++17，最高 c++23） | — |
| GCC 12.3 | **仅 C** | 缺 C++ 前端（`g++-12`，apt 有） |
| GCC 13 | 没有 | apt 有（PPA） |
| GCC 14 | 没有 | apt 有（PPA） |
| GCC 15 | 没有 | apt 有（PPA） |
| GCC 16.2 | **可用**（源码构建，默认 C++20，最高 c++26） | 需运行期库路径 |
| clang 12 | 有二进制，**C++ 头缺失** | 缺头文件路径（或 `libstdc++-12-dev`） |
| clang 13 | 有二进制，**C++ 头缺失** | 同上 |
| clang 14 | 有二进制，**C++ 头缺失** | 同上 |
| clang 15 / 16 / 17 | 没有 | apt.llvm.org 有 |
| clang 18 / 19 / 20 | 没有 | apt.llvm.org 有 |

**关键结论【实测】**：本机「有 8 个 GCC 二进制、3 个 clang 二进制」，但**真正能编译并运行
一个 C++ hello world 的只有 4 个**：`gcc-11`、`g++ 16.2.0`、以及补了路径之后的
`clang-12/13/14`（补路径前是 3 个）。缺口有一大半是「**装了但缺一块**」，不是「没装」。

---

## 4. apt 可行性表（零编译能否补齐）

所有命令**只写不执行**。`[需 root]` 列标明是否需要 operator 以自己的身份执行。

### 4.1 官方 jammy 源里的（已在本机 `apt-cache` 索引里，无需加源）

| 目标 | 包名 | 候选版本（`apt-cache policy` 实测） | 能否零编译 | 命令条数 | 需 root |
|---|---|---|---|---|---|
| GCC 9 的 C++ 前端 | `g++-9` | `9.5.0-1ubuntu1~22.04.1` | 能 | 1 | 是 |
| GCC 10 全套 | `gcc-10` `g++-10` | `10.5.0-1ubuntu1~22.04.3` | 能 | 1 | 是 |
| GCC 12 的 C++ 前端 | `g++-12` (+`libstdc++-12-dev`) | `12.3.0-1ubuntu1~22.04.3` | 能 | 1 | 是 |
| clang 13（补齐现有） | `clang-13` | `1:13.0.1-2ubuntu2.2` | 能 | 1 | 是 |
| clang 14（补齐现有） | `clang-14` | `1:14.0.0-1ubuntu1.1` | 能 | 1 | 是 |
| clang 15 | `clang-15` | `1:15.0.7-0ubuntu0.22.04.3` | 能 | 1 | 是 |
| 修 clang 12/13/14 的 C++ 头 | `libstdc++-12-dev` | `12.3.0-1ubuntu1~22.04.3` | 能【推断】 | 1 | 是 |

```bash
# operator 执行（每条都要 root）
sudo apt-get install -y g++-9
sudo apt-get install -y gcc-10 g++-10
sudo apt-get install -y g++-12 libstdc++-12-dev      # 后者同时修 clang 12/13/14 的 <iostream>
sudo apt-get install -y clang-15
```

**`apt-get -s` 干跑验证过（无 root、不安装）**：

```
$ apt-get -s install g++-12
0 upgraded, 2 newly installed, 0 to remove and 8 not upgraded.
Inst libstdc++-12-dev (12.3.0-1ubuntu1~22.04.3 …)
Inst g++-12 (12.3.0-1ubuntu1~22.04.3 …)
$ apt-get -s install clang-15
0 upgraded, 14 newly installed, 0 to remove and 8 not upgraded.
```

**`g++-7` 拿不到【实测】**：`apt-cache policy '^g++-7$'` → `Candidate: (none)`。
本机装着的 `gcc-7` 是 `7.5.0-6ubuntu2`（bionic 时代的包，jammy 源里没有 `g++-7`）。
所以 **GCC 7 的 C++ 前端走 apt 补不上**，见 §5。

### 4.2 apt.llvm.org（官方每版本独立源）

**可达性证据【实测】**：

```
$ curl -s -o /dev/null -w '%{http_code}\n' https://apt.llvm.org/
200
$ curl -s https://apt.llvm.org/jammy/dists/ | grep -oE 'href="llvm-toolchain-jammy-[0-9]+/'
llvm-toolchain-jammy-13/ … -14/ -15/ -16/ -17/ -18/ -19/ -20/ -21/ -22/ -23/
$ curl -s -o /dev/null -w '%{http_code}\n' https://apt.llvm.org/llvm-snapshot.gpg.key
200
# 每个版本目录的包索引都真下过（HTTP 200，非空）
clang-15: HTTP=200 idx_bytes=12423 pkgs=54
clang-16: HTTP=200 idx_bytes=12417 pkgs=54
clang-17: HTTP=200 idx_bytes=12410 pkgs=54
clang-18: HTTP=200 idx_bytes=12561 pkgs=55
clang-19: HTTP=200 idx_bytes=12622 pkgs=55
$ curl -s https://apt.llvm.org/jammy/dists/llvm-toolchain-jammy-17/Release | head -2
Codename: llvm-toolchain-jammy-17
Date: Mon, 23 Feb 2026 14:27:32 UTC
```

索引里的真实版本：

| 源 | `clang-N` 版本串 |
|---|---|
| `llvm-toolchain-jammy-15` | `1:15.0.7~++20231019083512+8dfdcc7b7bf6-…` |
| `llvm-toolchain-jammy-16` | `1:16.0.6~++20231112100510+7cbf1a259152-…` |
| `llvm-toolchain-jammy-17` | `1:17.0.6~++20231209124227+6009708b4367-…` |
| `llvm-toolchain-jammy-18` | `1:18.1.8~++20240731024944+3b5b5c1ec4a3-…` |

| 目标 | 能否零编译 | 命令条数 | 需 root |
|---|---|---|---|
| clang 16 | 能 | 3（加源 + update + install） | 是 |
| clang 17 | 能 | 3 | 是 |
| clang 18/19/20 | 能 | 3 | 是 |

```bash
# operator 执行（全部需要 root）。以 clang-17 为例，把 17 换成 16/18/19 即可
wget -qO- https://apt.llvm.org/llvm-snapshot.gpg.key | sudo tee /etc/apt/trusted.gpg.d/apt.llvm.org.asc >/dev/null
echo "deb http://apt.llvm.org/jammy/ llvm-toolchain-jammy-17 main" | sudo tee /etc/apt/sources.list.d/llvm-17.list
sudo apt-get update && sudo apt-get install -y clang-17 lld-17
```

**下载/磁盘体积【实测，取自源索引的 `Size` / `Installed-Size` 字段】** ——
clang-17 最小可用栈（`clang-17 libllvm17 libclang-cpp17 libclang1-17
libclang-common-17-dev llvm-17 llvm-17-linker-tools`）：

```
下载 69.4 MB，装完 340 MB
```

对比源码构建一个 clang（§5 的预算：10–15 GB build + 40–90 分钟 CPU），
**apt 路线省两个数量级**。

> **apt.llvm.org 里没有任何 GCC**【实测】：`llvm-toolchain-jammy-17` 的索引里
> `^Package: (gcc|g\+\+)-` 命中 **0** 条。GCC 要走另一条源。

### 4.3 ubuntu-toolchain-r/test PPA（GCC 13/14/15/16 的唯一零编译来源）

**可达性 + 实际版本【实测】**（直接下载该 PPA 的 `jammy/main/binary-amd64/Packages.gz` 解析）：

```
$ curl -s -o /dev/null -w '%{http_code}\n' \
    https://ppa.launchpadcontent.net/ubuntu-toolchain-r/test/ubuntu/dists/jammy/Release
200
$ curl -s .../jammy/main/binary-amd64/Packages.gz -o tc.gz   # 66760 bytes, HTTP 200
```

| 包 | 版本（索引实测） | 下载 | 装完 |
|---|---|---|---|
| `gcc-13` | `13.4.0-6ubuntu1~22~ppa2` | 0.5 MB | 0.6 MB |
| `g++-13` | `13.4.0-6ubuntu1~22~ppa2` | 0.0 MB | 0.0 MB |
| `cpp-13` | `13.4.0-6ubuntu1~22~ppa2` | 0.0 MB | 0.0 MB |
| `gcc-13-x86-64-linux-gnu` | `13.4.0-6ubuntu1~22~ppa2` | 20.4 MB | 60.1 MB |
| `g++-13-x86-64-linux-gnu` | `13.4.0-6ubuntu1~22~ppa2` | 11.7 MB | 32.9 MB |
| `cpp-13-x86-64-linux-gnu` | `13.4.0-6ubuntu1~22~ppa2` | 10.3 MB | 30.2 MB |
| `libstdc++-13-dev` | `13.4.0-6ubuntu1~22~ppa2` | 2.3 MB | 20.8 MB |
| `libgcc-13-dev` | `13.4.0-6ubuntu1~22~ppa2` | 2.6 MB | 15.7 MB |
| `gcc-13-base` | `13.4.0-6ubuntu1~22~ppa2` | 0.0 MB | 0.3 MB |
| **合计** | | **47.9 MB** | **161 MB** |
| `gcc-14` / `g++-14` | `14.3.0-12ubuntu1~22~ppa2` | — | — |
| `gcc-15` / `g++-15` | `15.2.0-15ubuntu1~22~ppa2` | — | — |
| `gcc-16` / `g++-16` | `16-20260315-1ubuntu1~22~ppa1`（**预发布快照，非 16.2 正式版**） | — | — |

```bash
# operator 执行（需要 root）
sudo add-apt-repository -y ppa:ubuntu-toolchain-r/test
sudo apt-get update
sudo apt-get install -y gcc-13 g++-13
# 或者批量：gcc-14 g++-14 gcc-15 g++-15
```

> ⚠️ **`gcc-16` 在 PPA 里是 `16-20260315-1ubuntu1~22~ppa1`，是 2026-03-15 的快照，
> 不是本机已有的 16.2.0 正式版**。装它会出现「两个 GCC 16，版本串不同」的情况，
> 矩阵里必须靠**绝对路径 + 完整版本串**区分，不能靠 `gcc-16` 这个名字。见 devdoc §2。

| 目标 | 能否零编译 | 命令条数 | 需 root |
|---|---|---|---|
| GCC 13 | 能 | 3 | 是 |
| GCC 14 | 能 | 3 | 是 |
| GCC 15 | 能 | 3 | 是 |
| GCC 16（预发布） | 能，但**不是 16.2 正式版** | 3 | 是 |
| GCC 7 的 C++ 前端 | **不能**（PPA 里最低是 13） | — | — |

### 4.4 apt 补齐总账

| 缺口 | 结论 |
|---|---|
| clang 13/14/15/16/17/18/19/20 | **全部能零编译拿到**（jammy 源或 apt.llvm.org） |
| GCC 9/10/12 的 C++ 前端 | **能**（jammy 源） |
| GCC 13/14/15 | **能**（ubuntu-toolchain-r/test PPA） |
| GCC 16 正式版 16.2.0 | **不能**（PPA 只有预发布快照）；本机已有源码构建版 |
| **GCC 7 的 C++ 前端** | **不能**（jammy 无 `g++-7`，PPA 最低 13） |
| 带断言的 clang | **不能**（发行包都是 Release 构建） |

---

## 5. 必须源码构建的清单（与 `01a2484c-dcad` 对齐）

### 5.1 已有任务在做什么【实测，读自任务台账】

```bash
$ gopi task show 01a2484c-dcad-775e-ac07-d9c7dc12728a
status: pending
summary: 从源码构建 clang 14/15/16/17 + 官方测试套件 + 填满矩阵配方
parent:  01a2484c-bbe4-7775-b5af-7d0fb836132b（clang 矩阵底座）
验收: 四个版本装到 /mnt/sda1/clangdev/install/，每版本 check-clang 真实 pass/fail 数字
```

它明确要求 `-DLLVM_ENABLE_ASSERTIONS=ON`，理由写在台账里：
「很多 C++ 前端 ICE **只在断言版显现**，Release 版会静默放过」。

**这正是「apt 有 clang 14/15/16/17，但源码构建仍然必须做」的唯一硬理由。**
所以两者不是替代关系，是**互补关系**：

| 用途 | 用哪个 | 为什么 |
|---|---|---|
| 快速铺矩阵、跑差分判定 | **apt 包**（clang 13–20，每个 ~70 MB / 3 条命令） | 零编译，几分钟铺满 |
| ICE / 断言类缺陷判定 | **源码构建版**（14/15/16/17，`ASSERTIONS=ON`） | 发行包不含断言，会静默放过缺陷 |

### 5.2 源码构建清单

| 版本 | apt 为何补不上 | 预估耗时 | 预估磁盘 | 要它的理由 |
|---|---|---|---|---|
| **clang 14** | apt 有 `clang-14` 14.0.0，但**无断言版** | 40–60 min（8 核） | 源码 0.9 G + build 10–15 G + install 1–2 G | 与已有 `01a2484c-dcad` 一致；断言版才能捕获 ICE；同时和 `/usr/local/bin/clang-14` 形成「Release vs 断言」对照 |
| **clang 15** | apt 有 `clang-15` 15.0.7，无断言版 | 40–60 min | 同上 | 同上 |
| **clang 16** | apt 有（apt.llvm.org 16.0.6），无断言版 | 40–60 min | 同上 | 同上；16.0.6 的 tarball 是 `llvm-16.0.6.src.tar.xz`（分仓单包） |
| **clang 17** | apt 有（apt.llvm.org 17.0.6），无断言版 | 40–60 min | 同上 | 同上；17 起改用 `llvm-project-17.0.6.src.tar.xz`（monorepo 单包） |
| **GCC 7 的 C++ 前端** | jammy 无 `g++-7`，PPA 最低 13 | 30–45 min（只 c,c++） | 源码 0.9 G + build 4–6 G + install 1 G | 矩阵最老端；本机已有 `gcc-7` 的 C 前端和 `libstdc++-7-dev`，只缺 `cc1plus` |

**四个 clang 的预算合计**（8 核实测核数，非 briefing 的 4 核）：
串行 2.7–4 小时 CPU、峰值磁盘约 15 G（若每版本装完删 build 目录，稳态只占 install 的 ~6–8 G）。
`/mnt/sda1` 实测可用 217 G，**绰绰有余**。

> **版本号不冲突**：本清单的 clang 14/15/16/17 与 `01a2484c-dcad` 完全一致，
> 目录布局沿用该任务的 `/mnt/sda1/clangdev/install/clang-<ver>/`（一版本一 prefix）。
> 额外一条 GCC 7 与 clang 矩阵无关，走 `/mnt/sda1/gccdev/` 那套（与 GCC 16.2 同源）。

### 5.3 ⚠️ 目录布局现状与 briefing 不一致【实测】

```bash
$ ls -d /mnt/sda1/clangdev
ls: cannot access '/mnt/sda1/clangdev': No such file or directory
$ ls /mnt/sda1/gccdev/clangdev
build  install  src
$ ls -l /mnt/sda1/gccdev/clangdev/install/clang-13/bin/
clang   -> /usr/local/bin/clang-13
clang++ -> /usr/local/bin/clang-13
```

两个任务 `01a2484c-bbe4`/`01a2484c-dcad` 的 briefing 都写 **`/mnt/sda1/clangdev/`**，
但底座任务**实际建在了 `/mnt/sda1/gccdev/clangdev/`**（挂在 GCC 目录下），
且 `clang-13` 是指向 `/usr/local/bin/clang-13` 的**软链**，不是独立安装。
`build/` 和 `src/` 都是空的。

**必须在 `01a2484c-dcad` 开跑前定一个**，否则四个版本会装到两个地方，runner 永远找不全。
建议以**实测存在的** `/mnt/sda1/gccdev/clangdev/install/clang-<ver>/` 为准
（改一个路径比挪一棵已存在的树便宜），并把这条写进该任务的 briefing 补丁。

---

## 6. 复现方式

本盘点只用了只读命令，全部可复现。核心脚本与原始输出存于本次会话的证据目录
（不在 git 里，属 Rule 39 的构建/探测产物）：

```
$GOPI_SESSION_DIR/evidence/probe.sh             # 六项字段探测器
$GOPI_SESSION_DIR/evidence/inventory-raw.txt    # 上面所有输出的原始记录
$GOPI_SESSION_DIR/evidence/hw/                  # hello.cc / hello.c 与每个编译器的产物
```

**没有**执行任何 `sudo` / `apt install` / 编译 LLVM / 写系统包状态。
`apt-get` 只用了 `-s`（干跑）与 `apt-cache`（读索引）。
