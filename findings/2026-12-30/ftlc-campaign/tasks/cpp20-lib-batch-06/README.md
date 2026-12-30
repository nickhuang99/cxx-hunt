# cpp20-lib-batch-06 — FTLC C++20 `<atomic>` C++20-since 成员实测（20 成员）

- 清单：`cpp20-lib-batch-06.features.txt`（cppreference since-cxx20 成员表，过滤已测）；
  20 条 → 20 个 feature 子目录，一一对应（编号 01–20，顺序同 features.txt）。
- 标准口径：`-std=c++20 -O0` 三方 —— ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`)、
  gcc 16.2.0 (`/mnt/sda1/gccdev/install/bin/g++`，`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`)、
  clang 23.1.7 (`-nostdinc++ -isystem .../16.2.0 + x86_64-pc-linux-gnu + backward -L.../lib64 -lstdc++ -latomic`)。
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（本 run：`/tmp/ftlc-worker-FBysxn`），HOME/TMPDIR 在沙盒内；所有中间文件仅放沙盒；
  未写任何源码树/共享目录。
- 脚本：`run3c20.sh <case.cpp> <sandbox>`（单例三方矩阵）、`gen-results.sh <sandbox>`（重跑全部 20 目录生成 result.txt）。
- 每目录：`case.cpp`（穿透性正例）、`cmd.txt`、`result.txt`（三方矩阵 + 输出 md5）、`verdict.md`（判定 + 规范/ISO/cppreference 引用 + 依据）、
  另带 `probe_*.cpp`（边界/反例探针）；DIFF 目录另加 `repro_min.cpp` + `dedup-search.txt` + `issue-draft.md`。
- 汇总：`batch-result.tsv`（20 行 9 列，无表头）：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`。

## 结果概览（20 = 18 支持 + 2 DIFF + 0 拒绝 + 0 ftlc-unsupported）

| verdict | count | dirs |
|---|---|---|
| 支持 | 18 | 02–18, 20（wait/notify 全套 + atomic_flag test/wait/notify free&member + atomic::wait） |
| DIFF | 2 | 01-atomic_ref（新 issue 候选：atomic_ref 接受非 trivially-copyable / 引用类型）、19-atomic_ctor（已知家族 #410/#888/#925/#1223，不新开） |
| 拒绝 / ftlc-unsupported / not_run | 0 | — |

## 两条 DIFF

1. **01-atomic_ref** — 正例 `case.cpp` 三方同输出 md5 d3f021effb264a42b610e2de53f7acd8；但
   `std::atomic_ref<NC>`（用户提供 ctor，非 trivially copyable，违反 [atomics.ref.generic.general]/2）与
   `std::atomic_ref<int&>` 被 ftlc 接受 (cc=0) 而 gcc/clang cc=1（libstdc++ static_assert）。
   最小复现 `repro_min.cpp` / `probe_neg_atomic_ref_ref.cpp`；查重 13 query（`dedup-search.txt`）0 命中 → `issue-draft.md`
   （与已报 #1244 std::atomic<T> 非 trivial 同族但 atomic_ref 路径未覆盖；HP 复核后再提）。
2. **19-atomic_ctor** — 正例三方同输出 md5 b4e7219ed73e231446cd4e298edbdff0（value-init 0、constexpr atomic{}、
   atomic_flag 默认 clear、非 copyable）。`repro_min.cpp`: `constexpr std::atomic<int> ai{}; static_assert(ai.load()==0);`
   C++20 load 非 constexpr → gcc/clang cc=1，ftlc cc=0 仅 warning `-Wstatic-assert-unchecked` 跳过断言 →
   已知家族 #410/#888/#925/#1223，batch-04 17-p0883r2 已报同条，**不新开 issue**。

## 非 DIFF 的 note（记录不计票）

- **volatile 重载（02, 15, 16）**：ftlc 接受 `atomic_wait(volatile atomic<T>*, ...)` / `vf.notify_one()` / `vf.notify_all()`
  （均逐字符合 [atomics.syn] / [atomics.flag] 的 volatile 签名）；gcc 16.2.0 / clang 23.1.7 cc=1 因其 libstdc++ 16.2.0 头
  未实现 volatile 重载（`bits/atomic_base.h` 注释 "TODO add const volatile overload"）→ 属 host 头缺口，非 ftlc bug。
- **3 参 atomic_wait**（02 `probe_neg_wait_3args.cpp`）：三方 cc=1 同拒（标准只有 2 参 atomic_wait + 3 参 atomic_wait_explicit）。
- **FTM**：`__cpp_lib_atomic_ref=201806L`、`__cpp_lib_atomic_wait=201907L`、`__cpp_lib_atomic_flag_test=201907L`、
  `__cpp_lib_atomic_value_initialization=201911L`、`__cpp_lib_atomic_lock_free_type_aliases=201907L`、`__cpp_lib_atomic_float=201711L` 三方一致；
  ftlc 额外定义 `__cpp_lib_atomic_shared_ptr=201711L`（gcc/clang 未定义）——FTM 宏差异属 known #701，不重报。
- **clang 头口径**：按简报用 GCC 16.2.0 libstdc++ 头（SANDBOX.md §4 的 `/usr/include/c++/11` 缺 C++20 atomic wait/atomic_ref，
  会假失败）；`-latomic` 必需。

## 环境
- ftlc 0.5.5 (x64-linux), source HEAD 04df8fc49ed8; gcc (GCC) 16.2.0; clang 23.1.7 (0b4c75388d8bbbc1780f31e5dc4a746937c59a6e);
  `uname -sr`: Linux 5.15.0-185-generic; run date 2026-12-30.
