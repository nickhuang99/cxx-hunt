# FTLC 0.5.5 实测报告（nick 2026-12-30 邮件指示）

## 0. 身份（GitHub API 现查）
- repo rysana-os/ftlc（Rysana, Inc.），created 2026-12-25T16:00:50Z，pushed 2026-12-29T14:02:16Z，398 files / 2.2MB，src 344 个（x64 codegen 432KB、driver/main 215KB），MIT（+Apache LLVM 例程），13 releases，最新 0.5.5。
- 二进制 ftlc-x64-linux 29,341,088 B，sha256 `2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7`（下载后实测一致，官方 checksums.txt 同值）。装的路径 /mnt/sda2/clangdev/ftlc/bin/ftlc。**静态链接、无动态库（ldd: not a dynamic executable）**，不依赖 gcc/clang 运行库。
- 长话：它**不是**超光速营销的空壳：真源码、自举（build.md：stage1→stage2=发布二进制 sha 匹配→stage3 cmp）。无「超光速」官方字眼，官方只说「默认优化、多核、直出机器码」。

## 1. 安装 / 下载实测
- 官网 curl -fsSL https://ftlc.sh | bash：脚本 4298B 通读安全（仅 latest.txt→checksums→二进制+sha256 校验→$HOME/.ftlc/bin）。
- 下载卡点实测：rysana.com 取 latest.txt 200（0.5.5），但 releases 路径 302 到 github.com，本机 github.com 直连**超时**（curl 20s/30s timeout，IPv6 也 timeout）；最终走 GitHub API asset 接口分块下载（Range 4MB 块 ×7 并发串行，~3-4 min 完成），sha256 校验通过。

## 2. 编译速度实测（本机 HP，gcc 14.4.0 bootstrap、clang 23.1.7 stage1）
| 用例 | ftlc | gcc 14.4.0 | clang 23.1.7 |
|---|---|---|---|
| hello.c -O2 | **0.010s** (rss 13MB) | 0.160s (rss 29MB) | 0.093s (rss 85MB) |
| 3 行 loop.c -O2 | 0.01s | 0.11s | 0.13s |
| cpp_probe.cpp（vector+sort+iostream）-std=c++23 -O2 | **0.147s** | **2.900s** | 2.147s |
| io_probe.cpp（#include <iostream>） | 0.03s | 2.3s (g++) | 1.4s (clang++) |
| gen_big.c 3003 行 -O2 | **0.39s** (rss 42MB) | 3.54s (rss 124MB) | 3.48s (rss 104MB) |
| gen_big.cpp 810 行 400 个模板类 -O2 | **0.10s** (rss 25MB) | 1.80s (rss 118MB) | 2.37s (rss 134MB) |
| bench_big.c 排序 300k -O2 | 0.09s | 0.15s | 0.15s |
| bench_big2.cpp sort 200k double -O2 | 0.04s | 1.23s | 1.42s |
→ **编译速度 10–30x（C++ 大头）/ 3-10x（C）**，内存占用 1/3。原因大概率：无系统头文件解析（自有 library，每个头只读一次）、单命令全源一起编译、无 LLVM/GCC 的 AST 多层流水线、默认多核（-j 默认每核一个）。

## 3. 生成代码运行速度（-O3）
| 用例 | ftlc | gcc | clang |
|---|---|---|---|
| perf1.c（20×2M 整数循环）| 0.03s | 0.03s | 0.03s |
| perf2.cpp（30×500k double）| 0.03s | 0.03s | 0.03s |
| loop.c | 0.03s | 0.05s | 0.02s |
→ 运行速度与 GCC/Clang 同级（同量级，非优势）。

## 4. 语法支持度（nick 预判「模板/新 feature 可能过不去」——实测相反）
ftlc 0.5.5 全部 rc=0 且**运行输出与 gcc/clang 一致**的 20 个 C++23 探针（-std=c++23 -O2）：
- 基础/模板：模板类+成员模板、模板模板参数、类模板参数推导 CTAD（std::pair{1,2}）、concept `requires` 表达式、requires 子句偏序重载（h10：`T::v>5` vs `<=5` 正确选 10）、`if consteval`、`constexpr std::array+static_assert`、`std::bit::popcount`。
- 现代库：`<format>` (h1)、`<print>` (h2)、`<expected>` (h3)、`<ranges>` views filter/transform (m2/h4)、`std::ranges::sort` (h4/h11)、`<concepts>`+`<type_traits>` 约束模板 (h5)、结构化绑定+类模板推导 lambda 泛型 `[]<class T>(T)` (h6)、coroutine (h7/h10)、`std::variant/std::optional/std::map/unordered_map/set/array/tuple` (m4)、`std::function` (m3)、`<memory>` shared_ptr/weak_ptr (h13)、异常抛出捕获含自定义类型 (h14)、`std::regex` ECMAScript (lim2)、deducing this (`this S&& self` / `this const S& self`) (m1)、`std::thread`+`std::atomic`（lim4）、socket (lim1)、dlopen 返回 null（lim3，符合其 differences.md 文档）。
- 与 GCC/Clang 的**故意差异**（其 docs/differences.md 已知并写明）：rand() 是 PCG（`-fstrict-std` 才给 glibc 序列，实测 rand_probe：默认不同，`-fstrict-std` 与 glibc 一致）→ 我第一个 bench 的排序和不同就是这个原因，非 bug；<sys/socket.h> 等只提供一部分；`-fno-exceptions/-fno-rtti` 无效果；无 shared lib；无预编译 .o/.a/.so 链接（全部源码一起编）；sizeof(std::string)=24 等。

## 5. 「为什么快」初步分析（待深读源码）
1. 没有「外部头文件系统」——它自带的 std/glibc/linux 头是内嵌的（每个头只读一次，读在 <iostream> 的 0.03s vs gcc 2.3s 上差 ~70 倍），所以没有 2-3 秒的 libstdc++ 预处理/解析开销。
2. 全源一次编译（unity-like）无链接器、无外部 as/ld，直接 mmap 写机器码（无 ELF section header、静态）。
3. 自研前端+后端（源码 344 文件、432KB x64 codegen、215KB driver），无 LLVM 的 IR 多轮 Pass。
4. 默认多核 -j（每核一个线程）；`--cache` 增量。
5. 它用自己编译自己（纯 bootstrap 自举），`-O3` 是默认优化级别。

## 6. 结论（写给 nick）
- 「超光速」名副其实**在编译速度上**（C++ 10-30x、C 3-10x，内存 1/3、静态无依赖），
- **运行速度与 GCC/Clang 同级**（-O3 三个基准持平）；
- 语法支持**超出预期**——C++23 模板/概念/ranges/format/print/expected/coroutine/deducing this 都能过且输出一致，nick 的预判（模板新特性过不去）**实测被推翻**；其差异是「文档化的刻意不同」，不是缺陷；
- 风险/局限：仓库仅 5 天、129 fork，MIT；无预编译库链接、无共享库、无 OpenMP/覆盖率/ASan（只支持 UBSan）；rand()/unordered 等刻意不同需 `-fstrict-std`；系统头仅部分自带（socket 有但 sys/socket.h 等在其自带头里）。
- 值得借鉴：**自带完整标准库头（内嵌）减少头文件解析**、**全源一次编译+代码内嵌的运行时**、**纯 bootstrap 自举**（与 nick 十二-29 bootstrap 命令同思路）、**默认多核与缓存**。

---
（数据全部 2026-12-30 01:5x–02:1x 在 HP 本机实跑：ftlc 0.5.5、gcc 14.4.0（bootstrap）、clang 23.1.7（stage1）。命令与输出见同目录 bench 脚本与文件。）
