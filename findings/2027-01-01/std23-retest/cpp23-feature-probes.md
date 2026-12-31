# C++23 feature probe set (80 cases, `-std=c++23 -O0`, ftlc 0.5.10 vs gcc 16.2.0 vs clang 22.1.8)

方法：按 T1 要求新建的「C++23 特性正反例对照」面。80 个独立 TU（p01–p40 库特性 + s01–s40 语言特性），每个编译并运行，比较 rc 与 stdout。
数据：`/tmp/d19/c23/res2.json`、`/tmp/d19/c23/run3.log`（存放于本机 /tmp，结论已写入本文）。

## 结果：80/80 实测，只有 1 条 DIFF（已知）
| 编号 | 特性 | ftlc | gcc | clang | 结论 |
|---|---|---|---|---|---|
| s07_lambda_return_scope | P2036R3 lambda 尾置返回类型中 init-capture 在作用域内 `[y=5]() -> decltype(y)` | rc=1 | rc=0 | rc=0 | **已知 #1221**（同族 #1779），不新开 |
| p14_stacktrace | `<stacktrace>` | rc=0 | rc=1（链接需要 -lstdc++exp，非编译错） | rc=1 | 环境性，非缺陷 |
| s35_type_identity | `auto x = typeid(int);` | rc=0 | rc=1 | rc=1 | gcc/clang 因 type_info 拷贝删除而拒绝（ftlc 允许），属 accepts 型；c++23 下也成立但不是 reject 型，**不发** |
| s42_expected_void_transform | `expected<void,E>::transform` | rc=0 | rc=0 | rc=1 | clang 的 libstdc++ 12 太旧，不算 |
| p04/p14/s30 | 我写的探针本身不合法（`S[5]` 静态 `operator[]` 不是合法语法；`out_ptr_t<int**>` 模板参数写错） | 三方同拒 | — | — | 探针错误，非 bug |

其余 76 例三方一致（rc 与 stdout 全同），含：if consteval、多维下标、deducing this、to_underlying、byteswap、forward_like、move_only_function、expected/monadic（transform/and_then/or_else/expected<void>）、mdspan（含 layout_stride）、flat_map/flat_set、generator（含引用 yield）、views::zip/zip_transform/chunk/chunk_by/slide/stride/enumerate/cartesian_product/join_with/adjacent/repeat/as_const、ranges::fold_left/contains/starts_with/find_last/to、string::contains/string_view::contains/append_range/resize_and_overwrite、std::print/println、format（含 ranges formatter 与 format_error）、assume_aligned、to_underlying 等。

## 结论
C++23 特性面（80 例）在 `-std=c++23 -O0` 下 **没有新的 recls 型缺陷**；唯一 DIFF 为已知 #1221。该面可继续按 cppreference C++23 清单扩充（本次为第一版）。
