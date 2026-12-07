<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — DejaGnu Test Directives（Internals 6.2.1）

来源：https://gcc.gnu.org/onlinedocs/gccint/Directives.html
读取时间：2026-12-08

## 关键要点（写 PR102624 回归 testcase 的直接依据）

### 指令顺序规则
- 指令写在测试源码的注释里，以 `dg-` 开头。
- **DejaGnu 指令必须排在 GCC 本地指令之前**（本地指令有时覆盖 DejaGnu 用的信息，而 DejaGnu 不懂 GCC 指令）。

### 6.2.1.1 怎么构建 `{ dg-do keyword [{ target/xfail selector }] }`
- `preprocess`(-E) / `compile`(-S，默认) / `assemble`(-c) / `link` / `run`(执行，期望 exit 0)
- 带 `{ target selector }`：仅在目标匹配时运行，否则跳过。
- `run` + `{ xfail selector }`：匹配时期望失败。

### 6.2.1.2 编译选项
- `dg-options`：替换该组测试的默认选项。
- `dg-add-options feature`：追加访问某特性需要的选项，**必须在所有 dg-options 之后**。
- `dg-remove-options feature`：**必须在所有 dg-options 和 dg-add-options 之后**。
- `dg-additional-options`：追加到默认选项。

### 6.2.1.6 期望编译器崩溃 `{ dg-ice comment [...] }`
- **"Expect the compiler to crash with an internal compiler error and return a nonzero exit status ... Used for tests that test bugs that have not been fixed yet."**
- → 我的 PR102624 / PR99505 是 SIGSEGV(139)，属"未修复的 bug"，写回归测试时应用 `dg-ice`，
  待修复后改成正向 `dg-do run` + `dg-error`/无诊断。

### 6.2.1.8 验证编译器消息
- `dg-error regexp` / `dg-warning regexp` / `dg-message regexp` / `dg-note regexp` / `dg-bogus regexp`
- `dg-error` 不自动找字符串 "error"，除非 regexp 里写了。
- `dg-line linenumvar` 可以给后续指令指定关联行号。
- `dg-excess-errors comment`：期望有未被上述指令处理的额外消息导致失败。
- `dg-prune-output regexp`：从输出里裁剪匹配的消息（可用于遮蔽已知环境噪声）。

### 6.2.1.4/5 跳过与预期失败
- `dg-skip-if comment { selector } [{ include-opts } [{ exclude-opts }]]`
  例：`/* { dg-skip-if "" { *-*-* } { "-Os" } { "" } } */`
- `dg-require-effective-target keyword`：若目标（含 multilib flags）不支持该 effective-target 则跳过；
  **必须出现在 dg-do 之后、dg-additional-sources 之前**。
- `dg-xfail-if` / `dg-xfail-run-if`：期望失败（条件同 dg-skip-if）。

### 其它
- `dg-timeout n` / `dg-timeout-factor x`
- `dg-set-compiler-env-var` / `dg-set-target-env-var`
- `dg-additional-files` / `dg-additional-sources "filelist" [{ [linkonly] [target selector] }]`
- `dg-final { local-directive }`：编译和运行之后处理，多个按出现顺序。

## 对本项目的直接影响
PR102624 的 testcase（放进 gcc/testsuite/g++.dg/）应形如：
```
// PR c++/102624
// { dg-do compile { target c++20 } }
// { dg-ice "segfault in pretty-print" }
int main() { [] (decltype([]{})) {} (); }
```
（修复后改成 dg-do run 且无 dg-ice。）

我此前的最小用例没有做成 DejaGnu testcase，也没有放进 testsuite 目录 → 这是提交上游前必须补的。
