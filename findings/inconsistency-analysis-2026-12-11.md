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

### ex05 — GCC accepts-invalid（假阴性，真缺陷）★
源码 `[&, &i] {}`，cppreference 明注 `// Error: by-reference capture when by-reference is the default`。
最小用例（去掉其余 OK 行）在 HP 本机实测：`[&, &i]` 单行
- gcc-11.4.0 rc=0（**接受**）、gcc-16.2.0 rc=0（**接受**）
- clang-13.0.1 rc=1、clang-17.0.6 rc=1（**正确拒绝**）

**标准铁证**：ISO `[expr.prim.lambda.capture]/2`（本地 `/mnt/sda3/diabloforum/cxx/expr.prim.lambda.capture.html` 逐字）：
> "If a lambda-capture includes a capture-default that is `&`, no identifier in a simple-capture of that lambda-capture shall be preceded by `&`."

故 `[&, &i]` ill-formed，cppreference 标注对，**GCC 两版均漏诊断 = accepts-invalid**。
这是本轮最有价值的发现：operator 所说的"不一致是 bug 源头"在此坐实。
- 尚需做：查 GCC Bugzilla 是否已有该 bug（按 reporter 列表/关键词）；若无，备材料上报。
- 复算：`g++ -std=c++20 -fsyntax-only` 编 `[&, &i]` 单行。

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
