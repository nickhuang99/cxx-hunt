<!-- doc-class: normative -->
# Bugzilla 128612 实操判读 —— 从"查最新 bug"入手的学习练习

**日期**：2026-12-08
**背景**：operator 指引"check the newest bugs in bugzilla can give you a practice chance to learn"。
本文件是一次完整的 learn→discover→confirm 练习记录，不是已提交上游的报告。

## 一、bug 来源与定位方法（含踩坑）

- 目标：https://gcc.gnu.org/bugzilla/show_bug.cgi?id=128612
- 标题："compiler rejects valid alias-declaration with defining-type-id of decltype(lambda-expression)"
- 状态 UNCONFIRMED，2026-11-11 由 irvsrc@gmail.com 报，component=c++，severity=normal
- **查最新 bug 的 REST 踩坑**（重要，下次复用）：
  - GCC Bugzilla REST 的 `order=creation_time DESC` / `creation_time_gt` / `-creation_time` **全部被忽略**，
    始终按 id 升序返回前 N 条（拿到的是 2000 年的老 bug）
  - 正确做法：①单条 `rest/bug/<id>` 探测最大 id（当前 ~129000 / 2026-11）；
    ②用 `quicksearch=<关键词>&bug_status=NEW` 按内容找（本次就是这么命中 128612 的）
  - quicksearch "lambda alias template" → 19 条命中，含 128612 / 127059 / 126828 等一批 2026 年新 bug

## 二、原始用例（bug 报告者给出）

```cpp
template<typename t>
struct type {
    using ty = decltype([] { return 0; }());   // GCC: invalid use of 'auto'
    template<ty v>
    auto static fn() { return v; }
};
auto main() -> int { return type<int>::fn<10>(); }
```

## 三、编译器矩阵（实测，14 编译器中的 8 个）

| 编译器 | rc | 行为 |
|---|---|---|
| GCC 11.4 | 1 | `fn is not a member`（不同错误） |
| GCC 14.4 | 1 | `fn is not a member` |
| GCC 15.3 | 1 | `invalid use of 'auto'`（bug 描述的错误） |
| GCC 16.2 | 1 | `invalid use of 'auto'` |
| clang 13/17/20/23 | **0** | 全部接受 |

**结论**：clang 全版本接受、GCC 全版本拒绝，是真正的编译器分歧；GCC 内部还分两代错误行为
（11/14 报 member not found，15/16 报 invalid use of auto）——说明 15 代改过诊断路径但没修好。

## 四、二分法缩小触发条件（最小样本原则）

| 变体 | 关键差异 | GCC16 rc |
|---|---|---|
| `simple.C` | 去掉模板：`using ty = decltype([]{return 0;}());` | **0** |
| `tpl-nocall.C` | 模板里 decltype(lambda)，**不调用** | **0** |
| `tpl-call-nontp.C` | 模板里 decltype(lambda())，调用但**不作 NTTP** | **0** |
| `nontpl-member-tpl.C` | 非模板类 + 成员模板作 NTTP | **0** |
| 原始 `min.C` | 模板类 + alias=lambda 调用 + **用作 NTTP** | **1** |

**触发条件 = 四者合取**：`模板类` × `alias = decltype(lambda 调用)` × `用作 NTTP` × (模板实例化)。
单独任一或三者都不触发。

## 五、根因假设（标注为推断，未 bisect）

NTTP 要求常量表达式，可能触发 GCC 对 lambda deduced return type（`auto`）的额外求值路径；
在模板实例化时重解析 `decltype([]{return 0;}())`，此时 lambda 的 deduced return 尚未定型，
GCC 误报 "invalid use of auto"。clang 的模板实例化路径保留了推导结果故接受。
**谁对**：按 C++20 P0315R4，lambda 可出现在 unevaluated operand，`[](){return 0;}()` 类型是 int，
clang 接受合理，GCC 拒绝疑似 rejects-valid bug。但标准条文需进一步逐字核对（见下）。

## 六、方法与经验（本次练习的真正收获）

1. **查最新 bug 的正确姿势**：REST 排序参数全被忽略 → 用单条探测 + quicksearch，已固化在第一节
2. **二分法极其有效**：5 个变体把"模板+lambda+alias"缩小到四者合取，NTTP 是关键一环
3. **先证空 TU rc=0**：simple.C 全通过才确认不是环境问题（第三次实践这条规矩，这次一次过）
4. **版本分歧本身是线索**：GCC 11/14 vs 15/16 错误不同 → 15 代改过诊断路径，可从 git log 追

## 七、下一步（未做，诚实标注）

- [ ] 逐字核对本地 bible `[expr.prim.lambda]` / `[temp.arg.nontype]` 条文，确认 rejects-valid 定性
- [ ] 若确认，可在 128612 下补一条评论（贡献矩阵 + 二分结果）——这是"提交"环节的新练习
- [ ] 注意：本 bug 与 99505/102624（都是 ICE）不同，本例是 rejects-valid，勿混淆

---

## 八、N6 条文核对（2026-12-08 补充，确认 rejects-valid 定性）

operator 指引"check newest bugs 是入门学习、检验之前工作"后，按 WORKPLAN N6 逐字核对本地 bible：

### 8.1 lambda 在 unevaluated operand 的合法性

- 查 `/mnt/sda3/diabloforum/cxx/expr.prim.lambda.general.html`（现行标准草案）：
  **没有** "A lambda-expression shall not appear in an unevaluated operand" 这条限制。
  C++20 的 P0315R4 已移除该禁止——`decltype([]{return 0;}())` 在 unevaluated 上下文合法。
- 实测佐证：`simple.C`（去掉模板的 `using ty = decltype([]{return 0;}());`）GCC11/16、clang13 全 rc=0。
  所以 bug 不是"lambda 在 decltype 里非法"，而是**模板实例化 + NTTP 路径下 GCC 的额外误判**。

### 8.2 NTTP 的常量表达式要求

- `[temp.arg.nontype]`（`/mnt/sda3/diabloforum/cxx/temp.arg.nontype.html`）原文：
  "If T is not a class type and A is not a braced-init-list, A shall be a **converted constant expression**
  ([expr.const]) of type T"
- 结合 8.1：`decltype([]{return 0;}())` 的类型是 int，`fn<10>()` 的实参 10 是整型常量表达式，
  满足 `[temp.arg.nontype]`。整个用例合法 → **GCC 拒绝是 rejects-valid**。

### 8.3 定性结论

- **确认 rejects-valid**（与官方 keyword 一致：128612 虽 UNCONFIRMED，但标题即 "rejects valid alias-declaration"）
- clang 13/17/20/23 全接受、GCC 11/14/15/16 全拒绝的分歧，标准站在 clang 一边。
- 根因假设（仍是推断，未 bisect）：NTTP 要求常量表达式，触发 GCC 对 lambda deduced return (`auto`)
  的额外求值；模板实例化重解析 `decltype([]{return 0;}())` 时 deduced return 尚未定型，
  GCC 误报 "invalid use of auto"。

### 8.4 是否补评论

- 该 bug 由 irvsrc@gmail.com 2026-11-11 报告，UNCONFIRMED，至今 0 人响应（仅报告者 1 条评论）。
- 我可补一条评论，贡献：8 编译器矩阵 + 5 变体二分（NTTP 是关键）+ 条文定性，帮 maintainer 确认。
- **已提交 ✅ 2026-12-09T01:40:10Z**：REST 回读评论 1→2，我的 1843 字符完整
  （矩阵/条文/推断标注全在），bug last_change 同步更新。这是第四份上游提交，
  且是"查官方最新 bug → 学习 → 实测 → 提交"完整闭环的第一例。

### 8.5 登录踩坑（更新记忆 id=616）

GCC Bugzilla 登录有个未记录的坑：**需要两次 GET**。第一次 GET `index.cgi?GoAheadAndLogIn=1`
只建立 `Bugzilla_login_request_cookie`，此时 login form 的 `Bugzilla_login_token` 为空；
必须带同一 cookie jar **再 GET 一次**，token 才非空（54 字符）。直接拿空 token POST 必
"unable to trust"。另注意页面有两个 token 字段（login form 的 `Bugzilla_login_token`
vs forgot-password 的 `name="token"`），别取错。已更新记忆 id=616。
