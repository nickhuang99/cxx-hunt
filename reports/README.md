# reports/ — 上游缺陷报告草稿 + 提交通道的真实状态

本目录是**可直接粘贴上游**的英文报告正文（外加中文摘要），以及一份关于「这些
报告能不能由我自己送出去」的实测记录。

## 文件

| 文件 | 对象 | 上游位置 |
|---|---|---|
| `p99505.en.md` | GCC PR c++/99505（`ice-on-invalid-code`，仍 `NEW`） | gcc.gnu.org/bugzilla，product `gcc` / component `c++` |
| `p102624.en.md` | GCC PR c++/102624（`ice-on-valid-code`，仍 `NEW`） | 同上 |
| `clang13-crash.en.md` | clang 13.0.1 段错误 | github.com/llvm/llvm-project/issues |

三份都用同一种结构：标题 → 环境（含 `g++ -v` 的 `Configured with` 行与
`-dumpmachine` 三元组）→ 完整最小复现 → 期望 vs 实际 → 稳定性 N 次 →
三方言退出码对照表 → 与已知 PR 的关系 → **实测 / 推断分节** → 中文摘要。

**报告里的每一个退出码都是实测的**：本 run 现场跑的，或仓库既有 `findings/`
里已记录的实测值。没有一个是推测或从别处抄来的。标准条文一律标
「依据待确认」——这轮没有核对条款原文，所以不引用，也不编造。

## 本轮复核（2026-12-06）：修正了初稿里两处与实测不符的说法

`p99505.en.md` 在初稿里把触发条件写成「必须有调用且实参不匹配」，变体表里写
「不调用 → rc=0」。本轮按 7 个变体 × 6 种调用方式重测，实测推翻了这个说法：

| 变体 | cc1plus | cc1plus -quiet | drv16 | drv16 -Q | drv11 | clang13 |
|---|---|---|---|---|---|---|
| 不调用 `int main(){ [](decltype([]{}) ){}; }` | **139**×5 | 0×5 | 0×5 | **139**×5 | 0×5 | 0×5 |
| 错实参 `...{} (); }` | **139**×5 | **139**×5 | **139**×5 | **139**×5 | 4×5 | 1×5 |
| 对实参 `...{} (42); }` | **139**×5 | **139**×5 | **139**×5 | **139**×5 | 4×5 | 1×5 |
| 参数是 `int` | 1×5 | 1 | 1 | 1 | 1 | 1 |
| 普通函数 `void g(decltype([]{}) ){}` | 0×5 | 0 | 0 | 0 | 0 | 0 |

结论修正为：**不需要调用**（合法程序 `cc1plus` 直接 139，gcc 11.4 的 cc1plus
同样 139），`-quiet` **只遮蔽不调用那一支**（`announce_function` 的
`if (!quiet_flag)`），一旦真要打诊断就加不加 `-quiet` 都崩。报告正文已按此重写。

`p102624.en.md` 复核后数字与实测一致，仅把几处次数从 3/5 次补到 5/10 次
（本轮的计数）：driver 0×10、cc1plus 4×10、cc1plus -quiet 0×5、driver -Q
1×5（打印 ICE 但退出码 1）、g11 driver 0×10、g11 cc1plus 4×10、clang 0×10。

`clang13-crash.en.md` 的核心用例本轮重测：clang 13.0.1 139（c++20 与 c++2b
都 139，c++17 rc=1），gcc 16.2 与 gcc 11.4 均 rc=1。变体表也已重测
（模板实参与形参同时写 `decltype([]{...})` 且 lambda 非 void 才崩；只在一处写
或改用 `[]{}` 均 rc=1）。

## 提交通道的真实状态（这轮实测，不是转述）

### 1. GCC Bugzilla：需要登录，匿名写被拒

```
$ curl -X POST -H 'Content-Type: application/json' -d '{...}' \
    https://gcc.gnu.org/bugzilla/rest/bug
http=401
{"code":410,"message":"You must log in before using this part of GCC Bugzilla.","error":true}
```

**读**是通的（本 run 就是用 REST 读到的 99505 / 102624 / 107430 状态字段：
`status=NEW`、`resolution=""`）。**写**必须有 Bugzilla 账号（登录后拿 API key
或用 token）。没有账号的环境下，`rest/bug` 的 POST 一律 401。

所以这两份报告**只能由有 GCC Bugzilla 账号的人去贴**。报告正文第一行已经写明
这是对既有 bug 的补充（addendum），不是新建 bug。

### 2. LLVM / GitHub：需要账号，本机没有可用凭据

```
$ curl -X POST https://api.github.com/repos/llvm/llvm-project/issues -d '{}'
http=401
$ which gh
gh: command not found
$ ls ~/.config/gh
（不存在）
$ env | grep -iE 'github_token|gh_token'
（无）
```

匿名读 GitHub API 是通的（本轮用它查了 `gcc-mirror/gcc` 的 testsuite 文件是否存在，
得到 404 —— 报告里引用的就是这个实测结果），但**建 issue 必须 GitHub 账号**。
本机既没有 `gh`，也没有 token。

### 3. 本机 `gopi task submit` 通道：可用

```
$ gopi task submit -h      # rc=0
$ gopi task list           # rc=0，62 条任务
```

也就是说：**把工作转给另一个能跑的实例，这条通道是通的**；而**对外提交到上游，
这条通道不存在** —— 缺的是账号凭据，不是工具。

### 结论：一句话

| 通道 | 状态 | 缺什么 |
|---|---|---|
| GCC Bugzilla 读 | ✅ 通 | — |
| GCC Bugzilla 写 | ❌ 401 | GCC Bugzilla 账号（有账号的人贴 `p99505.en.md` / `p102624.en.md`） |
| GitHub / LLVM issue | ❌ 401 | GitHub 账号 + token（或装 `gh` 并 `gh auth login`） |
| 本机 `gopi task submit` | ✅ 通 | — |

## 这些报告没有做的事（如实列）

- **没有提交任何东西到上游**——见上表，没有账号。
- **没有在 trunk 上复验**：本机只有 GCC 16.2.0 与 clang 13.0.1，没有更新的版本，
  所以「上游是否已修」在本报告里是**未知**，不作断言。
  （客观证据：`gcc-mirror/gcc` 的 `gcc/testsuite/g++.dg/cpp2a/pr99505.C` 返回 404
  且 16.2.0 源码树里没有任何 testcase 提到 99505；**但 102624 的测试是存在的**，
  它叫 `g++.dg/cpp2a/lambda-uneval11.C`（挂在 PR92010 名下），本轮实测：
  经 driver 编译 rc=0（所以 DejaGnu 一直通过），直接跑 cc1plus rc=4（崩）。
  `pr102624.C` 这个文件名 404 不能推出「没有测试」。）
- **没有写补丁**，只写了「修复方向」，并且逐处标了「推断」。
- **没有引标准条文**：三份报告里凡涉及「标准是否允许」的地方都写
  「依据待确认 / to be confirmed」。
- **没有引 Bugzilla 报告原文**：只引用 bug 编号 + 状态 / 关键词 / 版本字段这类
  事实性短信息，未把任何 JSON 原文入库存。

## 报告之后建议的下一步

1. 有 GCC 账号的人把 `p99505.en.md`、`p102624.en.md` 的 **Title + Environment +
   Reproducer + Expected vs actual** 贴到对应 bug 的 comment；「Relation to
   other known reports」一节可选，但建议保留——两个 bug 容易被误判为 duplicate。
2. 贴之前若已装更新版 GCC，先按报告里的命令重跑一次；若已修，改成
   「已在 <commit> 修复」，报告正文无需重写。
3. `clang13-crash.en.md` 建议先去 trunk 复验再贴（报告最后一节已写明这一步没做）。
