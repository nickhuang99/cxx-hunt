# p2242r3-constexpr-nonliteral-goto — 支持（正例三方同）但 ftlc 放宽两条 constexpr 常量求值拒绝

**判定：DIFF**（正例三方一致且输出相同；`neg_constexpr_nonlit_var.cpp` / `neg_static_assert_bad.cpp` 是 gcc=clang 拒、ftlc 收）

- **规范**：P2242R3（Non-literal variables (and labels and gotos) in constexpr functions）；cppreference `language/constexpr.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/constexpr.html`，FTM 行 `202110L (C++23) Non-literal variables, labels, and goto statements in constexpr functions`）。
- **为什么引入**：C++20 前 `constexpr` 函数体不能有非字面量变量、goto 或标签；写库时一个调试 `printf`/`goto` 就逼得拆成两个函数。P2242R3 只放宽**定义**的约束——常量求值仍要求走到的路径是核心常量表达式（goto 仍禁止出现在常量求值中）。
- **正例**：`case.cpp`（`f_nonlit` 有非字面量局部变量、`f_goto` 有 goto+标签；三个编译器 cc=0、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e`（空 stdout）一致）。`pos_runtime_nonlit.cpp` 同样三方一致。
- **反例 1（DIFF）** `neg_constexpr_nonlit_var.cpp`：
  ```cpp
  struct NonLit { NonLit():v(42){} ~NonLit(){} int v; };
  constexpr int bad(){ NonLit n; return n.v; }
  constexpr int x = bad();          // 常量求值走非字面量变量 -> 非法
  ```
  gcc 16.2 `error: 'constexpr int bad()' called in a constant expression`，clang 23.1.7 `error: constexpr variable 'x' must be initialized by a constant expression`（cc=1）；**ftlc 0.5.5 cc=0，`-std=c++20` 下 ftlc 也 cc=0**（非字面量变量在 constexpr 函数里的放宽是 C++23 才有的，gcc/clang 在 c++20 下报 "only available with -std=c++23"）。
- **反例 2（DIFF）** `neg_static_assert_bad.cpp` / `neg_static_assert_goto.cpp`：`constexpr int f(int x){ if(x) goto out; return 1; out: return 2; } static_assert(f(1)==99);`（或 `==2` 走 goto）——gcc/clang 均 cc=1（`non-constant condition for static assertion` / `static assertion expression is not an integral constant expression`）；**ftlc cc=0，只出 `warning: static assertion not checked: FTLC cannot evaluate 'f(1)==2' [-Wstatic-assert-unchecked]`**，并以 rc=0 生成可执行文件。与既有 issue **#888**（静态断言不检查转为 warning，0.5.0）与 **#925**（constraints 的 static_assert，0.5.2）同族——**不是新发现**，查重记录见下。
- **FTM**：ftlc `__cpp_constexpr=201304L`（gcc16=`202211L`，clang23.1.7=`202211L`）→ 属既有 issue **#701**（feature-test 宏值旧）。
- **结论**：feature 本身（定义放宽）三方一致=支持；但 **ftlc 对常量求值拒绝放宽**（非字面量变量 + 不可求值的 static_assert）→ 记为 DIFF 候选，根因：ftlc 对不可求值的 `static_assert` 只发 `Warn::StaticAssertUnchecked`（`src/front/parse_decls.cpp:2460`）不报错；`constexpr` 变量初始化对含非字面量局部变量函数走的是忽略路径（`-std=c++20` 下也收）。
- **查重**（GitHub API `repo:rysana-os/ftlc`，2026-12-30）：`constexpr+goto` → 1 命中 #701（宏）；`non-literal` → 3 命中（#644/#383/#701，无关）；`static_assert+unchecked` → 4 命中（#925、#926、#888、#451）——**#888/#925 已覆盖 static_assert 未检查行为**。结论：static_assert 部分是已知 issue 的同类，不另开 issue；constexpr 变量常量求值放宽暂无双胞胎命中（rate-limit 后部分查询 0/None 结果已如实记）。见 `issue-draft.md`。
