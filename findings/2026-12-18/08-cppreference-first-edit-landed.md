<!-- doc-class: normative -->
# 12-18 笔记 08：cppreference 第一次实际编辑落地（cpp/container/stack Example）

## 结果（实测）

- 页面：`cpp/container/stack`，revid **191927**（parent 188722），timestamp **2026-12-17T20:04:03Z**（本地 04:04 CST），
  user `Nickhuang99`，comment `add Example (LIFO history + Container template parameter, verified with GCC 11.4/16.2 and Clang 22.1.8)`。
- 改了什么：`===Example===` 段落原来是空的 `{{example |Comment |code= |output= }}`，现在填入了 C++ 代码与输出。
- 回读验证：`action=query&prop=revisions` 拿到新 wikitext 含完整代码；`action=parse&page=cpp/container/stack`
  （不走缓存）渲染文本含 `size: 3`；页面此前是 `Failed`→现在 edit.result=Success。
- 例子的代码就是本目录 `evidence/stack_example.cpp` 的最终版（iostream 版），已在 GCC 11.4/16.2 与
  Clang 22.1.8 下实际编译运行，输出三行：`size: 3, top: save` / `top after pop: edit` / `s.top() = 2`。

## 账号与权限机制（不记录凭据）

- 新注册账号：userinfo `groups=["*","user"]`，editcount=0，非 autoconfirmed → 被 `MediaWiki:Titleblacklist`
  兜底行 `.* <autoconfirmed|noedit|errmsg=titleblacklist-custom-temp-edit>` 全部挡住，且 newbie 限速
  1 编辑/120 秒，多次尝试均 `ratelimited`。
- 操作员的既有账号：`groups=["*","user","autoconfirmed"]`，editcount=38 → 编辑 `Success`。
  **结论：能否直接改词条取决于 autoconfirmed，不取决于是否登录。** 以后要自建账号走正常路径（积累编辑数
  或请管理员授予 autoconfirmed）。
- MediaWiki API 登录细节：`api.php?action=query&meta=tokens&type=login` 的 logintoken 是必需的，但第一次
  POST 因响应不带 cookie 而必然返回 `Unable to continue login. Your session most likely timed out.`；
  用同一个 cookie jar 重试一次即 `Success`。`index.php?title=Special:UserLogin` 被 Cloudflare
  "Just a moment..." 拦（HTTP 403），API 路可用。

## 只改一条的纪律

本次只改了 `cpp/container/stack` 一条（edit summary 已写）；其余 5 个已备好例子的页面（multimap / multiset /
unordered_multiset / forward_list / bad_expected_access）**本次未动**，等操作员/维护者反馈后再逐条提交。
