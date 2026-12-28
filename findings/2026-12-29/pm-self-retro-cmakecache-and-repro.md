# 我的复现 + 诚实复盘（PM 06:00 第 3 点）

## 1. 我自己重做的三项（不是引 PM 的）

### 1.1 CMakeCache 全列（clang-23.1.7 构建树，2026-12-29 06:2x 现读）
| 键 | 值 | 评价 |
|---|---|---|
| CMAKE_BUILD_TYPE | Release | 官方 GetStarted 推荐 Release 用于测试；OK，但 Release 下 assertions 必须另开 |
| CMAKE_C_COMPILER / CMAKE_CXX_COMPILER | clang-17.0.6（install 树）/usr/bin? → /mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang(++) | **偏差**：官方 CMake 文档假定 host 编译器是系统 gcc/g++ 或同版 clang，此值 = 上一代 clang-17.0.6，属于「交叉代数」，会把 17 的前端语义带进 23 的 bootstrap 初始态 |
| CMAKE_CXX_FLAGS | `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -Wno-unused-command-line-argument` | **偏差**：官方要求 host libstdc++ 版本与运行期一致（用 -L/-rpath 或 LLVM_LOCAL_RPATH 绑定），此处硬塞 gcc-11 头，而 clang 驱动自身默认探 gcc-12 头 → 头/库两套 |
| CMAKE_EXE_LINKER_FLAGS | `-L/usr/lib/gcc/x86_64-linux-gnu/11` | 同上：链接 gcc-11 库 |
| CMAKE_INSTALL_PREFIX | /mnt/sda1/gccdev/clangdev/install/clang-23.1.7 | OK（非默认 prefix，属自定义安装） |
| LLVM_ENABLE_ASSERTIONS | ON | OK（Release 下官方默认 OFF，必须显式 ON） |
| LLVM_ENABLE_PROJECTS | `clang` | **偏差**：未含 lld/clang-tools-extra/libcxx 等；`LLVM_ENABLE_RUNTIMES` 为空 → **没有自闭环运行库**，吃系统 libstdc++（nick 今日要改的核心） |
| LLVM_ENABLE_RUNTIMES | （空） | 同上：应 libcxx;libcxxabi;libunwind |
| CLANG_DEFAULT_CXX_STDLIB | （空） | 应 libc++（若自闭环） |
| LLVM_BUILD_TESTS | OFF | **偏差**：unit test 不被 check-all 带（见另一份 check-all 报告）；官方 DeveloperPolicy「unit and regression」 |
| LLVM_INCLUDE_TESTS / CLANG_INCLUDE_TESTS | ON / ON | OK |
| LLVM_TARGETS_TO_BUILD | X86 | OK（最小化） |
| BUILD_SHARED_LIBS | OFF | 官方默认 OFF；OK |
| LLVM_USE_LINKER | 未设（用默认 ld） | OK；官方建议 lld 提速但非必需 |
| LLVM_PARALLEL_LINK_JOBS | 空（未限） | **偏差**：14G 内存下应设 1（或 LLVM_USE_LINKER=lld）防 OOM |
| LLVM_ENABLE_LLD | OFF | 未用 lld |
| LLVM_LOCAL_RPATH | 空 | 官方给「linker 找不到 host libstdc++」用的，此处没用而是硬塞 -isystem/-L |
| LLVM_ENABLE_EH / RTTI | OFF / OFF | 官方默认；OK |
| LLVM_ENABLE_ZLIB / ZSTD / LIBXML2 | ON/ON/ON | 需系统库；OK |
| LLVM_ENABLE_TERMINFO | (未列) | — |
| CMAKE_C_COMPILER_LAUNCHER / CXX | 无 | — |
| CLANG_ENABLE_STATIC_ANALYZER | ON | 默认；OK |
| LLVM_OPTIMIZED_TABLEGEN | OFF | 可选 |

### 1.2 9 组环境对照（我亲手跑，clang-23.1.7 × v4_probe.cpp，每组 3 次，取第一行 error: 位置）
| 组 | 条件 | 三次输出（iostream 行:列） |
|---|---|---|
| G1 | env -i PATH=/usr/bin:/bin HOME=/tmp | 20:69 / 20:42 / 18:18 |
| G2 | normal env | 21:15 / 18:2 / 17:53 |
| G3 | bwrap --unshare-all --die-with-parent | 20:28 / 17:33 / 17:52 |
| G4 | LC_ALL=C LANG=C | 18:7 / 17:54 / 17:65 |
| G5 | 上面 + CC_INC= 空串 | 20:47 / 18:4 / 17:28 |
| G6 | LD_LIBRARY_PATH=…/gcc16.2 install/lib64 | 20:63 / 20:27 / 17:60 |
| G7 | LD_LIBRARY_PATH=…/clang-17.0.6/build/lib | 17:20 / 21:5 / 20:63 |
| G8 | --gcc-toolchain=…/gcc16.2 install | 20:9 / 21:23 / 20:54（路径变成 c++/16.2.0） |
| G9 | --gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/11 | 18:54 / 18:3 / 17:50（路径变成 c++/11） |
→ 9 组 × 3 次 = 27 次全部随机错位（每次行:列都不同），**与 bwrap / LC_ALL / CC_INC / LD_LIBRARY_PATH / gcc-toolchain / gcc-install-dir 全部无关**（G8/G9 只换了报错路径里的版本号，现象不变）。原始输出存 `clang-loc-evidence/pm-9env-repro-20261229.txt`。

### 1.3 valgrind UAF（我亲手跑）
`valgrind --num-callers=12 clang-23 -std=c++20 -fsyntax-only v4_probe.cpp`（rc=1，valgrind 跑完 clang 自身报错退出）
- `Invalid read of size 8` 11 次，`ERROR SUMMARY: 9353 errors from 59 contexts`
- 首次：`at Sema::GetNameFromUnqualifiedId(UnqualifiedId const&)`，`by Parser::DestroyTemplateIds()`（与 PM 一致：释放发生在 ParseLambdaExpressionAfterIntroducer→ParseStatementOrDeclaration→Parser::DestroyTemplateIds，读取在后续 Sema）。
原始输出存 `clang-loc-evidence/pm-valgrind-repro-20261229.txt`。

## 2. 诚实复盘：为什么这些 CMakeCache 问题我之前没读出来？

**我当时读的是「能不能编、编出来对不对」而不是「逐条对官方清单」**——这是方法错误，不是信息不足：
1. **没把 CMakeCache 当检查对象**：我 12-22/23 编 23.1.7 时，目标只是「把 clang-23.1.7 编出来跑 lambda 矩阵」，于是我关注的是 编译成功/Build config +assertions。CMakeCache 的每一行我都「使用」了，但没「对照」。
2. **host 编译器代差被我当成「能跑就行」**：CMAKE_CXX_COMPILER=clang-17.0.6 这个值我见到（当时是复用 clang-17 的 install 树做 host），但没意识到官方文档要求 host 编译器是系统 gcc 或同版 clang、且 host libstdc++ 的版本要和运行期一致。
3. **`-isystem /usr/include/c++/11` 是我为了「绕过 gcc-12 没 g++-12」的临时补丁**（12-11 clang20 构建时 g++-12 缺 g++-12 引发的 -Wgcc-install-dir-libstdcxx 告警，我用加 -isystem 的临时法压掉），补丁进了构建后我没回头核对「这是官方推荐做法吗」——official 做法是 LLVM_LOCAL_RPATH 或装 g++-12，而不是硬塞 -isystem。
4. **LLVM_ENABLE_RUNTIMES 为空、LLVM_BUILD_TESTS=OFF**：我当时按「最小构建」省时间/省空间，这两个是「优化目标」不是「官方默认布局」，我当时知道 OFF 但没把它写成偏差记录。
5. **根因**：没有一份「官方清单 → 实际值 → 是否合规」的对照表。我此前所有构建都是「功能性验证」（能编、能跑、套件绿），缺「合规性验证」（逐条对官方 GettingStarted/CMake 文档）。

**从这次起怎么自己按官方清单逐条核对（不是等人挑）**：
- 构建前先抄官方文档的「必选/可选选项表」（GettingStarted「Options you can use to configure the build」+ CMake.html 的 LLVM_ENABLE_* 全表）落成 checklist；
- 每条 checklist 填「我们的值 / 官方原文 / 合规否 / 偏差原因」；
- 偏差必须写「这是临时补丁还是设计选择」，并在下一次构建前复查是否还成立；
- 构建后读 CMakeCache.txt 逐键 diff 上一次与 checklist，而不是只看「Build config」一行；
- 本文档（pm-self-retro-cmakecache-and-repro.md）就是这份 checklist 的第一版。
