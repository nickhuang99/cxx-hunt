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
