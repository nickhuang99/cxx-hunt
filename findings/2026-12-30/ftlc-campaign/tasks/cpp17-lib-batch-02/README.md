# cpp17-lib-batch-02 — C++17 库特性 14 条三方实测（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7，-std=c++17 -O0）

## 清单
本批按 `cpp17-lib-batch-02.features.txt`（14 条，brief 指定本批 14 条）执行。
注：`matrix/cpp17-lib-raw.tsv` 行 15-28 按字面读是 `std::as_const`(第15行) 起，但 `std::as_const` 同时落在 `cpp17-lib-batch-01.features.txt` 第14行；本批以 `cpp17-lib-batch-02.features.txt` 的 14 条为准（与 batch-01 无重叠，恰好覆盖 raw 第16-29行）。该重叠是切分脚本的 off-by-one，已在 verdict 汇总中记录，未擅自改动清单。

## 环境
- ftlc 0.5.5 (x64-linux)，`FTLC_NOCACHE=1`；源码 HEAD 04df8fc（SANDBOX.md 记录）
- gcc (GCC) 16.2.0（`LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`）
- clang 23.1.7（`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 ... -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`）
- uname -sr: Linux 5.15.0-185-generic
- 沙盒：`mktemp -d /tmp/ftlc-lib02-XXXXXX`（HOME/TMPDIR 也设进去；中间文件不入库）

## 结果
14/14 全部 **支持**：三方 case.cpp 编译 rc=0、运行输出逐字节一致（md5 相同）；14/14 neg1.cpp 负例三方一律 cc=1 拒绝。**无 DIFF**，故无 issue-draft。

FTM 探测（`-dM -E`）与已知 #701 的对照：
- 三方相同：`__cpp_lib_clamp/not_fn/apply/sample/is_swappable/memory_resource/transparent_operators/atomic_is_always_lock_free/parallel_algorithm/execution` = 201603L/201902L/201510L。
- ftlc 值更高（非缺陷）：`__cpp_lib_chrono` ftlc=201907L vs gcc=clang=201611L。
- 仅 ftlc 未定义（均属已知 #701 类「功能可用但宏缺失」）：`__cpp_lib_boyer_moore_searcher`、`__cpp_lib_math_special_functions`、`__cpp_lib_addressof_constexpr`、`__cpp_lib_array_constexpr`、`__cpp_lib_raw_memory_algorithms`；对应功能用例三方编译运行一致，按约束不重报（已核对 GitHub issue #701 标题：「43 feature-test macros are not defined and 15 have an older value, although the features work」）。

## 用例注意（非 ftlc 差异，记录供后人）
- `std::not_fn`：C++17 要求 constexpr，但 libstdc++ 11 与 16 用 `_GLIBCXX20_CONSTEXPR` 只在 C++20+ 开启，constexpr 探针会让 gcc/clang/ftlc 三方一起失败 → 改为运行期探针。
- `std::array::at` 在 libstdc++ 11 非 constexpr？实测 gcc/clang/ftlc 的 constexpr `at` 都可用（at_test static_assert 三方通过），仅初版用例期望值算错（113 vs 68），已修正。
- `boyer_moore_searcher::operator()(first,last)` 为 2 参数（searcher 自带 pattern），`std::search(first,last,searcher)` 才是 3 参数形式。
- `std::pmr::memory_resource::allocate(bytes, align)` 默认 align = max_align_t，1 参合法；负例改为 0 参调用。

## 目录
每个 slug 目录：`case.cpp`（穿透性正例）、`neg1.cpp`（负例）、`cmd.txt`（复现命令）、`result.txt`（三方矩阵+输出）、`verdict.md`（四态判定+依据+FTM）。`run3x.sh` 为三方闸门脚本。`batch-result.tsv` 为 14 行 9 列无表头汇总。
