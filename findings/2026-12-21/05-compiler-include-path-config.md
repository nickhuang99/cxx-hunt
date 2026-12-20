<!-- doc-class: normative -->
# 编译器 include path 配置基本功：GCC vs Clang 的查找机制与 build/install 锁死点

实测日期：2026-12-20（HP，nick-HP）｜全部命令在本机现跑，原始输出摘录在 `findings/compiler-include-path/raw-output.txt`
起因：inout_ptr 例（study/2026-12-21/04）v1 把「clang 报 `no member named inout_ptr`」写成测试结论，被操作员指出那是**标准库配置问题**——由此自查「编译器 include path 配置」基本功。

## 一、命令清单（打印一个编译器绑定了哪些目录）

对 GCC 与 Clang 通用：
```bash
g++ -v                                           # COLLECT_GCC + Configured with(prefix/sysroot 决定项)
g++ -print-search-dirs                           # install: 目录 = 内置 relocatable 根
g++ -print-sysroot                               # 空 = 未用 sysroot
g++ -dumpmachine                                 # target triple
g++ -v -E -x c++ /dev/null 2>&1 | sed -n '/#include <\.\.\.> search/,/End of search list/p'   # 真实 include 搜索序
g++ -print-prog-name=cc1plus                     # 后端在安装树的哪个位置
```
Clang 侧同形（`clang++ -v -E -x c++ /dev/null ...`），另加两个它独有的探测开关：
`--gcc-install-dir=<gcc-libexec目录>` 与 `--gcc-toolchain=<gcc 安装前缀>`。

## 二、GCC 的机制（实测）
1. GCC **内建**头目录按自己的**安装位置**推导（relocatable），与 `-std` 无关：
   - gcc16.2（/mnt/sda1/gccdev/install）：`-E -v` 的 c++ 搜索目录是 `.../install/bin/../lib/gcc/x86_64-pc-linux-gnu/16.2.0/../../../../include/c++/16.2.0`（解析后 = `/mnt/sda1/gccdev/install/include/c++/16.2.0`）。
   - gcc14.4（/mnt/sda1/gccdev/gccs-install/14.4.0）：`.../include/c++/14.4.0`。
   - 系统 g++-11：`/usr/include/c++/11`。g++-12：`/usr/include/c++/12`。
2. **-std 不选目录**：同一 g++16 下 `-std=c++17/-std=c++20/-std=c++23` 的 `-E -v` include 搜索列表 md5 **完全相同**（`72577836aa2874605f2d69f668d6c9c6` 两次同值），c++ 目录恒为 `include/c++/16.2.0`。
   - `-std` 影响的是**头文件内容**：libstdc++ 的 `memory` 里 `#if __cplusplus > 202002L  # include <bits/out_ptr.h>  #endif`，GCC16 的 `__cplusplus` 在 `-std=c++17/20/23` 分别是 `201703L/202002L/202302L`。所以 gcc16 `-std=c++23` rc=0、`-std=c++20` rc=1（`'inout_ptr' is not a member of 'std'`）是**同一份头里的条件编译**，不是路径切换。
   - 这是 v1 口径的另一半真相：GCC 能过，靠的是它自带的新 libstdc++（头里有 out_ptr.h 且在 c++23 下展开）+ 自己的 `-std` 门槛；clang 借系统 libstdc++ 就看不到。
3. 目录的**安装期决定项**：`configure --prefix=...` 决定安装树形状；`--with-gxx-include-dir=...` 可覆写 c++ 头目录，`--with-sysroot=...` 可加系统根；本机三套自构建 gcc 的 `Configured with` 都只给了 `--prefix`（无 --with-gxx-include-dir / --with-sysroot）。GCC 以**二进制所在路径**为锚（`bin/../lib/gcc/<triple>/<ver>/`），所以整棵树搬走后 include 路径跟着走——实测 gcc16.2 `Configured with` 写着的旧 prefix `/home/nick/workspace/gcc16demo/install` 早已不存在，它仍正确用 `/mnt/sda1/gccdev/install/include/c++/16.2.0`。
4. 本机 libstdc++ 头目录按版本存在性（`ls <c++dir>/bits/out_ptr.h`）：`/usr/include/c++/11` no、`/usr/include/c++/12` no、gcc14.4 yes、gcc15.3 yes、gcc16.2 yes。→ GCC 11/12 的 libstdc++ 没有 C++23 inout_ptr。

## 三、Clang 的机制（实测）
1. Clang **不自带 C++ 标准库**（`--version` 只报 target；没有内建 libstdc++ 目录）。它**探测系统里的 GCC 安装**来找 libstdc++ 头：
   - 本机 clang-17.0.6 默认（无 flag）`-E -v` 的搜索列表第一条：
     `/usr/lib/gcc/x86_64-linux-gnu/12/../../../../include/c++/12`（即 **GCC-12 的 libstdc++-12**，不是 11；clang 17 没有 /etc/clang 配置文件 `/etc/clang*` 不存在）。
   - 实际编译时它按这个目录找头：`clang++ -H -std=c++23 -fsyntax-only` 的 `. /usr/lib/gcc/.../12/../../../../include/c++/12/vector`。→ 它借的是 **libstdc++-12**（无 out_ptr.h），所以 `-std=c++23` 下 `std::inout_ptr` 报 `no member named 'inout_ptr'`。
   - v1 我显式传了 `-isystem /usr/include/c++/11`（当时想对齐 GCC11），把 clang 指到了更老的 11；不论 11 还是 12，结论一样：**系统 libstdc++（11/12）都没有 C++23 的 inout_ptr**，这是库版本配置问题。
2. 加 `--gcc-toolchain=/mnt/sda1/gccdev/gccs-install/14.4.0` 后，同一 clang-17 `-E -v` 第一条变为 `.../14.4.0/lib/gcc/x86_64-pc-linux-gnu/14.4.0/../../../../include/c++/14.4.0`（libstdc++-14，out_ptr.h 存在）→ inout_ptr rc=0。
3. `--gcc-install-dir=/mnt/sda1/gccdev/gccs-install/14.4.0/lib/gcc/x86_64-pc-linux-gnu/14.4.0` 同样有效（直接指到 gcc 内部 libexec 目录），clang-17 rc=0。clang `--help` 自述：`--gcc-toolchain=<value> Specify a directory where Clang can find 'include' and 'lib{,32,64}/gcc{,-cross}/$triple/$version'. Clang will use the GCC installation with the largest version`。
4. 差异一句话：**GCC 的 include 目录是内建 + 按自身安装位置算；Clang 没有内建 C++ 库，靠探测 GCC 安装（默认找系统 /usr/lib/gcc/<triple>/<ver>，可用 --gcc-toolchain/--gcc-install-dir 改指）**。

## 四、操作员论断核验：「编译 ≠ 配置锁死，install 才锁死」——实测部分支持、一处需修正
实测了 build 树里的 `xg++` 与 install 后的 `g++`（均同一 configure --prefix）：

| 对象 | `-E -v` 的 include 搜索（首几条） |
|---|---|
| gcc 16.2 **build 树** `build/gcc/xg++ -B build/gcc/` | `/mnt/sda1/gccdev/build/gcc/include`、`.../build/gcc/include-fixed/...`（**没有** c++ 头目录），编译 `#include <cstdio>` 直接 `fatal error: cstdio: No such file or directory` |
| gcc 16.2 **install 树** `install/bin/g++` | `.../install/include/c++/16.2.0`（三行：c++、c++/x86_64-pc-linux-gnu、c++/backward）+ `.../lib/gcc/.../16.2.0/include` 等 |
| gcc 15.3 build 树 `gccs-build/15.3.0/gcc/xg++ -B ...` | `.../gccs-build/15.3.0/gcc/include` 等，同样没有 `/gccs-install/15.3.0/include/c++/15.3.0` |
| gcc 15.3 install 树 `gccs-install/15.3.0/bin/g++` | `.../gccs-install/15.3.0/lib/gcc/x86_64-pc-linux-gnu/15.3.0/../../../../include/c++/15.3.0` 等 |

- **支持的半边**：build 树里的 g++ **不**自动指向 `include/c++/<ver>`（libstdc++ 头要在构建中单独装/或以 -I 指到 `x86_64-pc-linux-gnu/libstdc++-v3/include`；实测 15.3 的 build 树加该 `-I` 后仍缺 gcc 的 `new` 等，fatal error），所以 build 树里配置是「未定稿」；**install 之后** install 树才把 `include/c++/<ver>` 放到位（install 步骤里 libstdc++-v3 把头装进 prefix/include/c++/<ver>），g++ 的二进制位置锚定把相对路径算对。`-print-search-dirs` 的 `install:` 行二者也不同（build 树 `.../build/gcc/../lib/gcc/x86_64-pc-linux-gnu/16.2.0/`；install 树 `.../install/bin/../lib/gcc/...`）。
- **需修正的一点**：不必把「锁死」理解为「configure 时写死绝对路径」。实测 **gcc 安装树是 relocatable 的**：prefix 在 configure 写成 `/home/nick/workspace/gcc16demo/install`（已不存在），整树搬到 `/mnt/sda1/gccdev/install` 后 g++ 的 include 搜索自动指向新位置（用的是二进制自身路径而非 configure 里的字符串）。真正「锁死」的是 **install 后才存在的目录布局**（`include/c++/<ver>`、`libexec/gcc/<triple>/<ver>/cc1plus`），以及 `--with-gxx-include-dir`/`--with-sysroot` 这类如果给了才会覆盖默认布局的 configure 选项。
- Clang 侧同类：clang 的 resource-dir 也是按自身二进制位置算（`/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/lib/clang/17`）；而它探测的 GCC 安装目录在默认无 /etc/clang 配置时由内建探测规则找系统 `/usr/lib/gcc/x86_64-linux-gnu/12`（取版本最大的），与 clang 自身 install prefix 无关——所以换/搬 clang 不改它借用的 libstdc++ 版本，必须显式 `--gcc-toolchain` 或安装配置。

## 五、结论（3 件）
1. 命令清单见 §一。
2. GCC vs Clang：GCC 自带 libstdc++ 头目录、按自身安装位置算（relocatable）、`-std` 只改 `__cplusplus` 条件编译不改路径；Clang 不自带 C++ 库，靠探测 GCC 安装找头（本机默认探到 `/usr/lib/gcc/x86_64-linux-gnu/12` = libstdc++-12，无 out_ptr.h），可用 `--gcc-toolchain=`/`--gcc-install-dir=` 改指。
3. build vs install：build 树的 xg++ 不指向 `include/c++/<ver>`（头未装），install 后才有该目录并被 g++ 的「二进制位置锚定」解析到——**install 才成完整配置**；但 GCC 安装树是 relocatable 的，不是 configure 字符串锁死路径，`--with-gxx-include-dir`/`--with-sysroot` 才会改默认布局。

## 六、教训（与 04 报告 v2 一致）
- 比两编译器 rc 前，先确认两边标准库基线（`-E -v` 里第一条 `include/c++/<ver>`）；「A 失败」先自问是编译器不支持还是库版本低/配置没指。
- 矩阵 TSV 带 flags+stdlib_baseline 列，每格可复算。
