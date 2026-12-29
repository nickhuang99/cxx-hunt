# 动态链接的运行期代价实测（回答 nick：静态编译省掉的 LD linking 时间占多少）

方法：execbench.c 用 fork+exec+waitpid 跑 200 次取平均（CLOCK_MONOTONIC，ms/exec），
比较 gcc -O3 动态 / gcc -O3 -static / ftlc 默认（静态）编出的同一个程序；每个数跑 3 轮取中位。

## 1. 纯启动开销（空程序）
| 程序 | 大小 | ms/exec（3 轮中位） |
| empty_gcc_dyn    | 15,960 B | 2.468 |
| empty_gcc_static | 1,101,584 B | 0.790 |
| empty_ftlc       | 960 B | 0.412 |
| tiny_gcc_dyn     | 15,960 B | 1.200 |
| tiny_gcc_static  | 900,344 B | 0.762 |
| tiny_ftlc        | 1,920 B | 0.423 |

→ 动态链接运行期代价 = **约 1.6 ms/次**（empty dyn 2.47 vs static 0.79）；ftlc 比 gcc static 还小 ~0.35 ms（它的程序 960B 更小，无 gcc 的 crt 序言）。
LD_DEBUG=statistics 实测 ld.so 启动：total startup time in dynamic loader = 117,692–374,042 cycles（≈0.04–0.13 ms@3GHz）——这是 loader 自己的会计数；execbench 里的 1.6ms 还含内核 mmap 动态库/页表、没有一次性的预加载。

## 2. 有计算量的程序（动态链接那 1.6ms 被淹没）
| 程序（work.cpp 1e6 sort） | 3 轮 usr-time |
| gcc dyn    | 0.10–0.11 s |
| gcc static | 0.10 s |
| ftlc       | 0.01–0.02 s ← 注意：ftlc 更快（sort 的代码生成/std::sort 实现不同） |

| sortbig.cpp（5e6 sort） | 3 轮 |
| gcc dyn    | 0.65 s |
| gcc static | 0.65 s |
| ftlc -O3   | 0.22–0.27 s |
| ftlc -O0   | 0.47 s |

| mm.c（300³ matmul, C 语言） | 3 轮 |
| gcc dyn / gcc static / ftlc -O3 | 都是 0.01 s |

→ **结论**：
1) 用户问「运行期快是不是静态编译造成的」：**不是**。动态链接确有 ~1.6 ms 的一次性启动开销（长程序里可忽略），但 ftlc 的运行期差异（sortbig 0.65→0.22s = 3×）远大于 1.6ms，且 C 的 matmul 三家打平——说明差异来自 ftlc 生成代码/它自带的 std::sort 实现，不是静态链接。
同样：gcc dyn vs gcc static 在所有有计算量的程序上打平（0.65 vs 0.65），证明静态链接只救 1.6ms 启动。
2) 小程序的「启动时间」场景（CLI 工具/大量短命进程）静态链接有帮助：1.6ms→0（gcc static 0.79、ftlc 0.41）。
3) 注意 gcc -static 会把程序从 16KB 变 1.1MB/1.5MB（静态 libstdc++/glibc 进去），ftlc 版本小得多（14KB）——它自己的 libc 很小。

边界：单机单次测量，CPU 频率未锁；execbench 的 fork+exec 含 fork 成本（常量），三列同方法可比。
