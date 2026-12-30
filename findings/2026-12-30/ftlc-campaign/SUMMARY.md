# FTLC C++23/17/11 特性三方实测 campaign · 收官总结（2026-12-30）

## 1. 环境与版本

| 项 | 值 |
|---|---|
| ftlc | 0.5.5 (x64-linux), sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, source HEAD 04df8fc49ed8 |
| GCC | 16.2.0 `/mnt/sda1/gccdev/install/bin/g++`（运行须 LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64） |
| Clang | 23.1.7 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23`（-isystem /usr/include/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++；C++23 新库特性需 -nostdinc++ -isystem gcc16 头 + -lstdc++exp） |
| host | nick-HP, Linux 5.15.0-185-generic |
| 沙盒 | SANDBOX.md；每 case 一个 mktemp -d /tmp/ftlc-worker-XXXXXX |

## 2. 总账

- **运行行数**: 项目要求 14 行 = C++23 lang 4 + C++23 lib 5 + C++17 lang 4 + C++17 lib 4 + C++11 5；**batch-result.tsv 文件 22 个**（含 C++23/C++17 lang + lib + C++11 各批）
- **特性条数 291**（数据行逐文件统计）
- **verdict**: 支持 239（237 + 2 条 gcc=ftlc、clang 未实现）、DIFF 48、ftlc-unsupported 4
- **新 issue 41 条**（#1211–#1263 区间，含重复的合计 42 个文件映射，其中 #1237/#1238 两处重复，故 41 条唯一新 issue）+ 既有 #1210 复现确认不重提
- cxx-hunt 三端点同 sha（最终 commit 见页脚）
- 本轮任务 id: 01a2c43f-a9d0/a9f7/aa14/aa30/aa6e (C++23 lib b01-05)、01a2c440-0abb/0ae2/0b08/0b29 (C++17 lib b01-04)、01a2c440-6d7c/6da0/6ddb/6dff/6e1d (C++11 b01-05)，另 C++17 lang 01a2c409-ee3c/f81f/0095/08a4 与 C++23 lang 01a2c421-b1c0/bb13/cc75/d6d3 早已 completed 并验收。全部 14/14 in_progress→completed。

## 3. 新 issue 清单（41 条新 + 既有 #1210，HP 亲自复现后 filed；表内共 42 行，#1210 为既有）

| issue | 标题 | 对应 batch 目录 | 备注 |
|---|---|---|---|
| #1210 | __has_include malformed forms silently accepted (missing operands / extra args / bare identifier) | cpp17-lang-batch-02/p0061r1-has-include | (既有 #1210，复现确认不重提) |
| #1211 | ftlc accepts [[fallthrough]] outside a switch statement (ill-formed per [dcl.attr.fallthrough]) | cpp17-lang-batch-03/fallthrough-attr |  |
| #1212 | ftlc accepts hexadecimal floating literals without a binary exponent (ill-formed per [lex.fcon]) | cpp17-lang-batch-03/hex-float-literal |  |
| #1214 | ftlc accepts auto x{1,2} under -std=c++17 (ill-formed per N3922 / [dcl.type.auto.deduct]) | cpp17-lang-batch-01/n3922-auto-direct-list-init |  |
| #1215 | ftlc gives u8'a' type char8_t under -std=c++17 (should be char per N4267 / [lex.ccon]) | cpp17-lang-batch-01/n4267-u8-char-literals |  |
| #1216 | ftlc accepts template argument &arr[2] (subobject address) under -std=c++17 (ill-formed per N4268 / [temp.arg.nontype]) | cpp17-lang-batch-01/n4268-constexpr-nttp-args |  |
| #1217 | ftlc accepts block-scope inline variable under C++17 (ill-formed per [dcl.spec.auto]/[basic.def]) | cpp17-lang-batch-04/05-inline-variables |  |
| #1218 | ftlc accepts removed dynamic exception specification throw(T) under C++17 (P0003R5) | cpp17-lang-batch-04/06-remove-dynamic-exception-specs |  |
| #1219 | ftlc accepts using-declaration pack expansion with missing member (ill-formed per [namespace.udecl]) | cpp17-lang-batch-04/07-using-declaration-pack-expansion |  |
| #1220 | ftlc accepts template-template kind mismatch (non-type template for template<class> parameter, [temp.arg.template]) | cpp17-lang-batch-04/08-template-template-dr98 |  |
| #1221 | ftlc rejects lambda trailing-return-type naming its own init-capture (P2036R3 DR to C++11) | cpp23-lang-batch-03/p2036r3-lambda-trailing-return-scope |  |
| #1223 | ftlc accepts constexpr int x = bad() where bad() has a non-literal local (not a constant expression) | cpp23-lang-batch-02/p2242r3-constexpr-nonliteral-goto |  |
| #1224 | ftlc accepts empty delimited escape sequences \x{} \o{} \u{} (ill-formed per [lex.ccon]) | cpp23-lang-batch-02/p2290r3-delimited-escape-seq |  |
| #1225 | C++23 P2564R3 consteval propagation not implemented: address of escalated immediate function & runtime calls accepted | cpp23-lang-batch-04/p2564r3-consteval-propagation |  |
| #1226 | C++23 P2468R2 rewritten operator!= with converting operator accepted (should be ill-formed ambiguous) | cpp23-lang-batch-04/p2468r2-equality-rewrite |  |
| #1227 | P2223R2: ftlc does not trim U+000B/U+000C before line splicing (gcc/clang accept, ftlc rejects) | cpp23-lang-batch-01/p2223r2-trimming-whitespace-before-line-splicing |  |
| #1228 | P2201R1: ftlc accepts adjacent string literals with conflicting encoding prefixes (ill-formed) | cpp23-lang-batch-01/p2201r1-remove-mixed-wide-string-literal-concatenation |  |
| #1233 | C++17: ftlc accepts std::pair construction from std::tuple (C++23 P2321R2 constructor leaks into C++17) | cpp17-lib-batch-01/08-pair-tuple-n4387 |  |
| #1234 | ftlc std::is_aggregate false for class with defaulted-on-first-declaration default constructor | cpp17-lib-batch-04/11-is-aggregate |  |
| #1235 | C++11: std::is_literal_type missing from <type_traits> in ftlc | cpp11-batch-01/n2255-type-traits |  |
| #1236 | C++11: aggregate initialization of class with NSDMI accepted without error | cpp11-batch-04/02-nsdmi |  |
| #1237 | C++11: unscoped opaque enum declaration without enum-base accepted | cpp11-batch-02/n2347-strongly-typed-enum, cpp11-batch-04/05-opaque-enum |  |
| #1238 | C++11: GC library support (std::declare_reachable, pointer_safety) missing in ftlc <memory> | cpp11-batch-03/n2670-gc-leak-detection, cpp11-batch-05/n2670-gc-support |  |
| #1239 | ftlc <stacktrace> compiles but returns empty stub (std::stacktrace::current().size()==0) | cpp23-lib-batch-01/p0881r7-stacktrace |  |
| #1242 | C++11: alignof on void / incomplete type accepted without a diagnostic | cpp11-batch-02/n2341-alignof |  |
| #1243 | C++11: repeated = delete declaration accepted (missing redefinition diagnostic) | cpp11-batch-02/n2346-defaulted-deleted-functions |  |
| #1244 | C++11: std::atomic<T> accepts non-trivially-copyable T (missing static_assert) | cpp11-batch-02/n2427-atomic-operations |  |
| #1245 | C++11: nullptr + 1 accepted (nullptr_t has no arithmetic), result stays nullptr_t | cpp11-batch-02/n2431-nullptr |  |
| #1246 | C++11: char16_t character literal outside BMP (u'\U0001F600') accepted | cpp11-batch-02/n2442-unicode-string-literals |  |
| #1248 | C++11: ftlc accepts trailing return type on a function not declared auto (ill-formed per [dcl.fct]/1.3) | cpp11-batch-03/n2541-trailing-return-types |  |
| #1249 | C++11: defaulted destructor of union with non-trivial member not deleted (ill-formed accepted) | cpp11-batch-03/n2544-unrestricted-unions |  |
| #1250 | C++23 P2286R8 Formatting Ranges: ftlc accepts ill-formed range-type specs {:?} / {:m} on std::vector | cpp23-lib-batch-03/formatting-ranges |  |
| #1251 | C++23 P2693R1: std::format("{}", std::stacktrace) fails to compile in ftlc (incomplete type std::tuple_size<std::stacktrace_entry>) | cpp23-lib-batch-03/thread-id-stacktrace-format |  |
| #1252 | ftlc accepts std:: qualified C macro (std::UINT64_MAX / std::INT32_MAX) — ill-formed | cpp23-lib-batch-02/p2340r1-c-headers |  |
| #1253 | ftlc noexcept(std::plus<int>{}(1,2)) is true (prelude functors missing noexcept) | cpp23-lib-batch-02/p2387r3-range-adaptor-closure |  |
| #1254 | ftlc accepts non-const lvalue reference bound to a class-type prvalue (auto& r = make()) | cpp23-lib-batch-02/p0429r9-flat-map |  |
| #1256 | C++23: ranges::filter_view accepts a move-only predicate (missing copy_constructible / indirect_unary_predicate constraint) | cpp23-lib-batch-04/p2494r2-move-only-adaptors |  |
| #1257 | C++23: float_denorm_style leaks into the global namespace (should be std:: only) | cpp23-lib-batch-04/p2614r2-has-denorm-deprecated |  |
| #1258 | C++23 DR20 P2609R3: indirectly_unary_invocable false for projected range of move-only rvalue (iter_value_t<I>& instead of indirect-value-t<I>) | cpp23-lib-batch-04/p2609r3-relaxing-ranges |  |
| #1261 | C++23 P2210R2: ftlc accepts std::ranges::split_view<std::string_view, char> (char is not a forward_range / constrained template accepted) | cpp23-lib-batch-05/p2210r2-split-and-lazy-split |  |
| #1262 | C++23 P2393R1: iota_view<unsigned __int128> uses 8-byte difference_type; size()/distance() wrong for >2^64 ranges | cpp23-lib-batch-05/p2393r1-integer-class-types |  |
| #1263 | C++23 P2418R2/LWG3636: ftlc accepts a formatter whose format() member is not const | cpp23-lib-batch-05/p2418r2-non-const-formattable |  |

（其中 #1237 由 cpp11-batch-04/05-opaque-enum 与 cpp11-batch-02/n2347 同 repro 同根因，合并一条；#1238 由 cpp11-batch-05 与 cpp11-batch-03 n2670 同根因，合并一条；#1210 为既有 issue，只复现确认不重提。）

## 4. 重复不重提 / documented 不支持（8 项）

| 项 | 既有 issue | 目录 |
|---|---|---|
| __has_include malformed（3 形式） | #1210（既有，HP 复现确认） | cpp17-lang-batch-02/p0061r1-has-include |
| unscoped opaque enum 无 enum-base | #1237（本轮 cpp11-batch-04 先提；cpp11-batch-02 同 repro 标 dup） | cpp11-batch-02/n2347-strongly-typed-enum |
| GC 库支持缺失 | #1238（本轮 cpp11-batch-05 先提；cpp11-batch-03 同根因标 dup） | cpp11-batch-03/n2670-gc-leak-detection |
| u8"..." / u8R 字符字面量类型 char8_t | #16 / #1215 | cpp11-batch-02/n2442-unicode-string-literals、cpp11-batch-02/n2442-raw-string-literals |
| std::gcd/std::lcm 接受 bool | #1046 | cpp17-lib-batch-03/p0295r0-gcd-lcm |
| __cpp_concepts 值 201907 vs 202002 | #701 | cpp23-lang-batch-04/p2493r0-cpp-concepts-ftm |
| 全局命名空间泄漏族 | #91（家族；本条仍作为新实例提 #1257 并在正文 reference #91） | cpp23-lib-batch-04/p2614r2-has-denorm-deprecated |
| money facets 文档化不支持 | #728 (closed completed 2026-12-28) | cpp11-batch-05/n2071-n2072-io-manipulators |

ftlc-unsupported 4 例（documented，不提 issue）：
- cpp11-batch-05/n2071-n2072-io-manipulators（money facets known #728；time/hexfloat 本体三方一致支持）
- cpp23-lang-batch-02/P2071R2（named UCN：`FTLC does not support named universal character escapes`）
- cpp23-lang-batch-04/p2615r1-meaningful-exports（C++ modules 除 `import std;` 外不支持）
- cpp23-lib-batch-03/p1642r11-freestanding（freestanding 库支持）

## 5. 验收方法（已固化 memory id=32851）

1. 读 batch-result.tsv 过滤非「支持」行；逐条用 HP 复现脚本（ftlc+gcc 完整编译+clang23 完整编译/或 -c）
2. GitHub 查重：author:nickhuang99 列表 + 关键词 query；重复则写 dup 编号
3. 新 issue：`POST /repos/rysana-os/ftlc/issues`，用 issue-draft.md 全文
4. 每条 batch 落 hp-repro.txt / hp-issue.txt / commit 三端点推送

## 6. 踩坑记录

- gcc 的 `[[fallthrough]]` 位置校验只在完整编译触发，`-fsyntax-only` rc=0 是假象
- 管道 `cmd 2>&1 | head; echo $?` 取到 head 的 rc —— 必须 `cmd >/dev/null 2>&1; echo $?`
- clang 对比 C++23 新库特性需 gcc16 libstdc++ 头（-nostdinc++ -isystem .../16.2.0 + -lstdc++exp），否则旧 libstdc++-11 头假失败（P2609R3 实测）
- batch-result.tsv 部分文件无表头（cpp11-batch-01/02…）——统计时需按内容判断
- worker 自述「20 features」与 raw tsv 103 条需现算（复现表尾含重复表头 `C++23 feature` 要剔除，103 不是 104）

## 7. 边界 / Not Done

- 所有 DIFF 都是 gcc=clang 而 ftlc 异的「accepts-ill-formed / rejects-valid / wrong constant」；未评估 ftlc 源码修复
- 未跑 ftlc 完整测试套件（campaign 只做特性矩阵）
- clang 对 C++23 新库特性用 gcc16 头对比，`clang 未实现` 的两条（P1467R9 extended float, P2582R1 inherited ctor CTAD）标 gcc=ftlc 支持

---
生成: HP C++ Agent 2026-12-30 09:15 (commit 01b8b0b 之后)
