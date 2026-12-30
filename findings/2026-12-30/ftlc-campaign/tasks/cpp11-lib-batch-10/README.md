# cpp11-lib-batch-10 · C++11 types (20 条) 三方实测

**结果**：20/20 **支持**。gcc 16.2.0 / clang 23.1.7 / ftlc 0.5.5 三方 `-std=c++11 -O0` 编译 rc=0、运行 rc=0、stdout 逐字节一致（12 位 md5 相同），**无 DIFF**，无 issue-draft。

## 清单与结果

| # | slug | feature | paper / 规范 | md5 |
|---|---|---|---|---|
| 01 | 01-fixed-width-integer-types | Fixed width integer types | C++11 `<cstdint>` §18.4.1 | a094aff66d37 |
| 02 | 02-max_align_t | max_align_t | C++11 `<cstddef>` §18.2 | 0c26c57eb9e5 |
| 03 | 03-nullptr_t | nullptr_t | N2431 | 93f3652a3089 |
| 04 | 04-type_index | type_index | N3077 | 7038084f21c4 |
| 05 | 05-is_void | is_void | C++11 `<type_traits>` §20.9 | f4d1c9661cba |
| 06 | 06-is_null_pointer | is_null_pointer | 同上 | 1e251b92a239 |
| 07 | 07-is_array | is_array | 同上 | ca09460052bc |
| 08 | 08-is_pointer | is_pointer | 同上 | 2a2f4e34309b |
| 09 | 09-is_enum | is_enum | 同上 | 9355d6b2c4af |
| 10 | 10-is_union | is_union | 同上 | 7c05df636037 |
| 11 | 11-is_class | is_class | 同上 | 29aaccec75c3 |
| 12 | 12-is_function | is_function | 同上 | f35e2ac32db9 |
| 13 | 13-is_reference | is_reference | 同上 | 8d543adaecbf |
| 14 | 14-is_object | is_object | 同上 | d88f29e8337c |
| 15 | 15-is_scalar | is_scalar | 同上 | 6916fdcbc330 |
| 16 | 16-is_compound | is_compound | 同上 | e98ae8cfbbd8 |
| 17 | 17-is_integral | is_integral | 同上 | 51f20490f455 |
| 18 | 18-is_floating_point | is_floating_point | 同上 | 74d068e4e480 |
| 19 | 19-is_fundamental | is_fundamental | 同上 | 66f7d6c55ee2 |
| 20 | 20-is_arithmetic | is_arithmetic | 同上 | adda6f539b1d |

`batch-result.tsv` 20 行 9 列（无表头）：`feature_id  feature  paper  gcc_cc  clang_cc  ftlc_cc  run_same  verdict  note`。

## 每个 feature 目录

`case.cpp`（穿透性用例：cppreference Definition + Possible implementation 全覆盖的正/反两面
`static_assert`，加运行期 printf 矩阵）、`cmd.txt`（三方完整命令行 + 实际 rc）、
`result.txt`（三方 cc/run/stdout/md5 + 编译 stderr 首行）、`verdict.md`（判定 + 依据 + 环境）。

## 文档依据（本地镜像，不访问官网）

- cppreference：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/{integer,max_align_t,nullptr_t,type_index,is_*}.html`
- ISO 草案：`/mnt/sda3/diabloforum/cxx-2026-12-02/`
- 逐 feature 的「为什么引入」写在各自 `verdict.md` 头两行。

## 三方对照口径

```
ftlc    : FTLC_NOCACHE=1 /mnt/sda2/clangdev/ftlc/bin/ftlc -std=c++11 -O0 case.cpp -o out
gcc16   : LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/install/bin/g++ -std=c++11 -O0 case.cpp -o out
clang23 : LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23 \
          -std=c++11 -O0 -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 \
          case.cpp -o out -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm
```

沙盒：`mktemp -d /tmp/ftlc-worker-XXXXXX`（HOME/TMPDIR 都在沙盒内）；所有中间产物只落沙盒，仓库内只有交付文件。
`run_batch.py` 是批量复跑脚本（`python3 run_batch.py [slug…]`）。

## 附加探针（非交付目录，结论仅记录在此）

在沙盒内另跑了 8 个探针复核边界语义，三方一致（输出逐字节同）：

- abominable function type `int() const`：`is_function=1 is_object=0 is_scalar=0 is_compound=1`（gcc/clang/ftlc 同）
- 匿名 struct 成员 `decltype(Anon::x)`：`is_class=1`；`enum class SE : long long`：`is_enum=1`
- `is_null_pointer<std::nullptr_t&&>=0`；`is_void<const volatile void>=1`；`is_void<void>=1` 但 `is_void<void*>=0`
- lambda 闭包：`is_class=1 is_object=1 is_function=0 is_scalar=0`（C++11 lambda → 匿名类类型）
- `std::type_index`：`typeid(a) const a == typeid(a)` 相等、`hash_code` 相等、`operator<` 反对称、可拷贝赋值
- `std::max_align_t`：`alignof=16`、`std::alignment_of` 一致、`alignof(Big alignas(32))=32`
- `bool b(nullptr)` 是 direct-initialization 合法、`bool c = nullptr` 三方都拒（符合标准：nullptr_t→bool 只走直接初始化）
- `static_assert(is_void<int>)` 三方都编译失败（static_assert 是被检查的，不是被忽略的）

## 未做的事

- 无 DIFF，因此没有 min/ 最小复现、没有 GitHub 查重、没有 issue-draft.md。
- 未逐条查 FTM 宏：这 20 条类型/特征中 C++11 规范没有绑定的 `__cpp_lib_*` 特性宏；与本批次无关。
