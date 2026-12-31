# FTLC 0.5.9 × Boost 1.88.0 测试例战线（HP，2026-12-31 08:xx CST）— 首批数字

## 1. 取料
- tar：`http://archives.boost.io/release/1.88.0/source/boost_1_88_0.tar.bz2` HTTP 200，**143,894,119 B**，sha256 `46d9d2c06637b219270877c9e16155cbd015b6dc84349af064c088e9b5b12f7b`。
- 解开 `/tmp/t1204/boost/boost_1_88_0`：`libs/` **157** 个库；`libs/*/test/*.cpp` 共 **13,249** 个。
- 命令：`ftlc -std=c++23 -O0 -I<root> -c <t.cpp> -o /tmp/b1.o`（FTLC_NOCACHE=1） vs `g++ 16.2.0 -std=c++23 -O0 -I<root> -c ...`（-isystem libstdc++ 16.2.0）。

## 2. 首批（type_traits，全量 215 个 test .cpp，含 compile_fail/）
| 组 | 数 | 说明 |
|---|---|---|
| ftlc 通过 / gcc 通过 | 188 | 一致 |
| ftlc 拒 / gcc 过 | 3 | **真候选**（见 §3） |
| ftlc 过 / gcc 拒 | 17 | **全部是 `compile_fail/*.cpp`**（Boost 设计为「必须编译失败」的负例；ftlc 没拒 = accepts-invalid 类，按 Boost 语义也是 ftlc 不严格） |
| 两边都拒 | 7 | 多数是 compile_fail 负例两边都拒（正常） |

## 3. 命中（已提 issue）
| issue | 复现 | 现象 |
|---|---|---|
| **#1891** https://godbolt.org/z/YGfnYsqzT | `sfinae_sizeof.cpp`（14 行） | `ok_tag<sizeof(T)>` 对 `int[]` 的 SFINAE 变硬错 `invalid application of 'sizeof' to incomplete type 'int[]'`；Boost `is_complete.hpp:48` / `has_new_operator.hpp:139` 以此写法；g++16.2/clang22 rc=0 |
| **#1892** https://godbolt.org/z/o4sa8fKsG | `sfinae_noexcept.cpp`（9 行） | `noexcept(declval<T&>() = declval<T>())` 在 `enable_if_` 内对 deleted move-assign 变硬错 `expression is not assignable`；Boost `is_nothrow_move_assignable.hpp:51`；g++/clang rc=0 |

- 两条都带 godbolt 短链（实测 200）+ Dedup 节 + comment（8238878670 / 8238879854）。
- 第 3 个 ftlc 拒/gcc 过的 `has_operator_new_test.cpp`（`has_new_operator.hpp:139` `expression is not an integer constant`）已查：与 #1891 同类 SFINAE 问题域，待 0.5.10 复核再定是否单提。

## 4. 17 条 compile_fail 的说明（已定位根因）
- Boost 的 `test/compile_fail/*_fail.cpp` 是「应该编译失败」的负例。ftlc **接受了 17 个**（gcc 按 design 拒绝）。实测每个都只打印一条警告：`warning: static assertion not checked: FTLC cannot evaluate 'BOOST_STATIC_ASSERT_MSG' [-Wstatic-assert-unchecked]`，rc=0。
- 最小复现（7 行 sa7.cpp，无 Boost）：`static_assert(is_complete<T>::value, ...)` 中的 `is_complete<T>::value = sizeof(T) > 0` 对不完结类型求值失败 → ftlc 跳过整个断言（rc=0，仅警告）；g++16.2/clang22 rc=1。
- 归到已存在的 **#410**（"Some errors in a `static_assert` condition are ignored, so a false `static_assert` can pass"）：已在 #410 贴评论 8238987459 + godbolt https://godbolt.org/z/4fnTnx56E；不另开新 issue。

## 5. 进度 / 下一轮
- 已跑：type_traits（215/215）。
- 进行中（后台 job-4）：mp11（234）、mpl（94）、variant2（65）、optional（73）→ 合计 466 个 test .cpp。
- 之后：outcome、hana、fusion 等；每 2 小时回执数字。
