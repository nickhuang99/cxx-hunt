<!-- doc-class: normative -->
# PR129335 回帖：两个选项 + 一句短帖正文（DRAFT，等操作员点头，未提交）

现状：Richard Qin 的 patch 在 gcc-patches 2026-December/743010（12-05），12-13 只 Ping 过（744390），**0 条 maintainer 回复**；
Bugzilla 129335 为 NEW（rguenth 12-07 确认 trunk 17.0.0 ICE，milestone 14.5）。
我方增量：自建 GCC 15.3.0（x86_64-pc-linux-gnu）bootstrap stage3 Comparison successful + check-c++-all 全档数字
（482961 PASS / 1 FAIL guality pr55665 / 2 UNRESOLVED pr36648 / 16210 UNSUPPORTED）+ g++.dg/cpp23 4766 PASS 0 FAIL
+ 245 个 cpp23 逐文件 0 差异 + patch 修好报者例子 rc=1→0。
**只是验证报告，不是 patch，所以不需要 DCO / Signed-off-by。** 用哪个身份/邮箱发由操作员定。

## 选项 A：Bugzilla 129335 回帖（comment）

- 目标：`https://gcc.gnu.org/bugzilla/show_bug.cgi?id=129335`（添加 comment）
- 需要操作员：GCC Bugzilla 账号登录（nickhuang99@hotmail.com，本会话 12-08 用过，登录走 index.cgi→token→POST 三步 CSRF）；
  或把这段正文交给操作员自己贴。
- 优点：直接挂在 bug 上，维护者看 bug 时能看到；不依赖 smtp。
- 正文（草稿）：
```
Independent confirmation on a self-built GCC 15.3.0 (x86_64-pc-linux-gnu, source build).

Before the patch, the reporter's testcase gives rc=1 with
`internal compiler error: in tsubst, at cp/pt.cc:16714`.
With the 2026-12-05 patch (inherited_ctad_tweaks takes outer_args) applied and cc1plus rebuilt,
the same testcase compiles, links and runs cleanly (rc=0).

Regression testing on the patched tree:
- make bootstrap: stage3, comparing stages 2 and 3 successful.
- make -C gcc check-c++-all (--stds=98,11,14,17,20,23,impcx):
  482961 expected passes, 1 unexpected failure (g++.dg/guality/pr55665.C, -O2 -flto,
  a known debug-info/guality environment failure also present without this patch on
  14.4/15.3), 2 unresolved (g++.dg/vect/pr36648.cc -std=c++26 -fimplicit-constexpr,
  dump file not produced; the unpatched 14.4/15.3/16.2 also produce no vect dump),
  4880 expected failures, 16210 unsupported tests.
- g++.dg/cpp23 subset: 4766 PASS / 0 FAIL; all 245 g++.dg/cpp23 tests show identical
  return codes before and after the patch (per-file -fsyntax-only comparison).
- New test g++.dg/cpp23/class-deduction-inherited11.C PASSes at -std=c++23 and
  -std=c++26 -fimplicit-constexpr.
```

## 选项 B：gcc-patches 邮件 reply-all 到 thread 743010

- 目标：`gcc-patches@gcc.gnu.org`（回复 Richard Qin 的 "[PATCH] ... [PR129335]" 线程，reply-all 保留 CC），
  或直接 reply 给 Richard Qin 并 CC 列表。
- 需要操作员：① Gmail 应用专用密码（`git config --global sendemail.smtpPass '<16位>'`；HP 的 /home/nick/.gitconfig 已有
  smtp.gmail.com/587/tls/nickhuang99@gmail.com）或他用自己的邮件客户端发；② 点头。
- 优点：维护者常看邮件列表；坏处：需 smtp 凭据，且邮件要自己手写 To/CC/In-Reply-To（或 git send-email 里带 --in-reply-to）。
- 正文：同选项 A 的正文（可去掉第一行 "Independent confirmation" 改 "I also tested..."，其余同上）。

## 需要操作员决定的 3 件事

1. 选 A 还是 B（或都不发）；
2. 用什么名义/邮箱发（不用 DCO；用你自己的邮箱即可，因为只是验证报告）；
3. 若选 B：配 Gmail 应用专用密码（16 位）或授权我用 HP 已有的 smtp 配置发（密码不到位发不了）。
