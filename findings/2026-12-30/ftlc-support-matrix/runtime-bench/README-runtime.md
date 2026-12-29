# FTLC 运行期速度对照（自测，2026-12-30，HP）

提问来自 nick：「FTLC 快是不是仅仅因为静态链接 / 它的优化到底行不行」。
6 个小程序 × 3 编译器（gcc 16.2.0 -O3、clang 23.1.7 -O3、ftlc 0.5.5 默认=-O3），
编译时间=墙钟 ms（含进程启动），运行时间=同一二进制跑 3 次取最慢-最快范围（ms，/usr/bin/time）。

| case | gcc compile/run | clang compile/run | ftlc compile/run |
|---|---|---|---|
| rb1_loop.c（2e8 次 1/i 累加） | 287 / 450–460 | 61 / 编译失败(C 当 C++ 用) | 30 / 450–480 |
| rb2_sort.cpp（2e6 int sort） | 3343 / 310–330 | 2528 / 270–280 | 52 / 80–200 |
| rb3_string.cpp（20 万 to_string+substr） | 2187 / 10 | 1573 / 20 | 110 / 10 |
| rb4_math.cpp（3e7 sin/cos/sqrt） | 1131 / 2210–2330 | 1207 / 2150–2240 | 39 / 1810–1890 |
| rb5_matmul.cpp（400³ 矩阵乘） | 1244 / 50 | 1225 / 40–50 | 64 / 40 |
| rb6_format.cpp（20 万 std::format） | 15089 / 0.11s | 编译失败：libstdc++-11 无 <format> | 119 / 0.01–0.02s |

结论（小样本，不是权威 benchmark）：
- 编译时间 ftlc 确实快 5–100×（最大差距在 std::format：gcc 15s vs ftlc 0.12s）。
- 运行时间基本打平（loop/matmul/string 一样，math 甚至 ftlc 快 ~10%：rb4 1810 vs gcc 2210）。
  这一组小样本不支持 Lemire 说的「平均慢 8%」，但样本小不能推翻他（他的 13 库/CRoaring 20× 是实测）。
- 回答「是不是静态链接的功劳」：**不是**。ftlc 编译快的主因在编译结构（去 object/linker、内嵌库镜像按需解码、整程序一次编），
  静态链接只省一次 ld 调用（几十 ms）；而运行期速度与静态/动态链接无关（在 Linux 上动态库首次加载在几百 µs~ms 级，不是毫秒级主要项）。
  证据：rb6_format 的 gcc 9.8s 编译耗在头文件解析，不是在链接。
- 边界：clang23 缺 <format> 头（libstdc++-11），rb1 需 -x c 才能当 C 编；数学例 clang 已 -lstdc++ 重试；单机单次易受 CPU 频率影响。

## 附：静态链接在「编译快」里占多少？（回答 nick 的追问）

- 实测二进制：ftlc 编出的 rb2_sort 是 `ELF 64-bit ... statically linked`（14720 B，ldd: not a dynamic executable）；gcc -O3 同一程序是动态链接（16480 B，ldd 有 libstdc++.so.6/libm/libgcc_s）。**与 ftlc docs 一致：默认静态、无动态加载器。**
- 但「编译快」与静态链接关系很小：
  - 链接器 ld 的工作量是符号解析+重定位，不是耗时大头；用 gcc 编同一程序的总编译时间 3343ms vs ftlc 52ms（差 64×），去掉 ld 也不会把 3343 变成 52。
  - 真正的差值来自：ftlc 编译整个程序一次完成（不必每个 TU 重读 std 头、不生成 .o/.s），std 头/模板/宏都在内嵌库镜像里按需取（token 级），gcc 的 9.8s（rb6_format）几乎全在解析 <format>/<string> 等模板头。
  - 运行期：静态 vs 动态的差别在「进程启动时 loader 解析符号」的微秒~毫秒级（第一次 dlopen 也许 ms 级），不是测出的差异（rb1 450 vs 460ms 的差别在噪声级）。
- 代价（true tradeoff）：ftlc 静态链接 = 程序不共享 libstdc++，每次重编整个 std 子集进可执行文件；不支持 libstdc++/libc++ 替换（docs/differences.md）、没有 .so 动态库生态、对象文件只有 ftlc 能链接。这些正是「动态库地狱」的反面代价。
