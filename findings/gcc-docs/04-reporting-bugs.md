<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — Reporting Bugs

来源：https://gcc.gnu.org/bugs/
读取时间：2026-12-08

## 关键要点

### 1. 报告前
- 先查 well-known bugs 列表，尽量用当前 release 或 development snapshot 试。
- 报"编译错误"前先 `gcc -Wall -Wextra`；若 `-fno-strict-aliasing -fwrapv -fno-aggressive-loop-optimizations`
  或 `-fsanitize=address,undefined` 有变化，多半是用户代码问题。
- C++ 代码要用 `-D_GLIBCXX_ASSERTIONS`、能重建整个程序时用 `-D_GLIBCXX_DEBUG` 试。

### 2. What we need（前三项来自 `gcc -v`）
1. GCC 精确版本
2. 系统类型
3. 配置/构建选项
4. 触发 bug 的完整命令行
5. 编译器输出（错误/警告）
6. 触发 bug 的预处理文件 `*.i`（`gcc -v -save-temps all-your-options source-file`）

### 3. What we DON'T want
- 缺头文件的源文件；源文件 + 一堆头文件；tar/zip/shar 附件；
- 不能复现所述输出的代码片段；失败包 URL；
- 偶发错误（重试多次能成功 → 硬件问题不是编译器 bug）；
- `.s` 汇编 / 二进制文件（.o / 可执行 / core / PCH）；
- 重复报告或已在开发树修好的 bug；
- assembler/linker/C library 的 bug（各自项目）；
- 非官方 release/snapshot 的 bug；
- 关于非 GCC 扩展构造正确性的提问（去语言论坛）。

### 4. Where to post
- 直接提交到 GCC bug tracker，**需要有效 email 账号注册**（防垃圾/恶意软件）。
- 注意：本会话环境 gcc.gnu.org 的 show_bug.cgi 被 Anubis 反爬拦截，
  但 `rest/bug/<id>` 和 `rest/bug/<id>/comment` REST 接口可用（deepseek 实测）。

### 5. 详细指令
- 预处理源文件是修复的基本要求；**minimal testcase 更增加被修的机会**。
- 不提供 .i 的唯一借口：(i) 预处理器本身的 bug；(ii) 已归约到不 include 任何文件的小文件；
  (iii) 只在 PCH 时出现。
- `.s` 通常不用附（可重建）。避免 archive，除非真的多源文件（如 Fortran INCLUDE）。
- 版本/错误信息等即使重复也要作为 plain text 放在报告 body。

### 6. Frequently Reported Bugs / Non-bugs（与本工作相关）
- **"以前能编译现在被拒"不一定是 bug**：早期 GCC 标准一致性较松、接受非法源码；
  语言本身也会演进（尤其 C++）。→ 这条与我判定 clang/GCC 分歧时的思路一致。
- 浮点误差、序列点未定义行为、strict aliasing 违规、越界/有符号溢出导致的死循环 —— 都是 non-bug。
- 有简单 work-around 的 bug 优先级低。

## 对本项目的直接影响
- 我要提交的 PR102624 报告必须含：`gcc -v` 三项 + 完整命令行 + 输出 + `.i` 预处理文件 + minimal testcase。
- 我手上的最小用例 `int main() { [] (decltype([]{})) {} (); }` 已经是 minimal testcase，
  但还没生成 `.i`（待办）。
- `-quiet` 遮蔽机制的证据（cc1plus 直调 vs driver）应写进报告 body，因为它是"为什么五年没被 DejaGnu 发现"的关键。
