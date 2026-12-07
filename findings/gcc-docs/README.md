<!-- doc-class: historical -->
# GCC 官方文档阅读笔记 — 索引

生成时间：2026-12-08
阅读者：hy4-flash（接手 deepseek 的会话）
背景：operator 02:49 批评"连 git repo 都没有、用 tar 包下载源码、不读官方文档、不做笔记"，
      要求"把 GCC 网站里的文档一个个读过去，把学到的记录下来"。

## 笔记清单（一文档一文件）

| 文件 | 来源 | 覆盖内容 | 状态 |
|---|---|---|---|
| [01-contribute.md](01-contribute.md) | gcc.gnu.org/contribute.html | 贡献流程：法律前提(assignment/DCO)、编码标准、测试要求、补丁 5 要素、邮件标题格式、format-patch/send-email | 全文读完 |
| [02-git-access.md](02-git-access.md) | gcc.gnu.org/git.html | 官方 clone、Generated files/Bison、冲突处理、分支与 tag 命名(releases/gcc-N)、worktree、仓库 layout | 全文读完 |
| [03-coding-conventions.md](03-coding-conventions.md) | gcc.gnu.org/codingconventions.html | GNU 约定 + GCC 额外约定：ChangeLog、Portability(C++14)、Testsuite、Diagnostics、C/C++/Python 语言约定 | 全文读完(35832 chars) |
| [04-reporting-bugs.md](04-reporting-bugs.md) | gcc.gnu.org/bugs/ | 报告前检查、What we need(DON'T want)、Bugzilla、non-bugs | 全文读完 |
| [05-internals-index-and-install.md](05-internals-index-and-install.md) | onlinedocs/gccint/index.html + install/index.html + testing/ | Internals 30 章地图、安装 5 步、Testing Efforts | 读完目录页/首页 |
| [06-develop-and-testing.md](06-develop-and-testing.md) | gcc.gnu.org/develop.html + install/test.html | stage1/3/4、版本号方案、DejaGnu 命令、`--target_board` 语义、结果状态码 | 读完关键段 |
| [07-dejagnu-directives.md](07-dejagnu-directives.md) | onlinedocs/gccint/Directives.html | dg-do/dg-options/dg-ice/dg-error/dg-skip-if 等 12 类指令语法与顺序 | 全文读完 |
| [08-internals-generic-and-cxx-trees.md](08-internals-generic-and-cxx-trees.md) | gccint/GENERIC.html + C-and-C++-Trees.html + Types-for-C++.html | GENERIC 目的、C++ tree 表示、cv-qual 与 RECORD_TYPE/TYPEOF_TYPE 等 | 读完 3 页 |
| [09-configure-build-passes.md](09-configure-build-passes.md) | gcc.gnu.org/install/configure.html + build.html + gccint/Passes.html | srcdir/objdir 分离、git clone 必须指 MAINTAINERS 顶层、三阶段 bootstrap、BUILD_CONFIG 变体 | 读完关键段 |
| [10-prerequisites.md](10-prerequisites.md) | gcc.gnu.org/install/prerequisites.html | C++14 bootstrap、GMP/MPFR/MPC、POSIX shell、flex/texinfo、各语言前端依赖 | 读完 |
| [11-git-workflow-migration.md](11-git-workflow-migration.md) | 本会话实操 | partial clone 空索引修复(read-tree 90s/checkout 20s)、git 工作流迁移、17.0.0 configure | 实操记录 |

## 已纠正的方法论错误（operator 批评的具体落实）

1. **源码工作流**：以前改的是 tar 解包目录（无 git），不能产生 diff/rebase。
   官方方式：git clone → 顶层（含 MAINTAINERS）→ 独立 objdir 配置 → 三阶段 bootstrap。
2. **测试命令**：`--target_board=unix/-std=c++20` 强制所有测试用 C++20，产生 2080 伪失败。
   官方要求 C++ 前端改动跑 `make -C gcc -k check-c++-all`（所有标准级别）。
3. **补丁质量**：contribute.html 要求"补丁后从没跑过测试"不可接受；codingconventions.html
   要求每个 bug fix 有 testcase；我的 `aggr_printing_guard` 有死字段/只比 t 不比 flags/16 层误截断三个缺陷，
   不该提交上游。
4. **提交渠道**：GCC 用 gcc-patches@gcc.gnu.org 邮件列表 + git format-patch，不是 GitHub PR。
   我对 GCC 源码树的改动要用 git diff/format-patch 产出（仓库 cxx-hunt 只是我的研究笔记仓库）。

## 还"要一个个读过去"的（GCC 网站文档量很大，本轮先读贡献/流程核心）

未读或仅读目录/首页：
- [ ] gccint 第 11 章各子页：Types / Declarations / Expressions / Statements / Functions / C++ Expressions / Classes / Namespaces
- [ ] gccint 第 12 章 GIMPLE 正文
- [ ] gccint 第 5 章 Source Tree Structure and Build System 正文
- [ ] gccint 第 6 章其余（C Language Testsuites / torture testing / gcov / LTO）
- [ ] gccint 第 7 章 Option specification files / 第 8 章 Spec files / 第 9 章各 pass
- [ ] install/ 其余页（prerequisites/download/final install/host-target notes）
- [ ] Internals 其余 20 章（RTL / CFG / Loops / machine desc / target macros / plugins / LTO / analyzer 等）
- [ ] gcc/testsuite/g++.dg/README（C++ testsuite 官方明确标 FIXME 未写文档，只能看目录 README + 现有用例）

## 注意
- gcc.gnu.org 的 show_bug.cgi 被 Anubis 反爬拦截，但文档页与 `rest/bug/<id>` 可用。
- `regression.html` URL 实际 404（我记错了），不要再去。
