<!-- doc-class: historical -->
# 会议下一步两件：87841 评论 + 重抽方法论（2026-12-11）

## 第 1 件：给 GCC Bug 87841 补评论（已完成并 REST 回读验证）

- 目标：https://gcc.gnu.org/bugzilla/show_bug.cgi?id=87841 （`[DR458] Member of class template hides template parameter of another member`，NEW，rejects-valid，2018-11-01 报告）。
- **动手前查重**（主持人要求）：`curl -s https://gcc.gnu.org/bugzilla/rest/bug/87841/comment` → 评论 8 条，最后实质讨论停在 2018-12-19（委员会澄清请求），2021 年两条 duplicate 标记（96138/78924），**无人补过 gcc16.2 复现**。故评论有价值、不重复。
- 评论正文：artifacts/bug-87841-comment.md（1530 B），报 gcc 16.2.0 仍复现，附最小复现、`g++ -v` 环境行、实测诊断、clang 17.0.6 正确接受对照、标准 `[temp.local]`/DR458 原文。
- 提交：`process_bug.cgi` 走登录 cookie + bug 页 CSRF token，第一次 POST 即 "Changes submitted for bug 87841"（HTTP 200）。
- **REST 回读确认落地**（不只看 POST 200）：评论数 **8 → 9**，我的评论 id **902476**、作者 nickhuang99@hotmail.com、时间 `2026-12-11T11:24:11Z`、1529 字符全文完整。删临时 cookie 后再查一次，评论仍在（id=902476 命中）。
- 登录踩坑（可复用）：`login.cgi` 仍 404；`index.cgi?GoAheadAndLogIn=1` **首次 GET 的 token 是空 `value=""`，须带同一 cookie jar 二次 GET 才拿到 54 字符 token**，再 POST 登录才成功（页面含 log out、无 "needs a legitimate"）。这与记忆 id=616 的"需两次 GET"一致，本轮再次实证。

## 第 2 件：重抽方法论 + 3 例可行性证明

### 判据规则（如何把 cppreference 语法展示片段抽成单个合法程序）

cppreference 的语法展示页（如 lambda capture）本质是"**合法行 + 故意反例混排**"的说明，每行带 `// OK` 或 `// Error` / `until C++XX: Error` 注释——它不是可编译程序。原交付整段抄进单一 .cpp，必然把反例当合法代码编译，产生假失败。重抽规则（4 条）：

1. **按注释分流**：`// OK` 或 `since C++XX: OK` 的行 → 合法集；`// Error` 或 `until C++XX: Error` 的行 → 反例集，**不进合法程序**（或单独做成"预期编译失败"用例，标 dg-error）。
2. **按标准切片**：版本敏感行（如 `[=,*this]` C++17、`[=,this]` C++20）拆成独立用例，每例标注最低 -std，不得混在同一个 .cpp 里靠统一 c++20 掩盖门槛。
3. **补全成完整程序**：加 `int main()` 调用函数，让 `-fsyntax-only` 之外也能链接运行（原交付 74 例只有 6 个含 main）。
4. **判据配置**：编译必须 `-std=<该例最低标准> -pedantic-errors`（否则 gcc 把版本外特性当扩展、只 warning 而 rc=0，门槛失真）；clang 加 `-isystem /usr/include/c++/11` + `-isystem /usr/include/x86_64-linux-gnu/c++/11`，用 `-fsyntax-only` 避免链接阶段 libstdc++ 假阴性。

### 3 例可行性证明（findings/reextracted-2026-12-11/）

重抽 4 个用例（ex05 剔反例、ex06 拆两例、ex12 补 main），4 编译器实测：

| 用例（std） | gcc11 | gcc16 | clang13 | clang17 | 预期 |
|---|---|---|---|---|---|
| ex05-legal.cpp (c++11) | 0 | 0 | 0 | 0 | 全 0 ✓ |
| ex06a-cxx11.cpp (c++11) | 0 | 0 | 0 | 0 | 全 0 ✓ |
| ex06b-cxx20.cpp (c++20) | 0 | 0 | 0 | 0 | 全 0 ✓ |
| ex12-legal.cpp (c++20) | 1 | 0 | 0 | 0 | gcc11=1（真 bug 保留）✓ |

（命令：`$CC -std=$S -pedantic-errors -fsyntax-only $f`，clang 加两 -isystem；clang 早先 rc=1 是链接 libstdc++ 假阴性，改 -fsyntax-only 后归零——第 4 次踩同类坑。）

**版本门槛恢复验证**：ex06b（含 `[=,*this]`/`[=,this]`）在 gcc16 c++11=1、c++17=1、c++20=0；clang17 c++17=1、c++20=0——原统一 c++20 抹掉的门槛清晰回归。

结论：重抽后假失败全部消失（ex05/ex06 从"clang FAIL/gcc PASS 的假分歧"变成"全编译器 PASS"），真 bug（ex12 gcc11）被正确保留。**这套判据可直接推广到其余 13 例和 74 例，比在原错误抽取上换 std 打补丁更有价值。** 主持人第 3 件（暂缓全量重编）照办，本轮只做方法论 + 3 例证明，不做 74 例全量。

### Not Done（诚实）
- 其余 13 例版本敏感例、74 例全量按新方法重抽重编：按主持人指示暂缓。
- ex12 的 gcc11 bug 查重不完整（rest summary 两式 0 命中，可能标题措辞不同）；因 gcc16 已修，未深挖、未提新 bug。
