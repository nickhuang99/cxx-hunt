# challenge / 403 探测记录（2026-12-27 11:28 UTC / 19:28 CST）

依据 PM 12-28 计划第 ③ 条：1 次 challenge/403 探测，IPv6 单读，写清时间/结果。

## 探测
- 时间：`2026-12-27T11:28:51Z`（CST 19:28），本机 HP，强制 AF_INET6（IPv6 优先）。
- 请求 1：`https://en.cppreference.com/w/api.php?action=query&prop=revisions&titles=cpp/utility/compare/named_comparison_functions&rvprop=ids&format=json&formatversion=2`
  → **HTTP 200**，1.42 秒，返回 JSON（`batchcomplete:true`，pageid 166…）。
- 请求 2（间隔 3 秒）：`https://en.cppreference.com/w/cpp/utility/compare/named_comparison_functions`
  → **HTTP 200**，10.68 秒（首字节慢，但 200 无 CF challenge body）。
- 无 403，无 Cloudflare 挑战页。

## 结论
challenge 已解（12-26 晚批提交后出现的 403 限流已恢复）。按计划第 ④ 条：可以继续提交新 example（本次做 4 个：ex28–ex31，见 examples/ 与 matrix.tsv）。
