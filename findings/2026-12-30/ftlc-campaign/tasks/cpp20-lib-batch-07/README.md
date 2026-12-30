# cpp20-lib-batch-07 — FTLC C++20 `<thread>` 成员三方实测（19 features）

- 三方：ftlc 0.5.5 (`FTLC_NOCACHE=1`) / gcc 16.2.0 / clang 23.1.7（clang 用 GCC 16.2.0 libstdc++ 头：
  `-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu -isystem .../backward`）
- 标准：`-std=c++20 -O0`（三方统一）；`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`，本 run 用 `/tmp/ftlc-worker-6crnbK`（全部中间文件只在此；不落工作树）
- 汇总：`batch-result.tsv`（19 行 9 列，无表头）：`feature_id feature paper gcc_cc clang_cc ftlc_cc run_same verdict note`
- 每 feature 目录：`case.cpp`（穿透性正例：典型用法 + 边界）、`neg_case.cpp`（反例：非法用法，三方都应拒）、
  `result.txt`（矩阵 + 输出 + 反例结果）、`cmd.txt`（完整复现命令）、`verdict.md`（判定 + 依据）
- 无 DIFF：19 条全部 `支持`(18) / `拒绝`(1，10-never_stop_token 是 C++26 特性，-std=c++20 下三方一致拒绝)

## 结果概览

| verdict | count | slugs |
|---|---|---|
| 支持 | 18 | 01 02 03 04 05 06 07 08 09 11 12 13 14 15 16 17 18 19 |
| 拒绝 | 1 | 10 (std::never_stop_token = C++26，-std=c++20 三方一致拒绝) |
| DIFF | 0 | — |

## FTM（三方一致，无 #701 差异）

`__cpp_lib_jthread=201911L` / `__cpp_lib_semaphore=201907L` / `__cpp_lib_latch=201907L` /
`__cpp_lib_barrier=201907L` — ftlc / gcc / clang 完全相同；`__cpp_lib_never_stop_token`
三方都未定义（C++26）。

## 备注（方法）

- clang 23.1.7 用 GCC 16 libstdc++ 头；用 `/usr/include/c++/11` 会因缺头假阴性。
- 反例 `neg_case.cpp` 每家都实测（rc=1，附首条 error），证明正例不是「空过」。
- 一次 run 中曾出现两次「假 DIFF」：`09-binary_semaphore` 与 `06-latch` 最初把两次
  `try_acquire()` / `arrive_and_wait()` 写在同一个 `printf` 实参里 → 实参求值顺序未指定，
  gcc 与 clang 输出不同。改为先求值存变量再打印后三方一致 —— 非编译器缺陷。
