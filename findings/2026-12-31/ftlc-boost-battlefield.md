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


## 6. 第二轮（09:0x）：mp11 / mpl / variant2 / optional（共 478 个 test .cpp）
| 库 | 测试数 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| mp11 | 236 | 233 | 3 | 0 | 0 |
| mpl | 102 | 99 | 3 | 0 | 0 |
| variant2 | 65 | 63 | 1 | 0 | 1 |
| optional | 75 | 42 | 8 | 4 | 21 |

- **mp11 3 个失败同根 → 新 issue #1897**：把 `Q::template fn`（类的成员别名模板）经别名模板传作 template-template 实参时，ftlc 报 `'P' does not name a type` 并注 `in instantiation of 'S<0>'`（Boost `boost/mp11/utility.hpp:142` `mp_not_fn_q`）。最小复现 t8.cpp（`Alias<Q>` 经 `S<Q0::template fn>`）；direct 写法 `S<Q::template fn>` ftlc 接受，需别名模板中介。godbolt https://godbolt.org/z/h79qeE6KK，comment 8239051367。g++16.2/clang22 rc=0。
- **optional 8 个 rejects-valid 里 4 个同根**：`using boost::addressof;` 后被 `std::addressof` 候选污染成 `call to 'addressof' is ambiguous`（`optional_ref_assign_test_defs.hpp:118/142/174` 共 7 文件用到）→ 归到已有 **#1408**（同一 using-declaration 污染族），已贴评论 8239094361 + godbolt https://godbolt.org/z/orKre5Tqv（ua1.cpp 5 行）。g++/clang rc=0。
- optional 其余 4 个 rejects-valid：`make_optional` 在 `using boost::make_optional;` 下与 `std::make_optional` 歧义（optional_test_make_optional.cpp:54）、`optional_test_noexcept_move.cpp:96/100` 的 `static_assert(!noexcept(onxC = ONxC()))` 失败（ftlc 认为 optional 的移动赋值是 noexcept=true，`noexcept(a = std::move(b))` 实测 ftlc=1 / gcc=0）；已写最小复现草案 oxc3.cpp（尚未提 issue，下一轮最小化后提）。同族 #1408。
- optional 4 个 ftlc 过 gcc 拒：全是 `optional_test_fail_*.cpp` 负例（Boost 设计为编译失败）；21 个两边都拒。
- mpl 3 个失败同一形态：`BOOST_MPL_ASSERT_RELATION(1, <, 5)` 宏展开里 `boost::mpl::assertion_failed<...>` 的 `expected ')' but found '::'`（mpl/assert.hpp:339）—— 与 #1897 同为「复杂 template-id/qualified-id 解析」区，下一轮最小化。
- variant2 1 个：`variant_alternative<0, void>` 实例化时机（variant.hpp:151，`no type named 'type'`），下一轮复核。


## 7. 第三轮（09:5x）：core / describe
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| core | 262 | 226 | 8 | 2 | 26 |
| describe | 49 | 44 | 1 | 1 | 3 |

- **core 8 个 rejects-valid**：6 个是 `std::auto_ptr` 未声明（`-std=c++23` 下 std::auto_ptr 已移除，`-DBOOST_NO_AUTO_PTR=1` 可绕，非 ftlc bug；与 VCMI 线同）；1 个 type_name_test abstract-type；1 个 **span_constructible_test.cpp → 新 issue #1899**（comment 8239234406）：`impl("x", (void(*)(std::is_copy_assignable<boost::span<int,4>>))0)` 触发 `boost/core/span.hpp:277 use of undeclared identifier 'span'`；static_assert / 三元里同一 trait rc=0；g++/clang rc=0。core 2 个 ftlc 过 gcc 拒 = `checked_delete_fail*.cpp` 负例。
- **describe 1 个 rejects-valid → 新 issue #1904**（godbolt https://godbolt.org/z/n3s3EcT47，comment 8239256987）：`mfn<X, int (int)>(&X::g)` 在类同时有成员函数 + static 重载时 ftlc 选错模板（报 `no matching function ... no conversion from 'int (X::*)()' to 'int (X::*)(int)'`）；g++16.2 / clang22 rc=0。Boost.Describe `BOOST_DESCRIBE_STRUCT` 的 overloaded 测试就是该形状（`detail/pp_utilities.hpp:88`）。最小 14 行 ov5.cpp。
- describe 1 个 accepts-invalid：`nested_enum_fail.cpp`。
- 累计已扫 7 库 946 个 test .cpp；新增 issue 共 6 条（#1891 #1892 #1897 #1898 #1899 #1904）+ 2 个已知族评论（#410 / #1408）。


## 8. #1899 补 godbolt（按 PM 注，10:0x）
- PM 核出 #1899 正文无 godbolt 短链（Boost 头在 godbolt 不可用 → 我原先省略）。已找到 **无 Boost 的 3 行等价复现**（min1899.cpp）：
  `template<class T> struct span { span& operator=(const span&) = default; }; int main() { return sizeof(std::is_copy_assignable<span<int>>); }`
  ftlc 0.5.9 rc=1（`use of undeclared identifier 'span'`，note 里 `did you mean 'std::span'?`）；g++16.2/clang22 rc=0（godbolt API 复核 code=0）。
- godbolt 短链 https://godbolt.org/z/sMW961de6（实测 200）；已 PATCH #1899 正文加入该 3 行 + 「Compiler Explorer」节 + comment 8239299955。
- 复核：全部 9 条今日 issue 正文都含 godbolt.org（#1890/#1891/#1892/#1894/#1895/#1897/#1898/#1899/#1904 = 9/9 YES）。
- 顺带找到最小触发面：`sizeof(std::is_copy_assignable<span<int>>)` 直接触发（static_assert 的 ::value 形式不触发），类名 `span` 与 std::span 同名才触发（改 spanX 不触发）；-std=c++17 同样复现。


## 9. 第四轮（10:0x）：container / hana(初跑) / preprocessor
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| container | 69 | 31 | **34** | 0 | 4 |
| preprocessor | 25 | 22 | 0 | 0 | 3 |
| hana（初跑，缺 -I test/_include → 无效，重跑中） | 747 | 197 | 27 | 0 | 523 |

- **container 34 个 rejects-valid，主根因 18 个 = 新 issue #1905**：`boost/intrusive/pointer_rebind.hpp:101/107/179` 的「variadic template-template 部分特化 + 1 参 template-template 部分特化」被 ftlc 判成 **ambiguous partial specializations of 'pointer_rebinder'**。最小复现 pr6.cpp（14 行，std::allocator<int> + pr<std::allocator<int>, int*, 0u>）：ftlc rc=1，g++16.2/clang22 rc=0（两家都选更特化的 1 参版）。godbolt https://godbolt.org/z/r7nG1Mdv7（API 复核 g162/clang2318 code=0），comment 8239342557。影响面：Boost.Container 69 个测试里 18 个挂在这（allocator_traits_test/deque_test/map_test/...）。
- 其余 container 失败：11 个 `pmr::deque_of does not name a type` 是同一 pointer_rebind 错误在宏/static_assert 语境下的连锁（被抑制的 follow-on）；1 个 `cannot deduce template arguments`（set_test）= 已知 #1369；1 个 `__declspec does not name a type`（synchronized_pool_resource_test，Windows 宏）；3 个 other。
- preprocessor 25 全一致（22 过 3 两边拒）。
- hana 747 首次跑漏 `-I libs/hana/test/_include`（Jamfile 里的 <include>_include），523 个找不到 laws/base.hpp → 已换 boost_scan2.py 重跑（job-7）。


## 10. 进度快照（10:5x）
- 已扫 8 库 1035 个有效 test .cpp（type_traits 215、mp11 236、mpl 102、variant2 65、optional 75、core 262、describe 49、container 69 里的 69 个已归因；preprocessor 25 全一致；hana 747 重跑中，需 `-I libs/hana/test/_include`）。
- 今日 boost 线新 issue 7 条（#1891 #1892 #1897 #1898 #1899 #1904 #1905）+ #410/#1408 评论；kernel 线 3 条（#1890 #1894 #1895）。
- PM 转的 4 条 bedair81 通知（#28530297497/2445/4914/3656）仅知悉，落 VERIFY-2026-12-31.md（commit 1e40c5ae）。
- hana 重跑（job-7，含 -I test/_include）与 beast（4 个）仍在跑；出数后再报。


## 11. 第五轮（11:0x）：hana 747（含 -I libs/hana/test/_include）
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| hana | 747 | 574 | **144** | 9（全 TIMEOUT） | 20 |

- ftlc 拒 gcc 过 144 的归因（按首错）：
  - 62 `no member function named 'at_impl' in 'boost::fusion::tuple<...>'`（`boost/fusion/container/vector/detail/at_impl.hpp:38`, `v.at_impl(N())`）—— fusion 容器成员查找，待复核（可能 gcc 扩展或 ftlc 查找缺陷）
  - 45 `cannot convert 'const <template parameter>' to '<dependent template>'`（`boost/hana/length.hpp:36` `Length::apply(xs)`，经 BOOST_HANA_DISPATCH_IF = std::conditional_t）—— ftlc 对 dependent template-id 的错误诊断（消息文本本身也不像 C++ 诊断），待最小化
  - 22 `no matching function for call to 'prepare_impl(tmp, std::integer_sequence<...>)'`（`boost/hana/string.hpp:97`，`std::index_sequence` 与 `std::integer_sequence` 形参不匹配）
  - 8 `use of undeclared identifier 'tuple'`（`boost/hana/tuple.hpp:134`，未用 `this->` 的注入类名查找）
  - 4 `no type named 'type' in 'boost::hana::common<...>'`、3 `static assertion failed: this must never be instantiated`
- ftlc 过 gcc 拒 9：全是 **TIMEOUT**（ftlc 45s 超时被记 rc=-98→看似 0；gcc 也有 29 个 45s 超时）→ 实为超时噪声，不计 accepts-invalid。
- hana 的 144 失败未提新 issue（多数是同一批模板查找/诊断形态；其中 length::apply 与 tuple 注入类名两类最像 ftlc 真缺陷，需再最小化；已记录）。
- 小结论：hana 是最重的一个 header-only 库（747 个 test .cpp），也是失败率最高（144/747=19% rejects-valid）的库，主因集中在 ftlc 的 dependent-template / 成员查找 / index_sequence 匹配三处。


## 12. 第六轮：beast 167（部分测试需 -I libs/beast/test 缺头）
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| beast | 167 | 85 | **39** | 1（TIMEOUT） | 42 |

- beast 39 个 rejects-valid 归因（**多为环境性，非 ftlc 缺陷**）：20 个 `'std::auto_ptr' does not name a type`（Boost 1.88 在 -std=c++23 下 auto_ptr 被移除 —— 加 `-DBOOST_NO_AUTO_PTR=1` 可过，与 VCMI 同方子）、12 个 `openssl/conf.h not found`（缺 OpenSSL 头）、6 个 `expected class body`（宏展开）、1 个 `no matching function for call to 'swap'`。**0 条新 issue**。
- beast 42 both-fail 多为缺 `boost/beast/test/*.hpp`（未加 -I libs/beast/test）。
- **boost 线累计扫 10 库 1949 个 .cpp**（含 hana 747、beast 167），新 issue 7 条（#1891 #1892 #1897 #1898 #1899 #1904 #1905）+ #410/#1408 评论。

## 13. hana 两类最小化进展（PM 令 1/2）
- **tuple.hpp:134 注入类名**：18 行等价复现 z / n1.cpp 找到触发条件 —— `template<class... X> struct tuple { tuple(){}; template<class... Y> tuple(tuple<Y...> const&){}; ... }; template<class T> struct set { tuple<T> t; set()=default; set(set&&)=default; };` 定义 `set<int> s;` 时 ftlc 报 `tuple.hpp:134 use of undeclared identifier 'tuple'`（gcc/clang rc=0）。**触发点：同名类模板作构造函数形参 + 外层类有 defaulted move ctor（三条件缺一不触发；已做 r1/r2/r3/r4/n1/q1 对照）**。该形态疑似 ftlc 在 eager/defaulted 构造函数实例化时丢了类模板名注入作用域。
- **length.hpp:36 的 `cannot convert 'const <template parameter>' to '<dependent template>'`**：直接写 `std::conditional_t<cond, impl<X>, deleted_impl>` 的 8–10 行最小例均 rc=0（ftlc 正确），只在 hana 的 `hana::ap(basic_tuple, basic_tuple)` 组合下出现；尚未最小化到 ≤10 行。
- **at_impl/fusion 62**：boost fusion vector 的 `v.at_impl(N())`（vector.hpp:238 私有/公有两模板 `typename store_at<J::value>::elem_type& at_impl(J)`）+ vector_data 继承，ftlc 报 `no member function named 'at_impl' in 'boost::fusion::vector<int,int>'`；自写 10 行近似结构（fu4–fu12）均 0/0 不复现 → 需在 boost 上下文进一步剥离，暂未找到独立最小例。
- **prepare_impl 22**：hana string.hpp:97 `prepare_impl(s, std::make_index_sequence<sizeof(S::get())-1>{})`，自写等价 s1/u1–u3/v1–v4 均 0/0 → 未最小化。
- 结论：4 类中只有 tuple 注入类名一类最小化到 18 行可独立复现；其余三类暂时只能挂 hana/fusion 上下文，按 PM 令「若成立开 issue」—— 暂未开（等 tuple 类先开 1 条）。kind: 说明 pending。


## 14. 第七轮：hana tuple 注入类名最小化成功 → 新 issue #1915
- 7 行最小复现 e1min.cpp：
  `template<class X> struct tuple { tuple() {} template<class Y> tuple(tuple<Y> const&) {} }; struct set { tuple<int> t; set() = default; }; int main() { set s; return 0; }`
  ftlc 0.5.8/0.5.9 rc=1 `use of undeclared identifier 'tuple'`（did you mean 'std::tuple'?）；g++16.2/clang22 rc=0；godbolt https://godbolt.org/z/rK88hM1Eo（API 复核 0/0，链接 200）。
- 触发三条件（缺一不触发，已逐条对照 E1/E2/E3/E4/E5/E6/D3）：
  1. 类模板的模板构造函数形参写成自身模板实参 `tuple<Y>`（注入类名）；
  2. 外层 struct `set` 有 `set() = default;` 并含 `tuple<int>` 成员（with `set(set&&)=default` 或普通成员不触发）；
  3. 真的定义 `set s;`（实例化 defaulted ctor 才触发成员模板）。
- 已提 **issue #1915**，godbolt 在正文 + comment 8240275015。影响面：Boost.Hana tuple.hpp:134/143/156，接住 8/144 个 hana rejects-valid（cnstr.move/cnstr.default 等）。
- 未完成（诚实记录）：at_impl/fusion 62、prepare_impl 22、cannot convert 45 三类仍未最小化到独立 ≤10 行（自写近似复现 ftlc 与 gcc 同结果），故暂未开 issue。PM 令 2「at_impl+prepare_impl 合并 1 条」暂不能成立（根因未锁定，不臆测）。


## 15. 第八轮（01:4xZ）：boost 第二批 8 库 + 3 条新 issue
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| smart_ptr | 288 | 58 | 160 | 1 | 69 |
| type_index | 13 | 10 | 1 | 0 | 2 |
| type_erasure | 60 | 3 | 30 | 0 | 27 |
| any | 40 | 12 | 22 | 6 | 0 |
| variant | 33 | 25 | 5 | 0 | 3 |
| tuple | 8 | 8 | 0 | 0 | 0 |
| sort | 11 | 0 | 7 | 0 | 4 |
| align | 16 | 16 | 0 | 0 | 0 |
| endian | 35 | 34 | 0 | 0 | 1 |

- smart_ptr 160 里 152 个 `std::auto_ptr`（-std=c++23 环境性，加 -DBOOST_NO_AUTO_PTR=1 可过）+ 6 windows.h + 2 auto_ptr；sort 7 个同 auto_ptr。0 新 issue。
- **type_erasure 30 个 → 新 issue #1925**（godbolt https://godbolt.org/z/c7v4Wd4GK，comment 8240696595）：宏实参里的反引号 `` ` `` 被 ftlc 报 `unterminated argument list invoking macro`。最小 3 行 `#define M(a,b) int y=0; M(1, `)` → ftlc rc=1，gcc/clang rc=0。Boost 1.88 `boost/type_erasure/tuple.hpp:571` 正是 `BOOST_PP_REPEAT(N, ..., `)`；连 <boost/type_erasure/tuple.hpp> 都失败。14 个 test 文件连锁。
- **any 6 个 accepts-invalid → 新 issue #1924**（godbolt https://godbolt.org/z/sb6MjsGcz，comment 8240662015）：模板返回类型返回引用时漏检 const —— `template<class V> V cast(const int& x) { return x; } int& r = cast<int&>(c);` ftlc rc=0，gcc/clang rc=1（int&& 同）。直接形式 `int& r = c;` ftlc 正确报错。Boost.Any 6 个 neg test（any_cast_cv_failed 等）期待编译报错却编过了。
- smart_ptr 1 个 accept（pointer_cast_dy_fail2）是 negative test 期望报错、ftlc 报了不同类型 → 不算缺陷。
- boost 线累计扫 **18 库 2540 个 .cpp**（+ smart_ptr 288/type_index 13/type_erasure 60/any 40/variant 33/tuple 8/sort 11/align 16/endian 35 = 504 → 1949+504=2453）→ 更正：2453。
- 今日 FTLC issue 累计 **13 条**：#1890 #1891 #1892 #1894 #1895 #1897 #1898 #1899 #1904 #1905 #1915 #1923 #1924 #1925 = 14 条（含 #1923 kernel `__builtin_has_attribute`）→ 14 条。


## 16. 第九轮（02:1xZ）：iterator 50 / algorithm 49 / container_hash 78 / multiprecision（中止）
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| iterator | 50 | 32 | 8 | 1 | 9 |
| algorithm | 49 | 1 | 42 | 1 | 5 |
| container_hash | 78 | 77 | 0 | 0 | 1 |
| multiprecision | — | 251 个 test .cpp，单文件编译极重（数百次模板实例化），4 线程扫描 30 分钟未完，为免占满宿主已 kill（job-1） | — | — | — |

- **iterator 1 个 accepts-invalid 候选**：`lvalue_concept_fail.cpp` — ftlc rc=0，gcc rc=1（`invalid const_cast of an rvalue`，`iterator_concepts.hpp:89`）。这是 negative test（boost concept check 用 const_cast 故意失败触发断言）；**已最小化并新开 #1963**（godbolt https://godbolt.org/z/PWo8c7PqP，comment 8241846155）：`template<class T> void f() { const_cast<int&>(int{}); } int main(){ f<int>(); }` ftlc rc=0、gcc/clang rc=1；非模板同式 ftlc 正确报错 → 根因=函数模板体内非依赖表达式实例化时未做语义检查（与 #1924 不同根：那是返回类型转换丢 const）。
- algorithm 42 个全是 `std::auto_ptr`（环境性 -std=c++23）；container_hash 全一致（77/78 通过）。
- Boost 累计扫 **21 库 2630 个 .cpp**（2453 + iterator 50 + algorithm 49 + container_hash 78）。


## 17. 第十轮（02:5xZ）：optional 75 / variant2 65 / describe 49 / preprocessor 25
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| optional | 75 | 42 | 8 | 4 | 21 |
| variant2 | 65 | 63 | 1 | 0 | 1 |
| describe | 49 | 44 | 1 | 0 | 4 |
| preprocessor | 25 | 22 | 0 | 0 | 3 |

- **describe 1 → 新 issue #1992**（godbolt https://godbolt.org/z/v4vWxdqqq，comment 8242394604）：`mfn<X,int(int)>(&X::f)` 在 X 同时有 static `int f(int)` 和非 static `int f()` 重载时，ftlc 丢掉 static 重载、只看到非 static `int f() const`（报 no matching）。only-static 或 only-non-static 都正常（rc=0）。→ Boost.Describe `overloaded_test.cpp` 失败。gcc/clang rc=0。
- **optional 4 个 accepts-invalid → 已最小化**：
  - `f<E1>(e2)`（两个不同 enum 在模板内赋值）→ **新 issue #1990**（godbolt https://godbolt.org/z/1qEnPEMKj，comment 8242354204）：非模板同式 rc=1，模板实例化路径跳过检查。gcc/clang rc=1。
  - 其余 3 个（explicit ctor 在模板 return / value_or 里、private copy ctor 在 optional 内）→ 多数为 **#421 惰性模板家族**（标准库 optional 版在 gcc 上被 static_assert 拦下，rc=1 一致；裸模板写法则 ftlc=0 / gcc/clang=1，属 #421 已跟踪），**不新开**。
- optional 8 个 rejects-valid 全是同一根因：`using boost::make_optional;` 在全局 + `std::make_optional` 存在时，ftlc 把全局 using-declaration 引入的名字和 std:: 里的同名函数并列成 ambiguous。**已确认是 #1408 同族**（#1408 已记录 Boost.Optional 7 个 test，其中 `optional_ref_assign_test_defs.hpp:118`）→ 已在 #1408 留评论 **8242403161**（含 min repro、`using lib::make_optional;` vs `using namespace` 对照、gcc/clang rc=0，并点名 optional_test_make_optional/map/flat_map 三个 test 同因），不新开。
- variant2 1 个 rejects-valid：`variant_alternative<0, void const>`（依赖别名 `variant_alternative_t<I::value,T>` 经 `mp_defer`/`mp_valid` 的 SFINAE 路径），最小化后（vx2/vx3）ftlc 与 gcc 一致 → **未成立**，不报。
- preprocessor 25 全一致（22 过 / 3 双方拒）。
- Boost 累计扫 **25 库 2894 个 .cpp**（2630 + 75 + 65 + 49 + 25 = 2844 → 更正：2630+214=2844）。
- 今日 FTLC issue 累计 **17 条**（+ #1990 #1992）。


## 18. 第十一轮（03:1xZ）：lexical_cast 26 / lockfree 18 / scope_exit 29 / uuid 59
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 两边拒 |
|---|---|---|---|---|---|
| lexical_cast | 26 | 20 | 2 | 0 | 4 |
| lockfree | 18 | 0 | 18 | 0 | 0 |
| scope_exit | 29 | 20 | 7 | 0 | 2 |
| uuid | 59 | 53 | 3 | 0 | 3 |

- **scope_exit 7 个 → 新 issue #1997**（godbolt https://godbolt.org/z/48o1jxzsT，comment 8242677497）：`declared< resolve< sizeof(aux) >::cmp1<0>::cmp2 > aux;` 单个声明 ftlc rc=0，**同一块里再来一个同名声明就报 parse error `expected ';' but found '::'`**；gcc/clang 均 rc=0。这是 Boost.ScopeExit 的 Watanabe `declared`/`resolve` 惯用法 → 两份 BOOST_SCOPE_EXIT 就挂（native.cpp:35 等 7 个 test）。
- lexical_cast 2 个 rejects-valid：`arrays_test.cpp` / `empty_input_test.cpp` 报 `boost::enable_if_c<false,...>` used type — 待查是否 #421/other，暂不新开。
- lockfree 18 个：10 个 `#error Compiler threading support is not turned on`（ftlc 未定义 `BOOST_HAS_THREADS` → ftlc 无 pthread 宏？环境/宏差异，非语言 bug）；5 个 `std::auto_ptr`（环境）；3 个 `mp_front` on empty `mp_list`（与 gcc 也会报，但 gcc=0 → 疑 #421 家族；未最小化，不报）。
- uuid 3 个全是 `std::auto_ptr`（环境性）。
- Boost 累计 **29 库 2976 .cpp**（2844 + 132）。
- 今日 FTLC issue 累计 **18 条**（+ #1997）。


## 19. 第十二轮（03:1x–03:5xZ）：format 7 / stl_interfaces 14 / qvm 135 / gil 203
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 双方拒 |
|---|---|---|---|---|---|
| format | 7 | 0 | 7 | 0 | 0 |
| stl_interfaces | 14 | 9 | 4 | 1 | 0 |
| qvm | 135 | 37 | 90 | 0 | 8 |
| gil | 203 | 49 | 30 | 0 | 124 |

- **qvm 90 个 → 新 issue #2000**（godbolt https://godbolt.org/z/heK6j4vec，comment 8242946211）：`template<class T, T> struct yes; template<class V> yes<int (*)(V&), &tr::f> check(int)` 当 `tr::f` 返回 void（类型不匹配）时，gcc/clang SFINAE 丢弃该重载 → `ref<M>::value == 0`，**ftlc 却匹配成功 value==1**（最小 10 行）。真实命中：Boost.QVM `mat_traits.hpp:43 mat_write_element_ref<M>` 用的正是这个探针，于是把「write_element 返回 void」误判为「返回引用」，`WriteElementRef=true` 分支被选中，`write_element_idx` 只给了 4 参版本，90/135 个 test 报 `no overload of 'write_element_idx' takes 3 arguments` / `no matching member template`；gcc/clang 全部编过。
- **format 7 个 → 新 issue #2001**（godbolt https://godbolt.org/z/xWTn3sEon，comment 8242952692）：`using N::format; format f = format("x");` → ftlc `cannot convert 'std::string' to 'format' in initialization`（把 `format("x")` 当成库里的 `std::format`），gcc/clang rc=0。`format f("x")` / `{...}` 都行，只有拷贝初始化这一形态挂；任何类型名 `format`（哪怕不带 include）都触发，`B b = B("x")` 不触发。属 #91「标准库在全局命名空间」家族，已在 Dedup 里写明可合并。
- stl_interfaces 4 个 reject：3 个 `expressions or statements nested deeper than 4096 levels`（bidirectional/random_access/static_vec/static_vec_noncopyable 的 iterator_interface 1092 行、sequence_container_interface 349 行）→ 已归 known **#1962**（jsoncons 4096 层限）；另 1 个 `compile_sfinae_path_mutable_iterator.cpp` ftlc 过 gcc 拒（三方 rc：ftlc=0 gcc=1 clang=1，gcc 报 incomplete type 'iterator<node>' in type_traits）—— 是 ftlc 过宽，未最小化，待查。
- gil 30 个 reject-two 类别：25 个 `call to 'semantic_at_c' is ambiguous`（color_base_algorithm.hpp:262，命中 `kth_semantic_element_reference_type` + `const` 两重载在模板实参依赖下），4 个 `a class template placeholder declares no reference`（promote_integral.hpp:172），1 个 `png.h not found`（环境）。`semantic_at_c` 歧义我复现到 15 行最小例子 gil5.cpp 但**尚未收敛到无 Boost 头**（ami1/ami2 的替身都三方一致），未提 issue，列候选。
- Boost 累计 **33 库 3336 .cpp**（2976 + 360）。今日 FTLC issue 累计 **20 条**（+ #2000 #2001）。


## 20. 第十三轮（03:3x–04:2xZ）：convert 16 / random 129 / beast 167
| 库 | 测试 | 一致过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 双方拒 |
|---|---|---|---|---|---|
| convert | 16 | 6 | 9 | 1 | 0 |
| random | 129 | 11 | 118 | 0 | 0 |
| beast | 167 | 86 | 44 | 0 | 37 |

- **convert 9 个 + 直接案例 → 新 issue #2006**（godbolt https://godbolt.org/z/G4as93K5j，comment 8243320489）：**从库类（std::string）派生的类找不到库成员**。12 行 has_begin 探针 `struct mixin : base, T` 对 `T=std::string` 得 0（gcc/clang 得 1）；直接形式 `struct D : std::string {}; auto p = &D::size;` ftlc 报 `no member named 'size' in 'D'`、gcc rc=0。对照 `struct D : B`（B 是普通类 `int f()`）三方都过 → 触发点是「继承库类」。真实命中：Boost.Convert `is_range<std::string>` 变 0 → `base.hpp:60 operator()` 选错 → 9/16 个 test 报 `invalid operands 'int' and 'boost::optional<std::string>' to binary 'operator>>'`。
- **beast 6 个 → 新 issue #2007**（godbolt https://godbolt.org/z/YGx6d5EoW，comment 8243322601）：**成员类模板里的嵌套类做类外定义** `template<class A> template<bool B> class outer<A>::sub<B>::inner { … };` → `error: expected class body`（gcc/clang rc=0）；`struct` 头同样失败，少一层模板（`outer<A>::sub::inner`）三方都过，含先前定义时三方一律 redefinition（ftlc=0 偏差）。真实命中：Boost.Beast `multi_buffer.hpp:334`。
- random 118 个：**全部 `std::auto_ptr`**（环境性，-DBOOST_NO_AUTO_PTR=1 可解，与 VCMI 那条 74/78 同源）；beast 44 个：22 auto_ptr、15 `openssl/conf.h` 缺头、6 个 #2007、1 个 static_string swap（注入头文件后单独编译却是 rc=0，未复现，不报）。
- 未收敛候选：gil `semantic_at_c` 歧义 25 个（已证 ftlc 对 `&U::begin` 基线「SFINAE 探针继承链上的库成员」两处 bug 都已分别报 #2006/#2007）。
- Boost 累计 **36 库 3648 .cpp**（3336 + 312）。今日 FTLC issue 累计 **22 条**（+ #2006 #2007）。

## 21. 第十四轮（11:5x–12:2x CST）：pfr 79 / bind 77 / icl 64 / local_function 83

- 工具同前：ftlc 0.5.9 官方 x64-linux，gcc 16.2.0（`-isystem libstdc++-16.2`），`-std=c++23 -O0`。
- 累计 Boost 40 库 3951 个 test .cpp。

| 库 | 测试 | 双方通过 | ftlc 拒 gcc 过 | ftlc 过 gcc 拒 | 双方拒 | 结论 |
|---|---|---|---|---|---|---|
| pfr | 79 | 50 | 1 | 2 | 26 | **新 issue #2008**（noexcept 说明符里的 constexpr 未被实例化）+ 1 个设计限制 |
| bind | 77 | 54 | 22 | 0 | 1 | 21/22 是 `std::auto_ptr`（-DBOOST_NO_AUTO_PTR=1 后 76/77 一致、DIFF 0） |
| icl | 64 | 0 | 36 | 0 | 28 | 36 全是 `std::auto_ptr`（同 #1831），布尔对比 0/64 来自 auto_ptr 阻断 |
| local_function | 83 | 62 | 15 | 0 | 6 | 15 个同为 `declared<resolve<sizeof(aux)>::cmp1<0>::cmp2>` 语法 → **#1997 同族** |

### pfr 结果
- `libs/pfr/test/core/compile-fail/inherited.cpp` 与 `inherited_nonempty.cpp`：这俩是 compile-fail 测试，期望报错（`boost::pfr::tuple_size<B>` where `B : A` 必须不合法）。
  - gcc 16.2：rc=1 `static assertion failed: Boost.PFR: Inherited types are not supported.`
  - ftlc 0.5.9：rc=0（没报错）
  - 根因：`boost/pfr/detail/fields_count.hpp:131` 用 `noexcept(detail::static_assert_non_inherited<Derived, Type>())` 来强迫实例化。最小化 → **#2008**：`noexcept(...)` 说明符里的 constexpr 函数体不被实例化（`template<class T> constexpr bool chk(){static_assert(sizeof(T)==0);return true;}` + `template<class T> void take(T const&) noexcept(chk<T>())` → ftlc rc=0，gcc/clang rc=1；且 `static_assert(noexcept(take(1)))` 在 ftlc 通过，gcc/clang 也通过，但非模板 static_assert 形式 ftlc 会报）。
  - godbolt https://godbolt.org/z/jfjzYW6hW，comment 8243426803。
- `huge_count.cpp`：gcc rc=0 / ftlc rc=1 `'B' is too large (FTLC objects must be smaller than 4 GiB)` —— `docs/differences.md:45` 明写的限制（"No single object of 4 GiB or more"），**非 bug**。
- 另 2 个 ftlc 过 gcc 拒本身就是 compile-fail 测试的期望报错（gcc 报错即「通过」测试）→ 不计。

### icl / bind 的 auto_ptr
- `-DBOOST_NO_AUTO_PTR=1` 后：bind 76/77 双方通过、1 双方拒、**DIFF 0**（原 22 个 DIFF 全是 auto_ptr）；从 #1831 已报（libstdc++ 16 内置库缺 `std::auto_ptr`）。
- icl 的 36 个 DIFF 全部同一原因（`boost/smart_ptr/shared_ptr.hpp:354` 引用 `std::auto_ptr`）。

### local_function 15 个 DIFF
- 全部报在 `error: expected ';' but found '::'`，行内容为 `declared< resolve< sizeof(boost_local_function_auxXargsX) >::cmp1<0>::cmp2 > boost_local_function_auxXargsX;` —— 即 **#1997** 同一根因（Boost.ScopeExit 的 declared/resolve 惯用法）。测试里 `BOOST_LOCAL_FUNCTION` 展开成 scope_exit 的这个声明。0 新 issue。

### 第十四轮补充：icl 在 `-DBOOST_NO_AUTO_PTR=1` 下的 26 个 DIFF（12:2x–12:4x CST）
- bind：重跑 77 文件 → 76 双方通过、1 双方拒、**DIFF 0**（证明 auto_ptr 之外无缺陷）。
- icl：`-DBOOST_NO_AUTO_PTR=1` 后重跑 64 文件：30 双方通过 / 13 ftlc 拒 gcc 过 / 13 ftlc 过 gcc 拒（gcc 侧为评测超时 TIMEOUT 1 个为 gcc 真失败 `fix_tickets.cpp` 'span'）、8 双方拒。
- 13 个 ftlc 拒全部同一根因：`boost/detail/is_incrementable.hpp:78` 的 `sizeof(is_incrementable_::check_(++x))` 对 `std::string` / `std::vector<int>` 报 `no 'operator++' for ...`。
- 最小化 6 行：
  ```cpp
  #include <string>
  struct any { template <class T> any(T const&); };
  int operator++(any const&);
  int main(){ std::string s; return sizeof(++s); }
  ```
  ftlc 0.5.9 rc=1（-std=c++17/c++23），gcc 16.2.0 rc=0，clang 23.1.8 rc=0。→ **新 issue #2013**（godbolt https://godbolt.org/z/Y834aj1h4，comment 8244046115）。
- 触发面测过：std::string / vector / array / tuple / optional / unique_ptr / deque / list / map / set 全败；string_view / error_code / mutex / 用户 struct（含声明在 namespace std 里的用户 struct）都过；命名调用 `operator++(s)` 过 —— 只 `++s` 操作符语法败。这打破了 `is_incrementable` 检测惯用法。
- 今日 FTLC issue 累计 **24 条**（#1890…#2013，含本轮 #2008/#2013）。

## 22. 第十五轮（13:2x CST 起）：vmd 167 / tti 128 / leaf 117 / system 114 / graph 113 / hash2 112
- vmd：167 个，107 双方过 / 44 双方拒 / 16 个 ftlc 超时（无 gcc-only 差异），无真实 DIFF。
- tti：128 个，50 双方过 / 61 双方拒 / 1 gcc-only / 16 DIFF（全部 f0 g1 的 `*_fail*.cpp` 组与 `test_has_data_compile.cpp`）。
  - 根因定位：`boost/tti/detail/dstatic_mem_data.hpp` 用 `template<T*> struct helper; chkt(helper<&U::name>*)` 的 SFINAE 检测 **static** 成员；`&U::name` 的 type 是 `bool C::*`，代入 `T*` 必须失败并走 fallback。ftlc 把无效 NTTP 实参 `&C::name`（bool C::*）直接当 `T*` 接受，导致 `has_data_aMember<AnotherType,int>::value == 1`（gcc/clang 为 0）。
  - 最小 1 行：`template<int*> struct H{}; int main(){ H<1> h; }` → ftlc rc=0，gcc 16.2 / clang 23.1.8 rc=1。对照表：`H<0>`、`H<&C::name>`（bool*>）、`H<&C::name>`（bool）、const int& 绑 const int 都错收；合法 `H<x>`（int&）、`H<&f>`（fnptr）、`H<nullptr>`（int*）对；`H<"abc">`、`H<1.5>` 正确拒。
  - → **新 issue #2094**（godbolt https://godbolt.org/z/KhbhPrrEs，comment 8245404902）。
  - 今日 FTLC issue 累计 **25 条**（#1890…#2094，含本轮 #2008/#2013/#2094）。

### 第十五轮其余库结论（13:2x–13:5x）
- leaf：117 个，94/18 通过/拒绝，+3 gcc-only 本就不该编，2 DIFF：
  - `function_traits_test.cpp`（f1 g0）= ftlc 对 `&std::function<...>::operator()` 取址报错（已 known #459 closed，属内置 std::function 设计）；gcc 期望通过也失败（std::function::operator() 是 const 成员），属测试期望细节。
  - `handle_basic_test.cpp` / `result_print_test.cpp`（f1 g0）：ftlc 报 `'boost::leaf::result<detail::void_>' is an inaccessible base of 'result<void>'` —— 基类私有继承下的 operator<< 名字查找。
- system：114 个，110/2，2 DIFF：`linux_error_test.cpp`（缺 EADV 等 asm-generic 定义，已 known #31 家族）；`system_error_test.cpp`（`using boost::system::system_category; ... system_category()` 歧义，= #1408 同族）。
- graph：113 个，88 双方过 / 5 双方拒 / 20 DIFF（ftlc 错收 0、全为 ftlc 拒绝 gcc 接受）。多数集中在 `no type named 'key_type'`（boost::parameter 推导）、`std::iterator_traits` member 缺失、`'is' is a protected member of boost::xpressive`、`expected a member name but found '::'`。**待定**：需要逐个二分，属下一轮工作。
- hash2：112 个，96/1，15 DIFF 全为同一个根因：
  - `boost/hash2/hash_append_fwd.hpp` 前置声明 `hash_append(Hash&, Flavor const&, T const&)`（未给 Flavor 默认实参），`hash_append.hpp:448` 定义时给 `class Flavor = default_flavor`；调用 `hash_append(h, {}, false)`（花括号实参）。
  - **最小复现**：后置声明加默认模板参数 + `{}` 实参 → ftlc rc=1 `no matching function`，gcc 16.2 / clang 23.1.8 rc=0。**新 issue #2107**（godbolt https://godbolt.org/z/he7c3sKod，comment 8245558174）。
  - 变体矩阵：早给默认(0/0/0)、显式实参(0/0/0)、单声明(0/0/0)都对；只有「晚给默认 + {}」错。
- 今日（12-31）FTLC issue 我方新增 **3 条**：#2008、#2013、#2094、#2107 中的 #2094/#2107 属本轮（今天前两轮 #2008/#2013）。全仓 API 今日 206 条（13:2x 实测）。

## 23. 第十六轮（13:44–14:1x CST）：compute 157 / serialization 122 / unordered 106 / metaparse 103 / safe_numerics 94 / histogram 94 / url 92（共 768 个 .cpp）
- compute 157：154 双方拒 / 3 双方过 → 0 DIFF。
- url 92：76 双方拒 / 16 双方过 → 0 DIFF。
- serialization 122：94/19，9 DIFF；主因 `extended_type_info_no_rtti.hpp:89 static_assert(0 == sizeof(T))`（未 export 类型的预期断言，非缺陷）、`basic_xml_iarchive.hpp:78 load_override`（同 #2108 protected 访问族）、`slist` 已移除。
- unordered 106：88/6，12 DIFF；主因 `concurrent_node_set.hpp:950 table_` private 访问（friend `operator==` 模板定义于类外）、`invoke_swap` 无匹配、`is_nothrow_move_assignable` 等。**待二分**（下一轮）。
- metaparse 103：96/1，6 DIFF → 已定位为 `BOOST_MPL_ASSERT((...))` 展开时 `expected an expression but found ')'`，与 `get_result<apply_wrap2<keyword<...>>>::type` 有关（单独 typedef 成立，inside assert 失败）。**待二分**。
- safe_numerics 94：3 双方拒 / 15 双方过 / 76 DIFF → 单一根因：`checked_result_operations.hpp:67` `const enum flag {..., count} m_flag;` 的枚举常量 `count` 经 `value_type::count` 找不到 → **新 issue #2109**（godbolt https://godbolt.org/z/r6arWbKGe，comment 8245892229）。
- histogram 94：24 双方拒 / 26 双方过 / 44 DIFF，主因 `basic_xml_iarchive.hpp:78 load_override`（= #2108 族）、`std_ostream.hpp:18 vector` 未声明（测试自带头，非库 bug）。
- 另 **新 issue #2108**（`this->B::f(this->m)` 派生类里调 protected 基类成员被误报，godbolt https://godbolt.org/z/zEf5qGYjo，comment 8245834590）。

### 12-31 今日 issue 计数（API 14:1x 实测）
- 我方 author:nickhuang99 created:2026-12-31 = **28** 条（#1890…#2109）；全仓 created:2026-12-31 = **236**；占比 11.9%。
- 今日两条新（本轮）：#2108、#2109。#2107/#2094 为上一轮。

## 24. 第十七轮（14:4x–15:2x CST）：mysql 174 / test 92 / interprocess 92 / process 68 / date_time 66 / log 62 / iostreams 61 / parameter 60 / hof 60 / chrono 60 / compat 59（共 854 个 .cpp）
- **新 issue #2124**：`R<const F<P>(P&)>` 形式的 const 限定函数类型偏特化不被匹配（ftlc 留主模板；gcc/clang 匹配）；godbolt https://godbolt.org/z/nbxzdW5fr，comment 8246200855。真实命中 `boost/pending/property.hpp:339`（Boost.Parameter/Graph `lookup_one_property_f_result`），`libs/graph/test/csr_graph_test.cpp` 卡此。
- mysql 174：27 双方过 / 133 双方拒 / 14 DIFF 全是 `'openssl/sha.h' file not found` —— ftlc 只带 glibc/kernel 头，不提供也不去 `/usr/include` 找第三方头（docs/differences.md:15 文档化行为），**非缺陷**；`-I/usr/include` 触发 #1737 已知问题。
- test 92（Boost.Test 框架）：27 DIFF 全部同根因 `framework.ipp:1054 call to 'operator,' is ambiguous`（`(keep_empty_tokens, dropped_delimeters = ",", kept_delimeters = dt_none)` 三项 named-parameter 链）；已缩小到 3 项 named-parameter 链才出现，2 项及以下通过。**待提交**。
- interprocess 92：6 DIFF = 4 例 `file_mapping.hpp:26 #error BOOST_INTERPROCESS_MAPPED_FILES`（平台探测宏未定义，疑 `__has_include`/平台头，需查） + 2 例 `intrusive/pointer_rebind.hpp:39 expected ')'`（`typename X::template rebind<U>*` 在 SFINAE 测试里；单独复现不过，需带上下文）。**待提**。
- process 68：35 DIFF 全部同根 `boost/test/impl/framework.ipp:1054 operator, ambiguous`（Boost.Test 框架层，同 test 库根因）。
- date_time 66：4 个「ftlc 过、gcc 拒」的 `*_special_value.cpp`（`hours::special_values` 相关）→ 需查是否 ftlc 少拒绝；chrono 1 个 `ratio_fail.cpp` 同类（负例测试，ftlc rc=0 gcc=1）。**待查是否 rejects-valid 类**。
- parameter 60：37 DIFF 同根 `boost/mp11/detail/mp_front.hpp:45 no type named 'type'`（mp11 mp_front 空包），疑 ftlc 未正确 SFINAE 或 mp11 用法；**待二分**。
- hof 60：6 DIFF（apply.cpp operator= 重载、construct enable_if<false>、is_invocable 静态断言、placeholders）**待二分**。
- log 62：2 DIFF（`filter_parser.hpp:251 expected '>' but found '::'`、util_once_block gcc=1 ftlc=0）。
- iostreams 61：4 DIFF（grep_filter ctor、pipeline `expected ')' but found '|'`、read_nonblocking iterator_traits、regex_filter operator()）。
- compat 59：59 双方过；chrono 60：39 双方过 / 20 双方拒。

## 25. 第 17 轮二分进展（15:3x–15:5x CST）
- **`operator,` ambiguous（test 27 + process 35 + parameter 37 DIFF 同根）已提 issue #2142**（godbolt https://godbolt.org/z/4qfz3jnEE 自包含 + https://godbolt.org/z/q8GGqYv31 Boost 版，comment 8246695321）。自包含最小复现：`combine<NP,Rest>` 经 `Rest` 与 `named_parameter_base<combine>` 两条基类路径各得一份 `operator,` 候选，**2 项链通过、3 项链报 ambiguous**；ftlc 0.5.9 rc=1，gcc 16.2.0 / clang 23.1.8 rc=0。另实测：(a, b) OK；(a, b, c) 与 `auto r=(a,b); (r,c);` 均失败；Boost 头抽离为 334 行独立副本后仍复现；逐项删 `apply_to`/`operator[]`/`has`/`erase`/`nil` 转换 均不消除（说明触发点在 named_parameter_base/combine 结构本身）。
- parameter 37 DIFF：`libs/parameter/test/basics.cpp` 首错 `boost/mp11/detail/mp_front.hpp:45 no type named 'type' in mp_front_impl<mp_list<>>` ← `make_deduced_list_not_empty<mp_list<>>` ← `make_deduced_list<mp_list<>>`（mp11 `mp_if<mp_empty<S>, mp_identity<void_>, make_deduced_list_not_empty<S>>`）。已依次排除：`-DBOOST_PARAMETER_CAN_USE_MP11=0` 无效（同错）；mp11 风格 2 项链 / mp_if bool 样板自测三家一致；单独 `#include <boost/mp11/utility.hpp>` + `mp_if<mp_empty<L>, mp_identity<int>, mp_front<L>>` 三方一致 rc=1（合法拒绝）。**尚未得到自包含最小复现**，暂只记录，不提 issue（疑与 #92「命名即实例化」同族，待证）。

## 26. 第二轮二分（15:5x–16:1x CST）
- **hof `construct.cpp` 根因已定并提 issue #2143**（godbolt https://godbolt.org/z/v8vW6YYTb，comment 8246756639）。自包含 6 行最小复现：`template<class T> struct F<T, typename enable_if<__is_same(T,T)>::type>` 偏特化不被选中，ftlc 报 `no type named 'type' in 'enable_if<false, void>'`，gcc 16.2 / clang 23.1.8 rc=0。矩阵：dependent builtin `__is_same` / `__is_constructible` / `__is_literal_type` 在偏特化实参位均为 false；`std::is_same<...>::value`、`true`、`std::enable_if_t<__is_same(T,T)>`、`same_dep<T>()` 包装、`helper<T>::value` 包装 全部正常。（`__is_base_of(int,T)`、`__is_class(T)` 三家一致为 false，非 bug）。真实命中 Boost.HOF 1.88 `boost/hof/construct.hpp:165`（`BOOST_HOF_IS_LITERAL` = `__is_literal_type`）与 `function_param_limit.hpp`（`__is_constructible`），对应 `libs/hof/test/construct.cpp` 与 `is_invocable.cpp:115`。
- hof 其余 4 条（apply / placeholders 属 `BOOST_HOF_STATIC_TEST_CHECK` ftlc 报 warning 不检查，非错误；另 2 条）待查。
- interprocess 2 例 `pointer_rebind.hpp:39 expected ')'`、date_time 4 例 special_value、log 2、iostreams 4：待下一轮二分。
- 今日我方 issue 30 条（+ #2143）；全仓 API 待 20:00 统一复核。

## 27. 第三轮二分（16:1x–16:3x CST）
- **interprocess 4 例 `#error This platform does not support memory mapped files!` 根因已定并提 issue #2144**（godbolt https://godbolt.org/z/5s1W7WG3n、https://godbolt.org/z/c94ez5zaP，comment 8246778182）：ftlc 0.5.9 内置 glibc 头未定义 `_POSIX_MAPPED_FILES` / `_POSIX_SHARED_MEMORY_OBJECTS` / `_POSIX_SEMAPHORES`（gcc 16.2 / clang 23.1.8 均为 200809），`_POSIX_THREADS`、`_POSIX_VERSION` 有定义。触发链 `boost/interprocess/detail/workaround.hpp:107` → `file_mapping.hpp:26`。最小复现 `#ifdef _POSIX_SHARED_MEMORY_OBJECTS` 程序 ftlc 退出码 1、gcc/clang 0。
- interprocess 另 2 例 `boost/intrusive/pointer_rebind.hpp:39 expected ')' but found '<'`（shared_ptr_test.cpp / stable_vector_test.cpp）：仍在二分。

## 28. 第四轮二分（16:3x–16:5x CST）
- **hof `apply.cpp:407` 根因提 issue #2151**（godbolt https://godbolt.org/z/nfoffo9sx，comment 8246867216）：ftlc 接受 `p == 1`（`p` 为成员函数指针），只报 `invalid operands 'int(X_ref*) X_ref::*' and 'int' to binary 'operator=='` 发生在 Boost.HOF 场景是因为左操作数被算成成员指针；最小复现 `struct X{int f(){return 1;}}; auto p=&X::f; bool b=(p==1);` ftlc rc=0 无诊断，gcc 16.2 / clang 23.1.8 rc=1 `invalid operands of types 'int (X::*)()' and 'int'`；成员函数指针 vs 成员数据指针 `p == q` 同样只 ftlc 放过；模板上下文同。
- 另观察：`boost::hof::apply(&X_ref::f, std::ref(x))` 单独使用（不比较）ftlc 直接报 `a variadic argument of type 'int(X_ref*) X_ref::*' is not supported by FTLC yet`（未支持项，非 bug 类，记录不报）。
- hof 剩余 2 条：`construct.cpp` 已由 #2143 覆盖；`combine.cpp` 同 #2143（`boost/hof/construct.hpp:165`）；`is_invocable.cpp:115` 同 #2143；`placeholders.cpp:461/469` 是 `static_assert` 里 constexpr 调用被 ftlc 判非恒常（warning static-assert-unchecked 同一族），待下一轮定性。
- 今日我方 issue：29 → 33（API 实测 33 条：#1890… #2151，本轮新增 #2142/#2143/#2144/#2151 共 4 条；全仓同日 265）。

## 29. parameter mp_front 二分化简结论（16:5x CST）
- 把 Boost.Parameter 的 `make_deduced_list` 形状抽成 `mp_if<mp_empty<L>, mp_identity<int>, mp_front<L>>`（不依赖 Boost）后，**ftlc 与 gcc/clang 三家同报** `no type named 'type' in 'mp_front_impl<mp_list<>>'`——说明该 mp11 写法本身在标准下就是急切替换，不是 ftlc 独有缺陷；`mp_eval_if` 版本三家均 rc=0。
- 因此 Boost.Parameter 的 37 DIFF 根因不是「dependent builtin trait」也不是 mp11 官方写法，而是 ftlc 在 `parameters<...>` 实例化时**更早**实例化了 `make_deduced_list<mp_list<>>`（与 #92「class templates are instantiated when named」同一族），**尚不能给出自包含最小复现**，按诚实原则不提 issue，仅记录线索「ftlc 对 make_deduced_list<mp_list<>> 的实例化时机早于 gcc/clang；-DBOOST_PARAMETER_CAN_USE_MP11=0 无效（仍走 mp11 路径）」。

## 30. 第五轮二分（16:5x–17:1x CST）hof placeholders + interprocess expected ')'
- **hof `placeholders.cpp:461/469` 定性**：`PLACEHOLDER_CHECK(f_add(1) == x_add)` 展开为 `static_assert(f_add(1) == x_add, ...)`，`f_add` 是 `constexpr auto f_add = 2 + boost::hof::_`；ftlc 报 `evaluation stopped: read of 'f_add', whose value is not known at compile time`。同一源代码编译成可执行文件后运行结果正确（`constexpr int y = f_add(1)` rc=0、运行值 3），即**常量求值器不把 constexpr 对象当已求值**，与 `static_assert` 的 constexpr 求值有关（属 ftlc 常量求值缺陷候选；**尚未缩到无 Boost 自包含复现**：简化版 ph9/ph11 都通过）。按诚实口径暂不提 issue，记录线索：触发点疑在 `partial_ap::operator()` 带 `BOOST_HOF_SFINAE_RESULT(...)` 宏展开（依赖 `id_<T>` 标签 + decltype 返回）时的 constexpr 调用。
- **interprocess `pointer_rebind.hpp:39 expected ')'`（shared_ptr_test/stable_vector_test）**：`pointer_has_rebind<Ptr,U>::test` 的 `typename X::template rebind<U>*` SFINAE 检测在 `Ptr=std::allocator<void>`（C++20 起 libstdc++ `allocator<void>` 没有 `rebind`，gcc 亦同）时 ftlc 报语法错而非 SFINAE 失败。最小触发：#2144 的同一实例化链 `allocator_traits<A>::portable_rebind_alloc<CI<A,D>>::type` 作为基类，`CI` 经 `std::allocator<CI>` 继承 `rebind`；纯合成版 (rb10/rb11/rb13/pr15/pr17/pr21) 三家一致，未复现，只在真实 Boost 头组合下出现 → 尚无自包含最小复现，不提 issue，线索落盘。
- 今日我方 issue 仍为 33（#1890…#2151）。

## 31. 第 18 轮（16:0x–16:4x CST）：outcome/filesystem/array/callable_traits/function_types/function/charconv/exception/ratio/units/accumulators（492 个 .cpp）
- 11 库合计 n=492：both-pass 361、f0g1（ftlc 过、gcc 拒）7、f1g0（ftlc 拒、gcc 过）69、both-fail 55（累计 75 库 7385 .cpp：both-pass 4279 / f0g1（ftlc 过、gcc 拒）109 / f1g0（ftlc 拒、gcc 过）1288 / both-fail 1709）
- 逐库：outcome 49 (39/0/5/5)、filesystem 48 (38/2/2/6)、array 47 (44/0/1/2)、callable_traits 47 (43/0/4/0)、function_types 42 (37/0/0/5)、function 38 (33/1/3/1)、charconv 38 (37/0/1/0)、exception 54 (44/1/2/7)、ratio 30 (19/0/0/11)、units 48 (27/3/1/17)、accumulators 51 (0/0/50/1)
- 7 条 f0g1（ftlc 过、gcc 拒）归类：
  - filesystem/path_test.cpp（`next` ambiguous）、operations_test.cpp（`boost::system::system_category` ambiguous）→ 经查为 `namespace std` 内用户同名模板 + 默认实参场景，另立 **#2181**（std::get 被忽略）与 **#2183**（类模板默认模板实参偏序误判）
  - units/fail_add_temperature.cpp 等 3 个 expect-fail 测试 ftlc rc=0（BOOST_STATIC_ASSERT 无法求值 → 真 bug 吗？未最小化，仅记录）
  - units/test_output.cpp → **#2183** 命中（Boost.Units io.hpp:254 to_string 重载偏序）
  - exception/copy_exception_test.cpp + exception_ptr_test.cpp → **#2184**（__GLIBCXX__ / _GLIBCXX_HAS_GTHREADS 未定义致 requires_threads.hpp:47 error；加 -pthread 可过）
- charconv/test_boost_json_values.cpp:218 → **#2182**（`int d(N::L<int>::x);` expected ')' but found '::'；与既有 #1959 同根因，已关 #2182 并把非依赖最小式补进 #1959 评论 8248482191）
- callable_traits 4 条：`using traits = function;` 报 undeclared identifier 'function'（`function<Return(Args...)>` 特化内 `using traits = function;`）——未最小化
- function/std_bind_portable.cpp：`std::bind1st` undeclared（ftlc 无 auto_ptr/register 类，C++23 后 API 移除属预期？gcc -std=c++23 仍接受 → 疑属于 docs 的 deliberate differences，未提 issue）
- 今日新 issue 4 条：#2181、#2182（重复 #1959 已关）、#2183、#2184；今日我方 issue 合计 37（API 实测）
