# LLVM/Clang 官方构建流程逐条对照（HP 本机实测，2026-12-29）

对照对象：`/mnt/sda1/gccdev/clangdev/build/clang-23.1.7`（2026-12-15 建成，assertions ON）。
官方出处（本地 23.1.7 源码树 `llvm/docs/`，与官网同文）：
- https://llvm.org/docs/GettingStarted.html ← `llvm/docs/GettingStarted.md`
- https://llvm.org/docs/CMake.html ← `llvm/docs/CMake.md`
- https://github.com/llvm/llvm-project/blob/main/README.md ← `README.md`
- https://clang.llvm.org/docs/Toolchain.html ← `clang/docs/Toolchain.md`

## 1. 逐条对照表（官方原文/URL → 我们实际值 → 合规）

| # | 官方条目（原文出处） | 我们的实际值（CMakeCache.txt 实测） | 合规 |
|---|---|---|---|
| 1 | `cmake -S llvm -B build -G Ninja [options]`（GettingStarted.md:52「cmake -S llvm -B build -G <generator> [options]」） | `CMAKE_GENERATOR:INTERNAL=Ninja`，-S llvm -B build | ✅ |
| 2 | `-DLLVM_ENABLE_PROJECTS='...'`（:67「A semicolon-separated list of the LLVM subprojects you'd like to additionally build」） | `clang` | ✅ |
| 3 | `-DCMAKE_INSTALL_PREFIX=directory`（:75，默认 `/usr/local`） | `/mnt/sda1/gccdev/clangdev/install/clang-23.1.7`（注：23.1.7 只 make 到 build 树，**install 目录尚未生成**，见 §3） | ⚠️ 偏差见 §3-1 |
| 4 | `-DCMAKE_BUILD_TYPE=type`（:78，值 Debug/Release/RelWithDebInfo/MinSizeRel） | `Release` | ✅ |
| 5 | `-DLLVM_ENABLE_ASSERTIONS=ON`（:83；CMake.md:496「Defaults to ON if and only if CMAKE_BUILD_TYPE is Debug」） | `ON`（Release+ON，是官方明说的「You can manually set … to override the default」） | ✅（有意偏离默认，符合文档） |
| 6 | `-DLLVM_USE_LINKER=lld`（:87「assuming it is installed on your system … dramatically speed up link times」） | 未设（`LLVM_ENABLE_LLD=OFF`，`LLVM_USE_LINKER` 空）；用系统 ld.bfd（clang-17.0.6 的 cache 里是 gold） | ⚠️ 非强制（官方标 "if …"），仅是速度/内存 QoI |
| 7 | `-DLLVM_PARALLEL_{COMPILE,LINK,TABLEGEN}_JOBS=N`（:90） | 空（未限流）；本机 14GB 内存，我在实测中踩过 OOM（-j4 -j6 并发） | ⚠️ 建议设 `LLVM_PARALLEL_LINK_JOBS=1` |
| 8 | `ninja check-all` / `check-<project>`（:102「The check-all target … will run the regression tests」、:106「most LLVM sub-projects generate their own check-<project> target」） | `LLVM_INCLUDE_TESTS=ON`、`CLANG_INCLUDE_TESTS=ON`；跑过 `llvm-lit` 全量（24946 Total/19064 Passed/27 XFAIL/42 Failed→补工具后 33 转 PASS，剩 8 为本地研究补丁）；`ninja check-all` 没跑 | ✅ 测试配置合规；`ninja check-clang` 目标未直接跑（用 llvm-lit 路径） |
| 9 | `CLANG_INCLUDE_TESTS=ON (Required for check-clang only)`（GettingStarted.md:183 standalone 表） | `CLANG_INCLUDE_TESTS=ON` | ✅ |
| 10 | `LLVM_INSTALL_UTILS=ON`（CMake.md:816「utility binaries like FileCheck and not will be installed to CMAKE_INSTALL_PREFIX」；GettingStarted.md standalone 表：llvm 需 `LLVM_INSTALL_UTILS=ON`） | `LLVM_INSTALL_UTILS=OFF`；install 前缀 clang-17.0.6/bin 里 **FileCheck=0**（grep -c 实测） | ⚠️ 偏差：install 树不带 FileCheck/not，只在 build 树有（check-clang 在 build 树跑所以不影响测试） |
| 11 | Host C++ 工具链（GettingStarted.md:325-338「LLVM is very demanding of the host C++ compiler … GCC 7.4」） | `CMAKE_C_COMPILER=/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang`，`CMAKE_CXX_COMPILER=…/clang++`；`CMAKE_CXX_FLAGS=-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -Wno-unused-command-line-argument` | ✅ 合规（clang 可当 host；libstdc++ 4.8.3+ 支持，Toolchain.md:312） |
| 12 | GettingStarted.md:429 起「Once you have a GCC toolchain … `-DCMAKE_CXX_LINK_FLAGS="-Wl,-rpath,$HOME/toolchains/lib64 -L$HOME/toolchains/lib64"`」 | `CMAKE_EXE_LINKER_FLAGS=-L/usr/lib/gcc/x86_64-linux-gnu/11`，`LLVM_LOCAL_RPATH` 空 | ✅ 实质等价（链接到系统 gcc-11 目录下的系统 libstdc++.so；需核实该路径只含 dev symlink 指向系统库，见 §2-2） |
| 13 | RUNPATH：GettingStarted.md:444「All of LLVM's shipping binaries have an rpath pointing at `$ORIGIN/../lib`」 | clang-23 `RUNPATH=$ORIGIN/../lib:$ORIGIN/../lib/x86_64-unknown-linux-gnu:`；17/14 等 `$ORIGIN/../lib` | ✅ |
| 14 | 链接库：官方未强求某一 libstdc++；要求「binaries will find libstdc++.so.6」（:444-450） | NEEDED: libstdc++.so.6, libgcc_s.so.1, libm, libz, libzstd, libc；ldd 全部解到 `/lib/x86_64-linux-gnu/`（GLIBCXX 最高需求 3.4.30 = 系统提供 3.4.30）；**未加载任何 GCC 目录的 .so** | ✅ |
| 15 | `LLVM_ENABLE_RUNTIMES`（CMake.md:242，如 libcxx/libcxxabi 需单独启用） | 空（不构建 libc++，用 libstdc++） | ✅（Toolchain.md:312 支持 libstdc++） |
| 16 | GCC 探测（clang/docs/Toolchain.md:320「Users can point to their GCC installation by using the `-gcc-toolchain` or by using `-gcc-install-dir` flag」；GettingStarted.md:459 `--gcc-toolchain=`） | 运行时未传 `--gcc-toolchain`/`--gcc-install-dir`；`GCC_INSTALL_PREFIX` 空；`clang -v` 实测「Selected GCC installation: /usr/lib/gcc/x86_64-linux-gnu/12」，include 用 `/usr/include/c++/12` | ⚠️ 见 §2-1：host 用 gcc-11 头/库编 clang，而 clang 运行期给用户代码选 gcc-12 安装 → 两套并存，属可解释的偏差 |
| 17 | `LLVM_ENABLE_RTTI=OFF`、`LLVM_ENABLE_EH=OFF`、`BUILD_SHARED_LIBS=OFF`（CMake.md 默认值） | OFF/OFF/OFF | ✅ 默认 |
| 18 | `LLVM_TARGETS_TO_BUILD`（CMake 默认 all） | `X86` | ⚠️ 有意的子集（省空间） |
| 19 | `LLVM_ENABLE_ZLIB/ZSTD=LIBXML2=ON`（CMake.md:714/720 默认 ON if found） | ON/ON/ON | ✅ |
| 20 | `LLVM_ENABLE_Z3_SOLVER`（默认 OFF） | OFF | ✅ |
| 21 | `LLVM_INCLUDE_EXAMPLES/BENCHMARKS`（CMake.md 默认 OFF） | OFF/OFF | ✅ |
| 22 | `LLVM_ENABLE_PEDANTIC/WARNINGS=ON`、`LLVM_ENABLE_WERROR=OFF`（默认） | ON/ON/OFF | ✅ |
| 23 | `LLVM_BUILD_TESTS=OFF`（与 LLVM_INCLUDE_TESTS 不同的运行时测试开关） | OFF（22/17 为 OFF / clang-17 为 ON） | ✅ 无影响 |
| 24 | `LLVM_ENABLE_LIBXML2=ON`、`LLVM_ENABLE_LIBPFM=ON`、`LLVM_ENABLE_OCAMLDOC=ON`、`LLVM_ENABLE_BINDINGS=ON`、`LLVM_ENABLE_LIBEDIT=ON`、`LLVM_ENABLE_TERMINFO`（默认 ON） | 同上（TERMINFO 未显式设 → 默认探测） | ✅ |
| 25 | `LLVM_ENABLE_CRASH_OVERRIDES=ON`（默认） | ON | ✅ |
| 26 | `LLVM_ENABLE_PER_TARGET_RUNTIME_DIR=ON` | ON | ✅ |
| 27 | 源码获取（GettingStarted.md:140 release tarball；README.md「Getting the Source Code and Building LLVM」） | 23.1.7 用 `llvm-project-23.1.7.src` 解包树 | ✅ |
| 28 | clang 用 libstdc++ 的规则（Toolchain.md:312「Clang supports libstdc++ 4.8.3 … and later」） | 运行期选 libstdc++-12（宿主机装 g++-12 后） | ✅ |

## 2. 偏差详解与修正

### 2-1（唯一实质偏差）host 构建 stdlib（gcc-11 头）与运行时选中 GCC 安装（gcc-12）不是同一个
- 现象：`CMAKE_CXX_FLAGS` 显式注入 `-isystem /usr/include/c++/11 …`，`CMAKE_EXE_LINKER_FLAGS=-L/usr/lib/gcc/x86_64-linux-gnu/11`；而 `clang-23 -v` 对用户程序「Selected GCC installation: /usr/lib/gcc/x86_64-linux-gnu/12」，默认 include `/usr/include/c++/12`。
- 官方对这两种路径分别有说法：构建时选 host toolchain 用 `CC/CXX` + rpath/L（GettingStarted.md:429-441），运行期 clang 自己探 GCC 安装（Toolchain.md:320-321，可用 `--gcc-toolchain=`/`--gcc-install-dir=` 指认）。
- 后果：**clang 自身运行库**只依赖系统 libstdc++.so.6（GLIBCXX≤3.4.30），不受此影响（已实测 ldd/objdump）；**但 clang 编译用户 C++ 时**用的是 gcc-12 的头文件（/usr/include/c++/12 存在）而链接默认可能落到 gcc-11 的 libstdc++（我们早先 `-L…/11 -lstdc++` 的笔记即此）；12→11 的库版本落差会造成 `GLIBCXX_3.4.3x not found` 这类运行期错。这不是 clang 缺陷，是宿主两套 gcc 并存的配置面。
- 修正（三选一）：①统一用同一 GCC 版本做 host 与 runtime（如 `--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/12` 写在 clang 配置文件，或重配时去掉 11 的注入）；②既然目标是用 GCC 16.2.0 的 libstdc++，则 `--gcc-install-dir=/mnt/sda1/gccdev/install` + rpath 到 install/lib64；③保持现状但文档化：clang 产物只要求系统 libstdc++（实测满足），编译用户程序默认用 gcc-12。
- 另注：这一偏差不是 clang 报错位置错位的原因——后者已定位为 Sema/Parser 的 use-after-free（见 `clang-error-location-misplacement-root-cause.md`）。

### 2-2 需核实点
- `-L/usr/lib/gcc/x86_64-linux-gnu/11` 下 `libstdc++.so` 已实测为符号链接 `-> ../../../x86_64-linux-gnu/libstdc++.so.6`，`readlink -f` = `/usr/lib/x86_64-linux-gnu/libstdc++.so.6.0.30`（即系统库，GLIBCXX_3.4.30）。故 `-L…/11` 只起定位 soname 的作用，不会引入第二份 libstdc++；`ldd` 也解为 `/lib/x86_64-linux-gnu/libstdc++.so.6`。无问题。

### 2-3 非合规但无碍的偏差
- `LLVM_INSTALL_UTILS=OFF`（install 树无 FileCheck/not）、`LLVM_TARGETS_TO_BUILD=X86`（非全 target）、`LLVM_USE_LINKER` 未用 lld、`LLVM_PARALLEL_LINK_JOBS` 未设。均不违反官方文档的 MUST，属于节省资源的有意选择；重做时建议至少设 `LLVM_INSTALL_UTILS=ON` 与 `LLVM_PARALLEL_LINK_JOBS=1`。

## 3. 「按官方流程完整重做一遍」可执行清单（待 nick 点头后才跑）

```bash
# 0) 前置：确认 host 编译器与库（官方 GettingStarted §Host C++ Toolchain）
gcc --version; g++ --version; clang-17 --version     # 需 GCC ≥ 7.4 / 支持 C++17 的 clang
df -h /mnt/sda1                                       # 23.1.7 构建约 4.0G build + 2.8G install，留 ≥10G

# 1) 源码（官方 release tarball，GettingStarted §Getting the Source Code）
SRC=/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src
BUILD=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7-official
INST=/mnt/sda1/gccdev/clangdev/install/clang-23.1.7-official

# 2) 配置（逐项对齐官方文档；标 ★ 的是对本次偏差的修正）
cmake -G Ninja -S $SRC/llvm -B $BUILD \
  -DCMAKE_BUILD_TYPE=Release \                # GettingStarted:78
  -DLLVM_ENABLE_ASSERTIONS=ON \               # GettingStarted:83 / CMake.md:494-496（Release 默认 OFF，手动 override）
  -DLLVM_ENABLE_PROJECTS=clang \              # GettingStarted:67
  -DLLVM_TARGETS_TO_BUILD=X86 \               # 有意子集（默认 all）
  -DCMAKE_INSTALL_PREFIX=$INST \              # GettingStarted:75
  -DLLVM_INSTALL_UTILS=ON \                   # ★ 修正：CMake.md:816 / GettingStarted:183 表格
  -DCLANG_INCLUDE_TESTS=ON \                  # GettingStarted:183（check-clang 必须）
  -DLLVM_INCLUDE_TESTS=ON \                   # CMake.md:776 默认 ON
  -DLLVM_PARALLEL_LINK_JOBS=1 \               # ★ 修正：GettingStarted:90（14GB 内存）
  -DCMAKE_C_COMPILER=clang-17 -DCMAKE_CXX_COMPILER=clang++-17 \   # 或系统 g++；官方允许 clang host
  -DCMAKE_CXX_FLAGS="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -Wno-unused-command-line-argument" \
  -DCMAKE_EXE_LINKER_FLAGS="-L/usr/lib/gcc/x86_64-linux-gnu/11"
  # 若选 GCC 16.2 工具链做 host，则按 GettingStarted:429-435 加：
  #   -DCMAKE_CXX_LINK_FLAGS="-Wl,-rpath,/mnt/sda1/gccdev/install/lib64 -L/mnt/sda1/gccdev/install/lib64"

# 3) 构建（官方 GettingStarted:99）
ninja -C $BUILD            # 建议 -j4 上下；14GB 机器勿并行两套

# 4) 测试（官方 GettingStarted:102-106）
ninja -C $BUILD check-clang    # 或 llvm-lit 全量（我们实测用过；注意 LD_LIBRARY_PATH/系统 libstdc++ 版本）
# 可选：ninja -C $BUILD check-all

# 5) 安装（官方 GettingStarted:52 + CMake.md:98「cmake -DCMAKE_INSTALL_PREFIX … -P cmake_install.cmake」等价于）
ninja -C $BUILD install
# 验证安装树自带测试工具（LLVM_INSTALL_UTILS=ON 的产物）
ls $INST/bin/FileCheck $INST/bin/not

# 6) 安装后自检（逐项留证据文件）
$INST/bin/clang --version
ldd $INST/bin/clang-23 | grep -E 'stdc\+\+|gcc_s'        # 应指向系统或已声明 prefix
readelf -d $INST/bin/clang-23 | grep -E 'NEEDED|RUNPATH'
$INST/bin/clang -v -std=c++20 -fsyntax-only /dev/null 2>&1 | grep -i 'Selected GCC installation'
$INST/bin/clang++ -std=c++20 -x c++ - -o /tmp/hi <<<'#include <iostream>
int main(){std::cout<<"hi\n";}' && /tmp/hi
```

## 4. 我们实际测过的对照结论（一句话）
- 合规项：全部 CMake 文档条目一致（含最关键的 `LLVM_ENABLE_ASSERTIONS=ON` 与 `CMAKE_BUILD_TYPE=Release` 的组合是官方明确支持的）。
- 偏差项：①host 用 gcc-11 头/库而运行期选 gcc-12 → 建议统一；②`LLVM_INSTALL_UTILS=OFF`；③未用 lld / 未设 PARALLEL_LINK_JOBS；④`LLVM_TARGETS_TO_BUILD=X86`。均不影响 clang 正确性。
- 与本次 "报错位置错位" 无关：那已由 valgrind + 源码定位为 Sema/Parser use-after-free。
