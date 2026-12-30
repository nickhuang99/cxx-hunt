# cpp23-lib-batch-03 — FTLC C++23 库特性实测（21 条）

批次清单：`../cpp23-lib-batch-03.features.txt`（21 条，源自 cppreference compiler_support/23.html library 表）。
标准：`-std=c++23 -O0` 三方（ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7），ftlc 必带 `FTLC_NOCACHE=1`。

## 布局
- `<feature-slug>/{case.cpp,cmd.txt,result.txt,verdict.md}` —— 每条 feature 的最小穿透性用例、复现命令、三方编译/运行结果、四态判定。
- DIFF 目录另带：`issue-draft.md`、`repro_*.cpp`、`dedup-search.txt`（GitHub 查重记录）。
  - `formatting-ranges` —— P2286R8：ftlc 接受非法 range-type 格式串 `{:?}`（应为 `?s`）与 `{:m}`（要求 pair/tuple<2>），gcc/clang 编译期拒绝。
  - `thread-id-stacktrace-format` —— P2693R1：ftlc 无法 `std::format("{}", std::stacktrace)`/`stacktrace_entry`（`incomplete type 'std::tuple_size<std::stacktrace_entry>'`），gcc/clang 编译运行正常。
  - `string-substr-rvalue` —— 主用例三方一致（支持）；补充探针 `repro_ext_*`：标准库成员函数取地址转 pointer-to-member 被 ftlc 拒绝（`cannot convert '(lambda)'`），gcc/clang 接受；见 issue-draft.md。
- `run3x.sh` —— 本批次三方对照脚本；`runall.sh` —— 全 21 条批跑。
- `repro-results.txt` —— 4 个最小复现（DIFF）的三方结果汇总。
- 沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（中间文件均在其中，本目录只放交付物）。

## 判定汇总（batch-result.tsv，9 列无表头，21 行）
列：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`
- 支持（18）：flat-set, ranges-find-last, views-stride, tuple-tuple-like, views-as-const, container-formatting,
  std-print, to-chars-from-chars-constexpr, ranges-contains, ranges-fold, views-cartesian-product,
  move-only-comparison-concepts, ranges-iterators-nonranges-algos, constexpr-bitset, string-substr-rvalue,
  views-as-rvalue, std-library-modules, std-forward-like
- DIFF（2）：formatting-ranges, thread-id-stacktrace-format（+ string-substr-rvalue 附带的成员指针 DIFF）
- ftlc-unsupported（1）：p1642r11-freestanding（ftlc 明确拒绝 `-ffreestanding`：`not an option FTLC knows`；`-nostdlib` → "every program gets FTLC's own C and C++ runtime"；hosted 部分 3 方一致）
- 拒绝（0）
- 已知 #701 类（不新报）：`__cpp_lib_flat_set`/`__cpp_lib_constexpr_bitset`/`__cpp_lib_format_ranges` UNDEF、`__cpp_lib_print` 202207L vs 202406L、`__cpp_lib_format` 201907L vs 202304L、`__cpp_lib_ranges` 201911L vs 202302L、`__cpp_lib_concepts` 202002L vs 202207L、`__cpp_lib_modules` UNDEF。

## 环境
ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic
clang23 注意：本机 clang-23 默认 gcc stdlib=12；本批加载 gcc16 头（`-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 ...`）以便 C++23 stdlib 可比。
gcc 16 链接 std::stacktrace 需 `-lstdc++exp`；clang 同上。
