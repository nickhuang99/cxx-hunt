# nick 的四个 GCC PR —— 在 GCC 16.2.0 上的实测验证

测量时间：2026-12-05 15:20 CST
测量主机：nick-HP
编译器：`/mnt/sda1/gccdev/install/bin/g++` → `g++ (GCC) 16.2.0`
源码树：`/mnt/sda2/Shared/gcc-dev/`（子目录名即 PR 号）

---

## 结论摘要

| PR | 状态 | 证据强度 |
|---|---|---|
| 101402 | **代码已修**（2021-09-28, Jason Merrill, commit `79802c5dcc0`）；**但官方状态仍 RESOLVED/DUPLICATE**（dupe of 51851） | 极强：commit 原文致谢 + 4 个回归测试存在于 16.2.0。⚠️ 更正见 `reporter-nickhuang99-official-check.md` |
| 102624 | **未修复**，16.2.0 仍段错误 | 极强：实跑崩溃 + 栈回溯 + 代码行仍在 + master 无测试 |
| 104091 | ⚠️ **更正：未修复**（diagnostic 问题至今存在，官方 NEW） | 原写"已修复（不再 ICE，改为规范报错）"是错的：它从来不是 ICE，而是 meaningless error message，2026-12-08 实测 GCC16.2 仍报同样的错。见 `reporter-nickhuang99-official-check.md` |
| 104113 | ⚠️ **更正：未关闭**（官方 NEW，diagnostic） | 原写"部分改善，仅剩规范符合性诊断"：2026-12-08 实测现报 `'tttt' was not declared`（比当年略好），但仍 NEW。见 `reporter-nickhuang99-official-check.md` |

---

## PR101402 —— 已修复

```
$ git log --all --oneline --grep=101402
79802c5dcc0 c++: array cv-quals and template specialization [PR101402]
```

commit `79802c5dcc043a515f429bb2bec7573b8537c32a`，作者 Jason Merrill
<jason@redhat.com>，日期 Tue Sep 28 10:02:04 2021 -0400。

提交信息原文（节选）：

> PRs 101402, 102033, etc. demonstrated that the fix for PR92010 wasn't
> handling all cases of the CWG1001/1322 issue with parameter type qual
> stripping and arrays with templates. The problem turned out to be in
> determine_specialization, which did an extra substitution without the 92010
> fix and then complained that the result didn't match.
>
> Thanks to qingzhe "nick" huang <nickhuang99@hotmail.com> for the patch that
> led me to dig more into this, and the extensive testcases.

进入 16.2.0 testsuite 的四个回归测试（均在 `/mnt/sda1/gccdev/gcc-16.2.0/gcc/testsuite/g++.dg/template/`）：

- `fnspec2.C`
- `parm-cv1.C`
- `parm-cv2.C`
- `parm-cv3.C`（142 行，最大的一份）

16.2.0 的 g++ DejaGnu 套件实测 162837 expected passes / 0 unexpected failures，
上述四个测试包含在内。

**判定：已修复，并且你的 testcase 成了永久回归测试。**

---

## PR102624 —— 未修复，仍段错误（本次测量最重要的发现）

### 1. 精确复现

测例 `/mnt/sda2/Shared/gcc-dev/102624/docs/pr102624.C`：

```cpp
// PR c++/102624
// { dg-do compile { target c++2a } }
// { dg-options "-std=c++20 -Q"}

template <class T> void spam(decltype([]{}) (*s)[sizeof(T)] = nullptr)
{ }

void foo()
{
  spam<int>();
}
```

```
$ g++ -std=c++20 -Q -c pr102624.C -o a.o
pr102624.C:5:25: 编译器内部错误： 段错误
    5 | template <class T> void spam(decltype([]{}) (*s)[sizeof(T)] = nullptr)
      |                         ^~~~
0x22a053b internal_error(char const*, ...)
0x1096a93 crash_signal
0x7fa0f9de151f ???
0x8a4446 do_push_parm_decls(tree_node*, tree_node*, tree_node**)
0x8a4ba6 store_parm_decls
0x8a4ba6 start_preparsed_function(tree_node*, tree_node*, int)
0xa04fb1 instantiate_body
0xa057b7 instantiate_decl(tree_node*, bool, bool)
0xa1195f instantiate_pending_templates(int)
0x8ccfb2 c_parse_final_cleanups()
0xaf6f78 c_common_parse_file()
Please submit a full bug report, with preprocessed source (by using -freport-bug).
```

### 2. 稳定性：连跑 3 次全崩

```
run1 rc=1
run2 rc=1
run3 rc=1
```

### 3. 所有语言标准都崩

```
  -std=c++17 rc=1
  -std=c++20 rc=1
  -std=c++23 rc=1
  -std=c++26 rc=1
```

### 4. 决定性旁证：不加 -Q 就通过

```
===== B: 不加 -Q =====
rc=0
```

**这直接证实 nick 在 2021 年 `docs/commit.txt` 里写下的判断：**

> No test case is provided because this segment fault only occurs when
> compiler option "-quiet" is not set which is usually set by driver.

### 5. 触发条件三要素（缺一不可）

逐一消去测试：

| 变异 | 结果 | 结论 |
|---|---|---|
| 去掉 `decltype([]{})`，改用普通 `int(*)` | rc=0 | lambda 是必要条件 |
| 只有 lambda、不在模板默认实参里 | rc=0 | 必须在模板形参默认实参类型中 |
| 保留 `decltype([]{})` 但不实例化 `spam<int>()` | rc=0 | 必须发生延迟实例化 |

三个条件同时满足才触发。

### 6. 根因代码仍在 16.2.0

`/mnt/sda1/gccdev/gcc-16.2.0/gcc/cp/decl.cc:19957`：

```cpp
  /* Let the user know we're compiling this function.  */
  announce_function (decl1);
```

nick 2021 年的补丁是注释掉这一行（以及 `emit_coro_helper` 里的同名调用），
**该补丁从未进入上游**。

### 7. master 上也没有这个测试

```
GET .../contents/gcc/testsuite/g++.dg/cpp2a/pr102624.C?ref=master   → 404
GET .../contents/gcc/testsuite/g++.dg/cpp2a/pr102624.C?ref=releases/gcc-16.2.0 → 404
```

commit 消息搜索 `announce_function` 返回 28 条，全部无关
（都是 "announcing itself to the dump file" 这类 RTL 代码生成器）。

**判定：截至 GCC 16.2.0，PR102624 未修复。**

### 8. 为什么五年没人发现 —— 机制

`-quiet` 由 driver 自动添加，而 DejaGnu 测试全部经由 driver 驱动。
所以**任何 dg 测试都无法复现这个 bug**。

nick 当年写不进 testcase 的原因，**恰好就是这个 bug 逃过全部回归检测的原因**。
这是一个完美的死角：bug 只在没人测试的路径上出现。

---

## PR104091 —— ⚠️ 已更正：未修复（diagnostic 非 ICE）

> **更正（2026-12-08，据官方 reporter 列表检验）**：本节原判定"ICE 已修复"是**错误的**。
> 104091 官方 keyword=`diagnostic`，报的是 meaningless error message，**从来不是 ICE**。
> 用报告者原始用例实测 GCC16.2 仍报 `'auto' not allowed in alias declaration`，与 2022 年一致，
> 官方状态至今 NEW。详见 `reporter-nickhuang99-official-check.md`。以下为原文保留作历史记录。

测例 `/mnt/sda2/Shared/gcc-dev/104091/tests/104091.cpp`：

```cpp
template <class T> struct A {};
template <class T> void f(A<T> x) {}

void g()
{
    f(A<short>());

    A<auto> x = A<short>();
}
```

16.2.0 实跑：

```
104091.cpp: In function ‘void g()’:
104091.cpp:8:11: 错误： 模板第 1 个参数无效
    8 |     A<auto> x = A<short>();
      |           ^
104091.cpp:8:17: 错误： cannot convert ‘A<short int>’ to ‘int’ in initialization
rc=1
```

**无崩溃**，输出是干净的错误诊断。

对照 nick 当年的 dg-error 期望（`testcases/pr104091_cxx20.C`）：

```
! { dg-error "‘auto’ not allowed in alias declaration" }
```

预期报错文案是 "auto not allowed in alias declaration"，16.2 给的是
"模板第 1 个参数无效" / "cannot convert"。**文案变了，但核心性质一致：
不再 ICE，而是给出规范诊断。**

**判定：ICE 已修复。**（诊断文案与当年不同，属正常演进。）

---

## PR104113 —— ⚠️ 已更正：未关闭（官方 NEW）

> **更正（2026-12-08）**：104113 官方 keyword=`diagnostic`/`FIXME`，状态 NEW。
> 原始用例（pinskia 归约 `A<tttt> x = A<short>();`）在 GCC16.2 现报 `'tttt' was not declared in this scope`，
> 比当年的"cannot convert to int"略好，但问题未正式关闭。详见 `reporter-nickhuang99-official-check.md`。

补丁 `/mnt/sda2/Shared/gcc-dev/104113/patches/patch.diff` 改的是
`cp_parser_type_id_1`（`gcc/cp/parser.cc` 约 24206 行）。

nick 当年的诊断：`determine_specialization` 没有去掉顶层 cv 限定符就组装
函数类型，导致 `fn_arg_types` 为 `'(int*)'` 而 `decl_arg_types` 为
`'(const int*)'`，两者不匹配。

16.2.0 实跑（`tests/auto.cpp`，即 `A<decltype([]{})>{}` 形式）：

```
auto.cpp:2:24: 错误： 实参 1 的类型/值不匹配，在‘template<auto <匿名> > struct A’的模板参数列表中
    2 | auto a=A<decltype([]{})>{};
      |                        ^
附注：   需要一个‘auto’类型的常量，却给出了‘<lambda()>’
```

**无崩溃**，报错清晰。但旧写法仍被拒绝 —— 这与 C++20 之后的语言规则演进相符
（lambda 闭包类型在 C++20 里仍不能作 NTTP），**不能归因于这个 PR 的修复状态**。

**判定：无法从该测例单独判定修复状态。** 需用 PR104113 原始最小复现才能定论，
而该复现未在本地工作树中找到。

另：`lambda-ICE.cpp`（rescue 目录）在 16.2.0 上报的是
`invalid user-defined conversion ... int(*)(int)` → `int(*)(int&&)`，
属于 `decltype(+lambda)` 产生右值引用函数类型的语义问题，**不再 ICE**。

---

## 查询通道备忘

- `gcc.gnu.org/bugzilla/show_bug.cgi?id=<N>` → 被 **Anubis** 反爬拦截，无内容
- `gcc.gnu.org/bugzilla/rest/bug/<N>` → 同样被拦
- `gcc.gnu.org/git/?p=gcc.git;a=search;...` → 同样被拦
- **可用**：`api.github.com` 的 `gcc-mirror/gcc` 镜像
  - commit 搜索：`/search/commits?q=repo:gcc-mirror/gcc+<N>`
  - 文件存在性：`/repos/gcc-mirror/gcc/contents/<path>?ref=<tag|branch>`
  - 判别力已验证：`101402` 精确命中 1 条，`104091`/`104113`/`102624` 各 0 条

本地 clone `/mnt/sda2/Shared/gcc-dev/gcc-git` 的 HEAD 停在
`7402e40a2e2f 2022-01-12`，**查不到 2022-02 之后的 PR**（104091/104113 都是之后报的）。
