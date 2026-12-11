<!-- doc-class: historical -->
# 编译器基础设施状态盘点表（修正版，2026-12-11）

> **纠正**：上一版 `compiler-infra-budget-2026-12-11.md` 只查了 sda1、漏了 sda2，据此把磁盘当瓶颈——错的。本表覆盖两个分区，且引用已有的 `findings/compiler-testsuite-coverage.md`（52KB，逐版本 testsuite 结果盘点）。
> 所有路径/大小/证据均为本机实测命令输出。

## 0. 两分区实测

```
/dev/sda1  237G 134G  92G  /mnt/sda1   ← GCC + sda1 侧 clang
/dev/sda2  326G  30G 280G  /mnt/sda2   ← clang 主力（含 clang-22 完整构建）
/dev/sda3  377G 328G  30G  /mnt/sda3   ← 资料库，别写
8 核 / 14G 内存（13G 可用）
```

## 1. Clang 逐版本状态表（sda1 + sda2 全覆盖）

`源码` 列：路径实测；`构建` 列：build 目录大小实测；`lit证据`：`.lit_test_times.txt` 或汇总日志；`结果`：来自 `compiler-testsuite-coverage.md` 与对应 findings。

| 版本 | 源码路径 | 来源 | build 目录(大小) | lit证据 | 汇总数字 Total/Passed/Failed | findings 证据 | 缺口判定 |
|---|---|---|---|---|---|---|---|
| 13.0.1（自构建 assert） | sda1 `clangdev/src/llvm-toolchain-13_13.0.1` | 源码 | sda1 `build/clang-13.0.1-asserts` 5.4G | 无 lit_times(结果在 findings) | 28349/27189/0（含 Clang-Unit 14175） | `clang-13-asserts-check.md` | ✅ 有基线（非X86/zlib 为明确边界） |
| 13.0.1（系统包） | — | 系统 | `build/clang-13.0.1` 469M | 无 | 14174/12973/0（MinSizeRel,assert OFF） | `clang-13-check-clang.md` | ✅ 有基线 |
| 14.0.6 | sda1 `src/llvm-project-14.0.6.src` | 源码 | sda1 `build/clang-14.0.6` 5.7G | 无 | 29883/—/0 | `clang-14-15-16-check-clang.md` | ✅ 有基线 |
| 15.0.7 | sda1 `src/llvm-project-15.0.7.src` | 源码 | sda1 `build/clang-15.0.7` 4.3G | 无 | 31079/—/0 | 同上 | ✅ |
| 16.0.6 | sda1 `src/llvm-project-16.0.6.src` | 源码 | sda1 `build/clang-16.0.6` 6.3G | 无 | 33262/—/0 | 同上 | ✅ |
| 17.0.6 | sda1 `src/llvm-project-17.0.6.src` | 源码 | sda1 `build/clang-17.0.6` 6.8G + sda2 `build/clang-17.0.6-rwdi` 15G | 无 | 31018/31018/0（加 GCC16 lib64 后） | `compiler-inventory.md` | ✅ |
| **20.1.8** | **sda2 `src/llvm-20.1.8.src`+`clang-20.1.8.src`** | 源码(部分) | sda2 `build/clang-20.1.8-lit` **361M**（只够 lit，非完整） | **.lit_test_times.txt 2250 行** | 子集：Preprocessor 340/336/0、五目录 1892/1798/60 | `clang-20-21-23-check-clang.md` | ⚠️ **真缺口**：完整构建+全量汇总日志 |
| **21.1.8** | **sda2 `src/llvm-21.1.8.src`+`clang-21.1.8.src`** | 源码(部分) | sda2 `build/clang-21.1.8-lit` **355M** | **.lit_test_times.txt 2289 行** | 子集：354/348/0、1935/1891/8 | 同上 | ⚠️ **真缺口** |
| **22.1.8** | sda2 `src/llvm-project-llvmorg-22.1.8` 2.4G | **源码完整** | sda2 `build/clang-22.1.8` **5.9G** | `sda2/clangdev/clang22-lit.log` | **49760/44504/54**（discovered；Skipped6/Unsupported5171/XFAIL25） | `clang22-check-clang-verdict.md` | ✅ **已完成**（54 失败已逐条归类，全环境性） |
| 23.1.7（源码构建 assert） | sda1 `src/llvm-project-23.1.7.src` | 源码 | sda1 `build/clang-23.1.7` 3.4G | 无 | 24946/18558/548（548 逐条取证无上游缺陷） | `findings/clang-23*` 系列 | ✅ 有基线 |
| 20/21/22/23 官方二进制 | sda1 `install/*-bin` 各 11-12G | **官方二进制** | — | — | 未单独跑（同版本源码构建版可互证） | — | 部分缺口（若要求每份二进制自跑） |

**关键纠正给主持人**：clang-22.1.8 的源码/完整构建/49760 测试/汇总日志**全部已在 sda2**，且 54 个 Failed 我已于 2026-12-08 逐条归类完毕（`clang22-check-clang-verdict.md`：唯一根因 gcc-12 装了 C 没装 g++-12 → `-Wgcc-install-dir-libstdcxx` 告警污染 -Werror 和 -NOT 断言；三重验证告警行数 1→0、失败可被两种 flag 消掉、NOT 断言被污染；判据可复用）。**这不是"待做的最有价值的东西"，是已完成的。**

## 2. GCC 逐版本状态

| 版本 | 源码/build | 来源 | testsuite 结果 | 证据 | 判定 |
|---|---|---|---|---|---|
| 16.2.0 | sda1 `gcc-16.2.0` + `build` 5.2G | 源码 | **三套件完整收口**：gcc 224167/89、g++ 268159/1、libstdc++ 19575/0，语义回归 0 | `gcc-16.2.0-final-verdict.md` | ✅ |
| 15.3.0 | sda1 `gccs-build/15.3.0` 9G(含多版) | 源码 | gcc 209377/86、g++ 243589/1、libstdc++ 20153/4 | `gcc-15.3.0-dejagnu.md` | ✅ |
| 14.4.0 | sda1 `gccs-build/14.4.0` | 源码 | gcc 197990/91、g++ 259420、libstdc++ 19562（均已收口归类） | `gcc-14.4.0-*.md` | ✅ |
| 11.4.0 | 系统 `/usr/bin/g++-11` | 系统包 | 未跑全量 | — | 低优先级 |

GCC 的 `make bootstrap` 默认就是 three-stage 自举（stage1 CC=系统编译器 → stage2/stage3 自举，校验 stage2==stage3），上述源码构建版本都经历此过程；`config.log`/build 日志可查。

## 3. 修正后的真实缺口与优先级

**已完成（有完整 testsuite 基线，共 10 个编译器实体）**：clang 13×2/14/15/16/17/22/23 + gcc 14.4/15.3/16.2。

**真缺口（就 2 个）**：
1. **clang-20.1.8**：源码已在 sda2（完整 llvm+clang 源码），但 build 只有 361M（部分），只有子集 lit 结果无全量汇总日志 → 需完整构建 + `ninja check-clang` + 存 `clang20-lit.log`。
2. **clang-21.1.8**：同上。

**低优先级**：系统 g++-11（非自构建，跑它 testsuite 不解决 bootstrap 验证）；官方二进制那几份（同版本源码构建版已互证）。

**资源**：sda2 280G 可用，clang-22 完整构建 5.9G，两个版本串行约 12G + testsuite 临时，磁盘完全够；时间每版冷构建 ~4h + check-clang ~15min（clang-22 实测 Testing Time 900s），**比之前估的 9.6h 乐观得多**——那 9.6h 是官方二进制 lit 未优化配置的外推。

## 4. 今天要做的（按主持人修正版第 2 步）

1. clang-20.1.8：在 sda2 用已有源码完整 cmake+ninja 构建（build 目录应到 ~6G），跑 `ninja check-clang`，输出存 `/mnt/sda2/clangdev/clang20-lit.log`，报 Total/Passed/Failed/Unsupported/XFAIL 并按三类分类。
2. clang-21.1.8：同法，串行。
3. 结果写入 `compiler-testsuite-coverage.md` 对应行 + study 交付加 `testsuite_status` 列。

## Not Done（诚实）

- 本表是盘点，clang-20/21 的完整构建+全量 testsuite 尚未开始（等主持人/操作员确认后动手，按"先给计划"的要求）。
- 14/15/16/17/23 的"汇总日志"文件未在 build 目录找到（只有 findings 文档记录数字）——若主持人要求"每个版本留一个像 clang22-lit.log 那样的原始日志文件"，这些版本需要补存日志（但测试本身已跑过，不是重跑）。
