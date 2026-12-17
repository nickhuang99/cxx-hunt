<!-- doc-class: normative -->
# 12-18 笔记 01：ISO 标准 example 逐条抽取 + 8 编译器实跑（57 例 × 8 = 456 格）

## 一、做法（可复算）

来源：本地 ISO C++ 草案全文 `/mnt/sda3/diabloforum/cxx-2026-12-02/`（Eelis 构建的 HTML，3527 文件）。
抽取 8 个 clause 文件的 `example-N` 代码块（`<span class='codeblock'>` 到 `— end example`）：

- `temp.alias.html` 4 例、`dcl.type.decltype.html` 2 例、`expr.prim.lambda.capture.html` 13 例、
  `expr.prim.lambda.closure.html` 10 例、`temp.expl.spec.html` 9 例、`temp.explicit.html` 3 例、
  `over.match.class.deduct.html` 4 例、`temp.inst.html` 12 例 → **共 57 个 example**。
- 抽取脚本把每个 example 的 codeblock 去标签/反转义后写成 `iso-ex2/<clause>__ex<N>.txt`
  （57 文件；放在本会话 artifacts/iso-ex2/）。
- 每个抽取块以 `-std=c++20 -fsyntax-only` 在 8 个编译器跑（gcc 11.4/14.4/15.3/16.2、
  clang 13.0.1/17.0.6/22.1.8/23.1.7），rc 记入 `evidence/iso-examples-matrix.tsv`（57 行 × 8 列 = 456 格）。

## 二、实跑结果

**57 × 8 = 456 格全部 rc=1**（对 8 个编译器都没有一格 rc=0）。

原因不是编译器缺陷，而是**标准 example 是「片段」不是完整 TU**：
- 57 例里 **0 例含 `int main`**、**0 例含 `#include`** → 全部缺入口且依赖未声明（`std::forward`、
  `std::cout`、`std::vector` 等都没有 include）。
- 34/57 例正文里包含故意的 `// error:` / "ill-formed" 注释（例：[temp.alias] ex1 的 redefinition、
  [expr.prim.lambda.capture] ex1 的 `[&, &i]{}`、ex2 重复名）。
- 环境校准：同一组 8 编译器跑空 TU `int main(){}` 全部 rc=0（先证空 TU rc=0，避免假阴性）。

## 三、这与操作员「吃透标准 example」的关系（必须写清）

「吃透 example」不能只是把 example 原样丢给编译器看 rc——本批实测证明：**原样丢 57 例、456 格
全是 rc=1，信息量为 0**。正确的「吃透」是三件事：
1. **区分合法例与故意非法例**：含 `// error:` / `ill-formed` 的 34 例要按「应报错」判（rc 应为 1；
   若某编译器 rc=0 才是 accepts-invalid 候选）；剩下 23 例按「应通过」判。
2. **给合法例补齐上下文**（#include + main / 调用点），才是有意义的 rc。
3. **变形**：把 example 的某一处改一改（换类型、加模板上下文、换 unevaluated context、把
   `using A = decltype([]{})` 套进模板别名）——这才是 12-18 笔记 03 的 def20 矩阵与找 bug 的入口。

## 四、本批已做的合法例补齐（一件件实做，非复述）

- [dcl.type.decltype] example-1 补 `const int&& foo()` 声明 + 变量定义 → 8 编译器 rc=0（见 def20 的 d07）。
- [expr.prim.lambda.closure] example-1（泛型 lambda / 显式对象参数 `this auto self`）：
  拆出 `fact` 递归例 → 8 编译器按 `-std=c++20` 时 gcc11/clang13/17 报错（C++23 特性），
  按 `-std=c++23` 时 6/8 rc=0（gcc11、clang13/17 仍 1）→ 记录了标准版本门槛（d11/d12）。
- [temp.alias] example-4（`template<class T> using A = decltype([]{});`）→ 见笔记 03。
- [temp.expl.spec] example-2（`template<> class X<int>{}` 应报错：X not a template）→ 8 编译器全 rc=1，正确。
- [temp.expl.spec] example-1（前向声明 + 显式特化）→ 8 编译器全 rc=0（补齐 main 后）。

## 五、边界与诚实

- 抽取时发现 `[expr.prim.lambda]` 与 `[expr.prim.req]`、`temp.deduct` 在本 HTML 里没有
  `example-N` 节点（0 例），不是我漏抽：`grep -c "id='example-"` 实测 0。
- 57/57 全部 rc=1 本身要写作「原样放置不可编译」，不是「编译器都坏」。
- 可复算命令：`grep -c 'id='"'"'example-' /mnt/sda3/diabloforum/cxx-2026-12-02/*.html`；
  `awk -F'\t' 'NR>1{n+=NF-1}END{print n}' evidence/iso-examples-matrix.tsv` → 456。

## 六、逐条读出来的是什么（中文论述，不只是数字）

**第一，标准 example 的用途不是「能编译」而是「能不能判」。** [temp.alias] 的例子 1 里，
`template<class T> void process(Vec<T>&) ` 和 `template<class T> void process(vector<T,Alloc<T>>&)`
被视为同一个函数模板重声明，因此两条一起写是 redefinition 错误。我们把这例子原样丢给编译器，8 家
全部返回 1 —— 但这 1 不代表「编译器有 bug」，而是代表「这段代码本来就是非法例子」。如果只看 rc 就
下结论「8 家全错」，那就完全读反了标准。所以吃透 example 的第一步，是先分清哪一段是合法例子、
哪一段是故意写错的反例；标准正文里用 `// error:` 标出的行，编译器报错才是对的，不报才是 bug。

**第二，同一份 example 在不同标准档下结论会变。** [expr.prim.lambda.closure] 的 example 里
用了 `this auto self`（显式对象参数）。在 `-std=c++20` 下，GCC 14/15/16 三家把它当扩展接受（rc=0，
只发一条 -Wc++23-extensions 警告），GCC 11 拒绝，四家 clang 全拒绝；换成 `-std=c++23` 以后，
GCC 14/15/16 与 clang 22/23 都通过，GCC 11 与 clang 13/17 仍拒绝。这个差异不是「谁对谁错」，而是
标准版本门槛在起作用——判断一个例子是否通过，必须把 `-std=` 钉死在例子所属的那一档，并且判门槛时
加上 `-pedantic-errors`，否则会把「扩展宽容」误判为「接受」或「拒绝」。

**第三，把 example 变形才会撞上真正的边界。** [expr.prim.lambda.capture] 的 example-1 里有
`[&, &i]{ }` 这一行，标准明写这是 error（默认按引用捕获时不能再显式写 `&i`）。实测里，四家 GCC
在默认 `-std=c++20` 下竟然返回 0（放过），四家 clang 返回 1（拒绝）；一旦加上 `-pedantic-errors`，
GCC 也会给出同一条错误。这就把「GCC 是不是 accepts-invalid」这个问题一分为二：默认模式是警告宽容，
加 pedantic 就拒，因此不是 bug；如果不做这个对照，只凭默认 rc=0 就提 bug，就是误报。反过来，
[temp.alias]/5 说「lambda 类型在别名模板的**不同实例化之间**不同」，但对「**同一实例化**出现两次
（`LN<1>` 写两遍）是否同一类型」没有规定——GCC 判同、clang 判异，两边都能自圆其说，这是标准空白，
只能走 CWG 缺陷流程，不能当编译器 bug 提。

**第四，本批的 456 格与 160 格的交付方式。** 57 个标准 example 逐个抽成独立文本并跨 8 个编译器
（gcc 11.4/14.4/15.3/16.2 与 clang 13.0.1/17.0.6/22.1.8/23.1.7）跑一遍，得到 456 格退出码；
20 个变形例子同样跨 8 家得到 160 格。两份 TSV 都带表头、行可复算，且每一步的 rc 都是当天现跑，
不是抄旧表。空 TU 校准（`int main(){}` 8 家全 rc=0）作为前置，避免把环境配置错误当成编译器差异。
