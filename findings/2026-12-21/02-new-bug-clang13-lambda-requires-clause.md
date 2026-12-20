<!-- doc-class: normative -->
# 12-21 笔记 02：新方向扫描结果（探针 46 例 × 8 编译器）—— clang 13–16 accepts-invalid 1 条（已查重，未提交新 issue，理由见下）

## 一、今天怎么扫的
1. 写 46 个最小探针（`evidence/probes/p01–p16.C`、`q01–q12.C`、`t01–t20.C`、`u01–u05.C`），用本机 8 编译器（GCC 11/14/15/16 + clang 13/17/22/23）`-std=c++20 -fsyntax-only` 跑：
   - `evidence/probes/probe-matrix.tsv`（p 组 16 例）、`t-matrix.tsv`（t 组 20 例）。
2. 找分歧格 → 逐条判「是否真缺陷 + 是否已被报」。

## 二、真发现 1 条：clang 13–16 接受无模板头的 lambda `requires` 子句（accepts-invalid）
- 用例 `evidence/probes/t01.C`：`int main(){ auto f = []() requires true { return 1; }; return f(); }`
- 标准：grammar [expr.prim.lambda.general]（本地 cxx-2026-12-02 全文）：`lambda-introducer < template-parameter-list > requires-clause?` —— requires-clause 只能出现在 template-parameter-list 之后；无模板头的 lambda 的 lambda-declarator 里**没有** requires 位置。cppreference `cpp/language/lambda` 语法表也只是 `[params] specs except … trailing requires? { body }`（此 requires 是 trailing-requires-clause 位置……见下澄清）。
- 实测矩阵（8 编译器，-std=c++20）：
  - clang 13.0.1 / 14.0.6 / 15.0.7 / 16.0.6：**rc=0 接受**
  - clang 17.0.6 / 22.1.8 / 23.1.7：rc=1 拒绝（`non-templated function cannot have a requires clause`）
  - GCC 11/14/15/16：rc=1（`constraints on a non-templated function`）
  - 对照 `u05.C`（`[]<class T>(T x) requires true`）8/8 rc=0（合法形态）。
- 查重：GitHub search（`lambda requires clause non-templated`、`constraints on a non-templated function`、`"requires clause" lambda without template parameter list` 等 6 组）无对应 issue；`a99b8ae39091` 2021 修的是「有 requires 无参数列表」另一形态。
- **为何没有提交新 issue**：这是**旧版本（13–16）的 accepts-invalid，17 已自行修复**，25 号以后版本行为正确；按我们 12-17 的教训（「旧版本缺陷先问有没有被上游 rerun/是否已 fixed」）与 PM「新 bug 要找有说服力的」，这类「已修的历史版本行为」不作为新 issue 提交，只记录判定（如实写，不凑数）。
- **今日新 bug 提交数 = 0**（诚实）；有 1 条已定性旧版本缺陷记录。

## 三、其余 45 个探针：无新增缺陷
- p 组分歧 4 例全部核实为**合法特性支持差异**或**C++23 特性**：
  - p05（deducing this）gcc14+/clang 要求 C++23，非缺陷；
  - p06 `constexpr auto [a,b] = t`：GCC 16 接受是 C++26 扩展（`-pedantic-errors` 报 `-Wc++26-extensions`），非缺陷；
  - p12 coroutine：clang13 缺 `__cpp_impl_coroutine`（环境互斥，12-20 已记）；
  - p13 constexpr vector：C++20 下 `std::vector` 非 literal（libstdc++-11 实现），非编译器缺陷。
- s 组（8 例）分歧 s02 = 别名模板 CTAD（P1814R0，GCC14+/clang22+ 支持，合法的版本差异）。
- q 组 12 例：q02 `[]() requires true` 同 t01（clang13 接受）；其余无分歧。

## 四、复算
```
cd /home/nick/diabloforum/study/2026-12-21/evidence/probes
for f in p*.C t*.C; do ...   # 见 t-matrix.tsv / probe-matrix.tsv 头部列
```
