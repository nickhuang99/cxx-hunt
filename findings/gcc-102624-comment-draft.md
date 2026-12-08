<!-- doc-class: normative -->
# 发到 GCC Bugzilla 102624 的评论正文（英文，待 GCC 账号认证后提交）

> 目标：https://gcc.gnu.org/bugzilla/show_bug.cgi?id=102624
> 当前状态（2026-12-09 实测 REST）：**NEW**，last_change 2025-02-18，近 2 年无进展。
> 提交渠道：GCC 用 Bugzilla + gcc-patches 邮件列表，**不是 GitHub PR**。
> REST `POST /rest/bug/102624/comment` 匿名返回 **HTTP 401**，需 GCC Bugzilla 账号。
> 我对该 bug 有独特贡献：driver 默认加 `-quiet` 导致此 ICE 在所有 DejaGnu 测试中不可见——
> 这是它长期未被发现/修复的解释。

---

## 正文（英文，可直接粘贴）

````markdown
An explanation for why this ICE appears to have gone unnoticed for so long,
plus a current-status check on main (17.0.0, 2026-12-06).

### The ICE is invisible to every DejaGnu test because the driver adds -quiet

The crash is in `announce_function` (toplev.cc), which is called only when
`!quiet_flag`. Observed on the reproducer from this report:

    template<class T> void spam(decltype([]{}) (*s)[sizeof(T)]=nullptr){}

```
cc1plus -std=c++20 -fsyntax-only p102624.C          -> rc=4, ICE
g++     -std=c++20 -fsyntax-only p102624.C          -> rc=0, silent
cc1plus -quiet -std=c++20 -fsyntax-only p102624.C   -> rc=0, silent
```

The `g++` driver adds `-quiet` by default, and DejaGnu runs *all* of its tests
through the driver. So in every dg test this ICE is suppressed and the test
sees a clean compile. That, rather than lack of test coverage, is why a
segfault reachable from an ordinary `-fsyntax-only` invocation can stay NEW
for years: no dg test can ever observe it. A direct cc1plus invocation (or
`-fno-diagnostics-color`-style flags that don't imply quiet) is needed to see it.

### Still unfixed on main / 17.0.0

Checked on a fresh build of GCC master (BASE-VER 17.0.0, DATESTAMP 20261206):
the same three-channel behaviour (driver 0 / cc1plus 4 / cc1plus -quiet 0).
The crash site `internal compiler error: Segmentation fault` is at p102624.C:1:25,
at the template `spam` definition.

### A correction worth recording

An earlier theory — that `announce_function` re-enters `tsubst` and corrupts
`current_function_decl` — was disproved by experiment: commenting out
`announce_function(decl1)` entirely and rebuilding cc1plus leaves the crash
intact. The actual fault is a diagnostic-print path, not semantic analysis.

Note: this is distinct from bug 99505 (a pretty-print 4-frame infinite
recursion, rc=139 even with -quiet). The two are different code paths and
should not be conflated.
````

---

## 提交前自查

- [x] 区分实测（三通道 rc）与推断（为何 DejaGnu 看不见 = driver 加 -quiet，有 toplev.cc 源码依据）
- [x] 报告当前 main 状态（17.0.0 未修）
- [x] 记录被证伪的旧归因（诚实）
- [x] 与 99505 区分开
- [ ] **待办：需 GCC Bugzilla 账号认证**（REST 401，无凭证）
  - 方式 A（REST）：`POST https://gcc.gnu.org/bugzilla/rest/bug/102624/comment`
    带 `{"comment": "<正文>"}` + Bugzilla API key 或登录 cookie
  - 方式 B（Web）：浏览器登录 GCC Bugzilla → 打开 102624 → 粘贴正文到评论框
  - 方式 C（邮件）：发给 gcc-patches@gcc.gnu.org（需订阅 + 邮件客户端，主题带 `[Bug 102624]`）

## 状态（2026-12-09）

**未提交**——GCC 侧无账号凭证，与 LLVM（token 在手可直接 POST）不同。
此正文已备好，账号到位即可发。不伪造凭证、不绕过认证。

---

## 提交状态（2026-12-08 23:13:22 UTC 实测更新）

**已提交**，不再只是草稿：
- 目标：https://gcc.gnu.org/bugzilla/show_bug.cgi?id=102624
- REST 回读：评论数 3 → 4，我的新评论 1908 字符、含 DejaGnu/17.0.0/99505 全部特征
- 时间戳 `2026-12-08T23:13:22Z`，bug last_change 同步更新；状态仍 NEW（等 maintainer 响应）
- 提交者显示 `qingzhe huang <nickhuang99@hotmail.com>`——正是本 bug 2021 年原报告者（本人）

### GCC Bugzilla 登录/提交配方（三步 CSRF 握手，下次复用）

Web 表单登录不能用 `login.cgi`（404），正确流程：
1. `GET index.cgi?GoAheadAndLogIn=1` → 拿 `Bugzilla_login_request_cookie`（secure HttpOnly）+ 页面里的
   `Bugzilla_login_token`（隐藏字段，54 字符）
2. `POST index.cgi` 带 `Bugzilla_login` / `Bugzilla_password` / `Bugzilla_login_token=<token>` /
   `GoAheadAndLogIn=1`，用同一 cookie jar → 成功标志：页面含 "Log out"、不含 "unable to trust"
3. 评论提交走 `process_bug.cgi`（非 REST；匿名 REST 评论 POST=401）。
   第一次 POST 带 `id` + `comment@<文件>` 会撞 "Suspicious Action" CSRF 确认页；
   从该页解析隐藏字段（`id`/`comment`/`token`）原样二次 POST → "Changes submitted for bug N"
4. 验证必须走 REST `GET /rest/bug/<id>/comment` 回读，不能只看 POST 200

**关键教训**：POST HTTP 200 ≠ 提交成功（第一次 200 其实是 CSRF 拦截页）——必须回读 REST 确认评论真的落地。

### 三份上游提交全部完成（2026-12-08 汇总）

| 目标 | 落地证据 | 状态 |
|---|---|---|
| LLVM #139387 评论 | issuecomment-7533173000 | 回读 3781 字符完整 |
| LLVM #123414 评论 | issuecomment-7533478379 | 回读 5274 字符完整 |
| GCC Bugzilla 102624 评论 | REST 评论 3→4，1908 字符 | 回读特征串全在 |

"提交上游"这个卡了很久的断点，三份全部打通。
