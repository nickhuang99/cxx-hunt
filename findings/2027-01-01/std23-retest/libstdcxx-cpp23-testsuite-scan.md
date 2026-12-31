# 第三方 C++23 代码面：libstdc++ 16.2.0 testsuite 首扫（250 .cc，`-std=c++23 -O0`）

来源：`/mnt/sda1/gccdev/gcc-16.2.0/libstdc++-v3/testsuite/` 的 8 个目录（expected 22、mdspan 41、function_objects 58、function_ref 11、copyable_function 6、bind 30、span 36、inplace_vector 46 = 250 个 .cc）。
命令：`ftlc -std=c++23 -O0 -fsyntax-only -I<testsuite> -isystem <libstdc++ include> <file>` 对 `g++ -std=c++23`（同 -I/-isystem）比较 rc。
数据：/tmp/t1204/gcctestres.jsonl（本机 /tmp），结论如下。

## 总表
| 组 | 数 |
|---|---|
| 双方都失败（多数是 libstdc++ 内部测试宏/内部符号，非用户代码） | 151 |
| 双方都成功 | 60 |
| ftlc 失败 & gcc 成功（DIFF，逐条看） | 24 |
| ftlc 成功 & gcc 失败 | 15 |

## 24 条 DIFF 归类
| 类 | 数 | 结论 |
|---|---|---|
| `#error` FTM 宏缺失（`__cpp_lib_freestanding_expected` / `__cpp_lib_constrained_equality`） | 2 | #701 族（`<version>` FTM 缺失），已知 |
| libstdc++ 私有内部符号（`__invoke`、`unary_negate`、`bind2nd`、`mem_fun_t`） | 7 | 测的是 libstdc++ 实现内部/已删的 C++17 实体，**不是 ftlc 缺陷** |
| version.cc span FTM 值 | 1 | `__cpp_lib_span` 值与标准不符（#701 族） |
| expected requirements/lwg3886/lwg3877 | 3 | 真实疑似缺陷：`expected<T,E>` 的 copy/move assign 的 nothrow 约束、`expected<const MoveOnly,int> e({0,0})` 构造、`Has_and_then<const Exp&&>` — 未最小化，仅记录 |
| span `lwg4243` / `deduction` / `nothrow_cons` | 3 | `span` 与 sentinel/array 的 sized_sentinel / is_static_span 推导 / `is_nothrow_constructible<span<int>, int*, sentinel<true>>` — 未最小化，仅记录 |
| function_objects `83607` / `bind_front/97101,107784` / `bind_back/116038` / `bind_front/116038` / `bind/cv_quals_3` | 6 | nothrow/invoke 结果 & bind 的 volatile/歧义 — 未最小化，仅记录 |
| `bind/91371.cc` | 1 | `ms_abi` — ftlc 文档化不支持（MS 调用约定），非缺陷 |
| `bind/79798.cc`、`bind/83427.cc` | 2 | 均归 **Q12**（`decltype(b)::result_type` / `std::bind` 返回类型成员），同一 `__ftl_bind_t` 根因 |

## 结论
- 该面（250 例）第一轮无新的自包含根因；`bind` 两条收敛到 Q12 新根因（草稿 drafts/issue_q12.md）。
- 其余 10 条未最小化的疑似（expected 3、span 3、function_objects 6 等）留待后续轮次逐条最小化后再按硬规矩（`-std=c++23` reject 型）决定是否出 issue。
