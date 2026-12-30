# cpp23-lib-batch-09 — C++23 algorithm/numeric 20 条成员 · 三方实测

- 清单：`../cpp23-lib-batch-09.features.txt`（20 条，全部跑完，无 not_run）
- 口径：`-std=c++23 -O0`；ftlc 0.5.5（`FTLC_NOCACHE=1`，/mnt/sda2/clangdev/ftlc/bin/ftlc，HEAD 04df8fc）/ gcc 16.2.0（LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64）/ clang 23.1.7（配 gcc16 的 libstdc++ 头，-isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 + x86_64-pc-linux-gnu，-L .../lib64 -lstdc++）
- 沙盒：`/tmp/ftlc-worker-JZFtgT`（mktemp -d /tmp/ftlc-worker-XXXXXX；中间产物只在此）
- 复现：`./runall.sh > final.log`（每个 feature 目录 `case.cpp` + `cmd.txt` + `result.txt` + `verdict.md`）

## 结果汇总（batch-result.tsv，20 行 9 列）

**19 支持 + 1 拒绝（负例）+ 0 DIFF + 0 ftlc-unsupported。** 无新 bug、无 issue-draft。

| 页 | feature | paper | 判定 | 关键实测 |
|---|---|---|---|---|
| numeric/bit cast | std::bit_cast | P0476R2 | 支持 | constexpr static_assert 0x3f800000 / double / byte array 三方同 md5 5140b435…；sizeof 不匹配负例三方同拒 |
| algorithm/ranges/find last | std::find_last（非 ranges 名） | — | 拒绝 | C++23 本无此非 ranges 实体；三方同报不存在（负例确认） |
| algorithm/ranges/find last | ranges::find_last / find_last_if / find_last_if_not | P1223R5 | 支持 | md5 e63ab276…；空 range→empty subrange；constexpr；FTM 202207L 三方同 |
| numeric/byteswap | std::byteswap | P1272R4 | 支持 | md5 e29e1916…；8/16/32/64 有符号+无符号 + constexpr；float 负例三方同拒；FTM 202110L 同 |
| algorithm/ranges/ends with | string_view/string::ends_with | P0457R2 | 支持 | md5 1f984e93…；FTM __cpp_lib_starts_ends_with 201711L 同 |
| algorithm/ranges/ends with | ranges::ends_with | P1659R3 | 支持 | md5 595629d3…；string_view + int vector + predicate + constexpr array |
| algorithm/ranges/starts with | ranges::starts_with | P1659R3 | 支持 | md5 7d89b3ed…；空 needle/过长 needle/投影/constexpr |
| algorithm/ranges/starts with | string_view::starts_with | P0457R2 | 支持 | md5 3d16bb3f… |
| algorithm/ranges/contains | string/string_view::contains | P1679R3 | 支持 | md5 fdfad2e5…；FTM __cpp_lib_string_contains 202011L 同 |
| algorithm/ranges/contains | ranges::contains / contains_subrange | P2302R4 | 支持 | md5 6a93d379…；空 needle=1、过长 needle=0、投影、constexpr；FTM 202207L 同 |
| return_types/in value result | ranges::in_value_result | P2322R6 | 支持 | 聚合/CTAD/转换算子/trivially copyable/sizeof=8，md5 d8a26a52… |
| fold left | ranges::fold_left | P2322R6 | 支持 | md5 4aa46b95…；非交换顺序、空 range、迭代器形式、异种 init、constexpr；FTM 202207L 同 |
| fold left first | ranges::fold_left_first | P2322R6 | 支持 | md5 2e4a0c8c…；空→nullopt，单元素→元素 |
| fold left first with iter | ranges::fold_left_first_with_iter | P2322R6 | 支持 | md5 6d53c18d…；static_assert 返回类型 in_value_result<I, optional<T>> |
| fold left with iter | ranges::fold_left_with_iter | P2322R6 | 支持 | md5 81e688fb…；static_assert in_value_result，结构化绑定 |
| fold right | ranges::fold_right | P2322R6 | 支持 | md5 e3289a9d…；顺序校验 1-(2-(3-0))=2 |
| fold right last | ranges::fold_right_last | P2322R6 | 支持 | md5 5c5f9a2a… |
| return_types/out value result | ranges::out_value_result | P2322R6 | 支持 | md5 16130c48…；iota_result 别名 is_same_v 成立，iota 返回它 |
| algorithm/ranges/iota | ranges::iota | P2440R1 | 支持 | md5 d37cf69e…；全 range/子 range/空/constexpr；FTM 202202L 同 |
| algorithm/ranges/shift | ranges::shift_left / shift_right | P2440R1 | 支持 | md5 7c64ef8d…；n=0,2,5,9 + 迭代器形式；返回 subrange |

## 已知 #701 类（不新报）

- `__cpp_lib_ranges_starts_ends_with`：gcc/clang 定义 `202106L`，ftlc **UNDEF**（功能本身三方一致可用）。属 documented #701 "FTM 宏未定义" 一类，不重复报。

## 探测中记录的坑（不进 DIFF）

- **ranges::shift_left/right 的 n<0 是 UB**（cppreference 明文「If n < 0, the behavior is undefined」）：gcc/clang 拒绝并 abort（rc=134），ftlc 编译通过且跑出 rc=0 —— 属 UB，不是 DIFF，未记入 batch-result（探测日志在 final.log 之外，/tmp/b09/neg）。
- **clang23 必须配 gcc16 libstdc++ 头**（/usr/include/c++/11 缺这些 C++23 成员会假阴性）。
- **负例探测 n4 (list::shift_left)、n5 (starts_with 跨类型)、n7 (in_value_result 派生)**：三方一致（cc=0），符合 expected（concept 不强约束/标准允许派生）。
- **n6 fold_left 谓词 int(string)**：三方一致拒绝。

## 环境

ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
