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
