# [[fallthrough]] attribute — P0188R1 — 判定：DIFF

- feature: `[[fallthrough]] attribute`  paper: P0188R1
- 依据文档: cppreference `language/attributes/fallthrough.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/attributes/fallthrough.html`）；ISO 草案 `[dcl.attr.fallthrough]`（本地 `/mnt/sda3/diabloforum/cxx-2026-12-02/dcl.attr.fallthrough.html`："A fallthrough statement may only appear within an enclosing switch statement ... The program is ill-formed if there is no such statement."）
- 为什么引入: 让有意的 switch 贯穿用语法显式表达，替代 `/* fall through */` 注释；不合法位置可被编译器拒绝。

## 正向用例（case.cpp）
`classify(0..9)` 在 case 0 / case 2 处用 `[[fallthrough]];`，其余 break。三方 `-std=c++17 -O0`：
gcc_cc=0 clang_cc=0 ftlc_cc=0，run 全 0，stdout md5 三方一致 `80205dee7b5d1d1c3d5d5cfb93ad8b10` → 核心功能**支持**。
另测模板里的 `[[fallthrough]]`、`[[using gnu: fallthrough]]` 形式也一致。

## 负向用例（min/min.cpp）→ DIFF
`int main(){ [[fallthrough]]; return 0; }`（switch 外的 null statement 上使用 fallthrough）
- gcc 16.2.0: rc=1 `error: invalid use of attribute 'fallthrough'`
- clang 23.1.7: rc=1 `error: fallthrough annotation is outside switch statement`
- ftlc 0.5.5: rc=0，静默接受，运行 rc=0

按 [dcl.attr.fallthrough] 该程序 ill-formed；gcc=clang 拒而 ftlc 收 → 判定 DIFF（ftlc 放宽，候选 bug）。
同类放宽：`case 1: [[fallthrough]]; break;`（后面没有 case 标签）clang 拒，ftlc/gcc 收；`[[fallthrough]] int f(){...}` clang 拒，ftlc/gcc 收（gcc 给警告）。
细节与查重见 `issue-draft.md`；min 结果见 result.txt 的 min 段。
