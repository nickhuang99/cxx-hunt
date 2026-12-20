<!-- doc-class: normative -->
# 12-21 笔记 01：#254375 补最有说服力的证据（版本边界 + 引入 commit）— 已提交，待 confirmed

时间：2026-12-20 14:10–14:22 CST（UTC 2026-12-20T06:17:14Z）
提交：https://github.com/llvm/llvm-project/issues/254375#issuecomment-7881760905 （id=7881760905，1806 字符，回读验证）

## 一、补了什么
1. **版本矩阵扩展**（godbolt API 实测，13 个 clang + 4 GCC）：
   - clang 12.0.1：A=error B=error
   - clang 13.0.1 / 14.0.6 / 15.0.7 / 16.0.0：A=error B=ok
   - **clang 17.0.1 / 18.1.0：A=ok B=error（自相矛盾）**
   - clang 19.1.0 / 20 / 21 / 22 / 23.1.0：A=ok B=ok（accepts-invalid）
   - GCC 11.4/14.4/15.3/16.2：全 error
   - 本地实测一致：clang 13/14/15/16 A=1 B=0；clang 17.0.6 A=0 B=1；clang 22.1.8/23.1.7 A=0 B=0。
2. **引入 revision**：16→17 的翻转对应 P2036R3/P2579R0 `[Clang] Implement Change scope of lambda trailing-return-type` (D124351) 的 reland = commit **93d7002dc464**（committer date 2023-03-02，介于 llvmorg-16.0.0 与 llvmorg-17.0.0 之间）。
   - 佐证：该 patch 引入 `LambdaScopeInfo::AfterParameterList`（clang/include/clang/Sema/ScopeInfo.h）；用 GitHub contents API 逐 tag 核对：llvmorg-15.0.0/16.0.0 **无**，llvmorg-17.0.0/18.1.0/19.1.0 **有**。
3. **标准定位**：[expr.prim.lambda.capture]/3（本地 cxx-2026-12-02 全文核实）：simple-capture 只在 innermost enclosing scope 是 block scope（或 3.2/3.3）时合法；lambda/function 的 trailing-return-type 是 parameter scope，不是 block scope（[basic.scope.block]/1）。

## 二、状态
- issue 仍 open，labels: clang:frontend / accepts-invalid / lambda / diverges-from:gcc；comments 3→4。
- 按 PM 指示「一次到位，不缠斗」：只补这一条，不再追评。

## 三、复算
- 证据草稿：`evidence/254375-comment-draft.md`
- godbolt 矩阵：`evidence/254375-godbolt-matrix.tsv`（12 版本 × A/B）
- 两复现文件：`evidence/A_lambda_trailing_return_capture.C`、`evidence/B_function_trailing_return_capture.C`
