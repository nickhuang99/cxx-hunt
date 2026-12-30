# cpp20-lib-batch-19 — FTLC C++20 memory 三组（20 条成员/特性）三方实测

- 清单：`../cpp20-lib-batch-19.features.txt`（20 条 → 20 个 feature 子目录，编号 01–20 一一对应、同序）。
- 标准口径：`-std=c++20 -O0`，TZ=UTC，三方 —— ftlc 0.5.5 (x64-linux, source HEAD 04df8fc49ed8；`FTLC_NOCACHE=1`)、
  gcc 16.2.0 (`/mnt/sda1/gccdev/install/bin/g++`，`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`)、
  clang 23.1.7 (`-nostdinc++ -isystem .../16.2.0 + x86_64-pc-linux-gnu + backward -L.../lib64 -lstdc++`)。
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`，HOME/TMPDIR 在沙盒内；所有中间文件只在沙盒；未写源码树/共享目录。
- 脚本：`gen-results.sh <sandbox>`（重跑全部 20 目录 + 附加 cpp 探针，生成每个 `result.txt`）。
- 每目录：`case.cpp`（穿透性正例 + 边界）、`cmd.txt`、`result.txt`（三方 cc/run + md5 + 输出）、`verdict.md`（判定 + 规范引用 + 为什么引入）。
- DIFF 目录另加：`repro_min.cpp`、`dedup-search.txt`、`issue-draft.md`。
- 汇总：`batch-result.tsv`（20 行 9 列，无表头）：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`。

## 结果概览（20 = 17 支持 + 3 DIFF）

| verdict | count | dirs |
|---|---|---|
| 支持 | 17 | 02–04, 07–20（其中 07/08 的 FTM 探针走 stderr，归 known #701） |
| DIFF | 3 | 01-assume_aligned（归 known #1300）、05-unique_ptr_cmp、06-shared_ptr_cmp（新缺陷候选） |
| 拒绝 | 0 | — |
| ftlc-unsupported | 0 | — |

### 支持（17）
02-nothrow_concepts、03-shared_ptr_atomic、04-weak_ptr_atomic、07-make_unique、08-make_shared、
09-allocate_shared、10-unique_ptr_operator_ltlt、11-destroying_delete、12-align、
13-pointer_traits_to_address、14-pmr_allocate_bytes、15-pmr_deallocate_bytes、16-pmr_allocate_object、
17-pmr_new_object、18-pmr_delete_object、19-pointer_traits、20-uses_allocator。

### DIFF（3，2 类）
1. **01-assume_aligned（负向探针）→ known #1300，不重报**
   `std::assume_aligned<3>(&x)`（非 2 的幂，[ptr.align]/5 Mandates）gcc/clang cc=1（static assertion failed:
   has_single_bit），ftlc cc=0 且输出 `1`（`src/rt/prelude/memory.hpp:901` 是 `return p;` 无校验）。
   GitHub API 现查命中既有 open **#1300**「C++20: std::assume_aligned accepts a non-power-of-two N (missing
   Mandates check, [ptr.align])」（nickhuang99 2026-12-30T04:03:34Z）→ 归并，不重报；目录内附 repro_min/dedup/issue-draft 指向 #1300。
2. **05-unique_ptr_cmp / 06-shared_ptr_cmp（负向探针）→ 新缺陷候选（查重 0 命中）**
   `unique_ptr<int>` vs `unique_ptr<long>`、`shared_ptr<int>` vs `shared_ptr<long>` 的 `==`、`<`、`<=>`
   gcc/clang 全部编译失败（distinct pointer types / compare_three_way 无匹配），ftlc cc=0 并输出 `0 1 0`。
   根因：`memory.hpp:226-228`（unique_ptr）与 `683-690`（shared_ptr）的比较模板对 `T`/`U` 无约束，
   且 ftlc 接受 `int* == long*`（普通表达式也接受）。规范 [unique.ptr.special]/3,/5,/11；
   [util.smartptr.shared.cmp]/1,/3。每个目录各有 `repro_min.cpp`、`dedup-search.txt`（GitHub API 现查 + 本地 1274 条 dump 过滤）、`issue-draft.md`。

### FTM（known #701，不重报）
- `07-make_unique`：`__cpp_lib_smart_ptr_for_overwrite` gcc/clang 202002L，ftlc 未定义。
- `08-make_shared`：`__cpp_lib_shared_ptr_arrays` gcc/clang 201707L，ftlc 未定义。
- 二者 FTM 探针走 stderr（`ftm=none` / `arr_ftm=none`），stdout 只留功能输出，故三方 stdout md5 一致。
- `03-shared_ptr_atomic`：`__cpp_lib_atomic_shared_ptr` 三方均 201711L（无差异）；`01` `__cpp_lib_assume_aligned` 三方 201811L（无差异）。

### 环境
ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++) / Linux 5.15.0-185-generic / `-std=c++20 -O0` / TZ=UTC。
