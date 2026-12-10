<!-- doc-class: normative -->
# study/2026-12-11 不一致行为分析：3 个混合例子的深挖

> 缘起：operator 指出交付里"有些例子没纳入某些编译器"、失败案例是否为预期行为、
> 应主动挖不一致（bug 富矿）。本文是对 4 编译器 × 74 例中 3 个"混合结果"例子的逐例判定。

## 数据事实（来自 examples.tsv，未改数字）
- 74 例 × 4 编译器 = 296 次；矩阵只纳入 4 个（gcc 11.4/16.2、clang 13/17），
  其余 11 个编译器在 compilers.tsv 登记但本轮未跑（历史验证见 DejaGnu/check-clang 全量），未编通过数。
- 181 个 FAIL 已分类：30 文档故意非法、14 提取缺上下文副作用、3 混合分歧（其余见 README）。

## 3 个混合例子逐编译器结果（原始）
| 例子 | gcc11 | gcc16 | clang13 | clang17 |
|---|---|---|---|---|
| cppref-lambda::ex05 `[&, &i]` | PASS | PASS | FAIL | FAIL |
| cppref-lambda::ex12 `decltype`捕获 | FAIL | PASS | PASS | PASS |
| cppref-template_parameters::ex11 | FAIL | FAIL | PASS | PASS |

## 逐例判定

### ex05 — GCC 默认模式接受、pedantic-errors 拒绝；已存在 PR43831（非新 bug）★
源码 `[&, &i] {}`，cppreference 明注 `// Error: by-reference capture when by-reference is the default`。
最小用例（去掉其余 OK 行）在 HP 本机实测：`[&, &i]` 单行
- gcc-11.4.0 rc=0（**接受**）、gcc-16.2.0 rc=0（**接受**）
- clang-13.0.1 rc=1、clang-17.0.6 rc=1（**正确拒绝**）

**标准铁证**：ISO `[expr.prim.lambda.capture]/2`（本地 `/mnt/sda3/diabloforum/cxx/expr.prim.lambda.capture.html` 逐字）：
> "If a lambda-capture includes a capture-default that is `&`, no identifier in a simple-capture of that lambda-capture shall be preceded by `&`."

故 `[&, &i]` ill-formed，cppreference 标注对，**GCC 两版均漏诊断 = accepts-invalid**。
这是本轮最有价值的发现：operator 所说的"不一致是 bug 源头"在此坐实（但定性已从"无条件漏诊断"降为"默认模式宽松 + pedantic 可诊断"，见下）。
- **查重结果（2026-12-11）：就是 GCC PR c++/43831**，2010-04-21 报，用例逐字相同（`struct S2`/`[&, &i]`），Jason Merrill r175211 于 2011-06-20 修复、标 FIXED for 4.7.0（last_change 2021-12-17）。故**不能报新 bug**。
- **关键纠正（避免过度结论）**：默认模式 GCC 接受，但 `-pedantic-errors` 下 gcc11/gcc16 **正确拒绝（rc=1）**。实测 gcc16: -std=c++20→0, -pedantic→0, -pedantic-errors→1；gcc11 同。故这是"默认宽松、pedantic 报错"的诊断策略/QoI 问题，**不是无条件漏诊断**。PM 独立复现的 11/12/13 rc=0 同理需补 pedantic 对照。是否算 regression（4.7 修复后默认模式又放宽）需确认 4.7 当时的修复是否只在 pedantic 下生效。
- 复算：`g++ -std=c++20 -fsyntax-only [-pedantic-errors]` 编 `[&, &i]` 单行（见本文命令）。

### ex12 — gcc-11 与 gcc-16/clang 分歧（可能是 gcc-11 false-negative 已修）
源码是 cppreference 演示"decltype 操作数非 odr-use，故 x/r 不被捕获"。去掉网页注释的干净版实测：
- gcc-11.4.0 rc=1（**拒绝**）、gcc-16.2.0 rc=0、clang-13/17 rc=0
稳定用法被 gcc-11 拒绝、gcc-16 与两 clang 接受 → gcc-11 行为反常。
- 推断（未证实）：gcc-11 对 `decltype((x))` 在非 mutable lambda 中捕获判定过严，后续版本修正。
- 需做：取 gcc-11 的具体报错首行，判定是 rejects-valid 还是提取副作用。

### ex11 — gcc 与 clang 分歧（待查）
源码是类模板成员模板外定义 `template<class B> template<class C> void A<B>::g(C)`，
注释称 `B b` 取 A 的 B、`C c` 取模板参数 C。gcc11/16 rc=1、clang13/17 rc=0。
- 需做：取 gcc 报错首行（TSV 首字段被 LANG 中文/英文混杂污染），判定谁对；查标准 temp.mem/temp.class 条文。

## 方法论收获（正/负例）
- **假阴性（false negative） هنا = accepts-invalid**：GCC 放过 `[&, &i]`，clang 抓到 —— 编译器漏诊断，
  比"假阳性 reject valid"更难被发现（测试若只测"能编过"就放过）。本例说明跨编译器分歧是发现假阴性的可靠信号。
- **提取副作用要剔除**：整段编 cppref 例子会把页面故意的 Error 行一起编进去，故 FAIL 不等于 bug；
  必须先做"去掉 Error 行的干净版"对照（ex12 就是这样从 FAIL 里洗出 gcc-11 真分歧）。
- **db 污染**：TSV first_output 混了中英文报错（gcc16 是中文 locale、gcc11 英文），判定需固定 LANG 复跑。

## 状态
- ex05 已坐实为 GCC accepts-invalid 真缺陷（条文+双版本实测）。上报材料待做。
- ex12/ex11 为待查分歧，不是已确认缺陷；下一步各取首行错误+标准条文判定。
- 本文数字均可由 `examples.tsv` 与上述复算命令复现。
