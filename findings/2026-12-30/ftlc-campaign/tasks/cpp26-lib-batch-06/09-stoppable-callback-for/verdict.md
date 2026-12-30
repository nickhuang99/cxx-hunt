# 09-stoppable-callback-for — 判定: DIFF

**特性**：stoppable-callback-for / std::stop_callback 构造约束（[stoptoken.concepts]/1、[stopcallback]/3，C++26，P2300R10）
**为什么引入**：C++26 用 stoppable-callback-for 概念约束 stop_callback 的构造函数：
`constructible_from<stop_callback_for_t<Token, CallbackFn>, const Token&, Initializer>`。
对 `CallbackFn = void(*)()`，只有**没有 lambda-capture** 的 lambda 才有到函数指针的转换函数
（[expr.prim.lambda.closure]/7）；`[&]{}` / `[=]{}` 虽零捕获，但**有 capture-default** → 不是 captureless → 不可转换。
**本地文档**：/mnt/sda3/diabloforum/cxx-2026-12-02/stoptoken.concepts.html；/mnt/sda3/diabloforum/cxx-2026-12-02/stopcallback.general.html；
/mnt/sda3/diabloforum/cxx-2026-12-02/expr.prim.lambda.closure.html
**规范**：ISO C++26 [stoptoken.concepts]/1、[stopcallback]/3、[expr.prim.lambda.closure]/7

## 实测（-std=c++26 -O0 三方；完整矩阵见 result.txt）
| 编译器 | compile rc | run rc | stdout md5 | stdout |
|---|---|---|---|---|
| gcc 16.2.0 | 0 | 0 | `1bab4e0f474c842ca6ccece5fd6559ec` | `scb_from_capture_default=0 scb_from_captureless=1` |
| clang 23.1.7（gcc16 头） | 0 | 0 | `1bab4e0f474c842ca6ccece5fd6559ec` | 同上 |
| clang 23.1.7（libstdc++11 头，参照） | 0 | 0 | `1bab4e0f474c842ca6ccece5fd6559ec` | 同上 |
| ftlc 0.5.5 | 0 | 0 | `fecdd99811a792f46a9d451bd4c42bb5` | `scb_from_capture_default=1 scb_from_captureless=1` |

- `std::constructible_from<std::stop_callback<void(*)()>, const std::stop_token&, [&]{}>`：
  gcc=clang=**false**，ftlc=**true** → gcc=clang != ftlc → **DIFF**。
- 最小复现 `min/repro.cpp`：`void (*fp)() = [&]{};` gcc/clang 拒（cannot convert lambda to function pointer），ftlc cc=0。
- 诊断探针 `probe_is_convertible.cpp`：`[&]{}` 和 `[=]{}` 的 `is_convertible_v<..., void(*)()>`，三方 libstdc++ 给 0，**ftlc 给 1**（`[]{}` 给 1 正确；`[&x]{}`/`[x]{}` 给 0 正确）。
- 根因（读 ftlc 源码 /tmp/rysana-os-ftlc-04df8fc）：`src/front/sema_funcptr.cpp:824`
  `bool Parser::is_captureless(Type* t) const { return t->is_struct() && t->sd->fields.empty() && t->sd->is_closure; }`
  —— 只看 closure 的**数据成员数**是否为空，不看捕获默认（capture-default）的存在。`[&]{}`/`[=]{}` 零字段 → 被误判为 captureless，
  于是有到函数指针的隐式转换（并且 `std::stop_callback<void(*)()>(t, [&]{})` 也能编译过并运行）。
- 查重 `dedup-search.txt`：GitHub + 本地 1274 issue 快照均无命中 → 新 issue 候选；`issue-draft.md` 已备。
- 备注：`probe_ss_known410.cpp` 里 `static_assert(std::is_same_v<std::inplace_stop_token,...>)` 在 ftlc 下 cc=0
  而 gcc/clang cc=1 —— 这是 static_assert 未求值吞掉未声明名的已知 #410 家族（不是本 DIFF 的一部分）。

**判定：DIFF**（gcc=clang != ftlc；ftlc 把 `[&]{}` / `[=]{}` 零捕获但带 capture-default 的 lambda 误当 captureless；新 issue 候选）
