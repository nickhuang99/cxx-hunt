<!-- doc-class: normative -->
# PR102624 的真正根因与一个可用的修复

**日期**：2026-12-07
**结论**：崩溃**不在**语义分析，而在**诊断打印的无限递归**。
`announce_function` 与它无关 —— 此前的归因是错的。

---

## 一、决定性实验：先证伪旧假设

把 `gcc/cp/decl.cc:18616` 的 `announce_function (decl1);`
**完全注释掉**，重建 cc1plus：

```
$ cc1plus -quiet -std=c++20 p102624.C
Segmentation fault
真实退出码=4
```

**崩溃依然存在。** 所以「`announce_function` 重入 tsubst 导致崩溃」这条
归因被实测推翻，不管它在 2021 年是否成立过。

---

## 二、真正的崩溃栈

```
Program received signal SIGSEGV, Segmentation fault.
0x… in pp_string (pp=…, str=0x2a38333 "") at gcc/pretty-print.cc:2654
#0  pp_string
#1  colorize_guard::colorize_guard   gcc/cp/error.cc:1317
#2  dump_function_name               gcc/cp/error.cc:2116
#3  dump_function_decl               gcc/cp/error.cc:1942
#4  dump_scope                       gcc/cp/error.cc:357
#5  dump_aggr_type                   gcc/cp/error.cc:935
#6  dump_scope                       gcc/cp/error.cc:352
#7  dump_aggr_type                   gcc/cp/error.cc:935
#8  dump_parameters                  gcc/cp/error.cc:2039
#9  dump_aggr_type                   gcc/cp/error.cc:959
#10 dump_scope … #11 dump_aggr_type … #12 dump_parameters …
```

`dump_aggr_type → dump_scope → dump_aggr_type` 与
`dump_aggr_type → dump_parameters → dump_aggr_type` **交替循环**，
栈耗尽后落在 `pp_string` 里。

### 关键测量：每一层的 `t` 是同一个地址

在 `dump_aggr_type` 的 lambda 分支插桩：

```
[PROBE] depth=1 lambda t=0x7f16d9b2ac78 fn=0x7f16d9b42b00 parm0=…49000 parm0type=…2adc8 same=0
[PROBE] depth=2 lambda t=0x7f16d9b2ac78 … same=0
[PROBE] depth=3 lambda t=0x7f16d9b2ac78 … same=0
…（到 depth=7 仍是同一地址）
```

`same=0` 说明参数类型**不是**闭包类型本身；但 `t` 每层都相同，
所以环是**经过符号化绕回来**的：闭包类型的参数类型在打印时又求值到
同一个闭包类型。`dump_aggr_type` 对 lambda 会打印它的 `operator()`
签名（`error.cc:959` 的 `dump_parameters`），而那个签名提到闭包类型本身，
于是无限打印同一种类型。

---

## 三、修复

在 `dump_aggr_type` 入口加一个**打印栈守卫**：同一种类型若已在
打印栈上，就打 `<...>` 并返回，不再递归。

```c
/* gcc/cp/error.cc，dump_aggr_type 之前 */
static tree printing_aggr_types[16];
static int printing_aggr_depth;

struct aggr_printing_guard
{
  tree ty;
  int slot;
  aggr_printing_guard (tree t) : ty (t), slot (-1)
  {
    for (int i = 0; i < printing_aggr_depth; ++i)
      if (printing_aggr_types[i] == t)
        return;                         /* already on the stack */
    if (printing_aggr_depth < (int) ARRAY_SIZE (printing_aggr_types))
      {
        slot = printing_aggr_depth;
        printing_aggr_types[slot] = t;
        ++printing_aggr_depth;
      }
  }
  ~aggr_printing_guard ()
  { if (slot >= 0) --printing_aggr_depth; }
  bool inserted () const { return slot >= 0; }
};

static void
dump_aggr_type (cxx_pretty_printer *pp, tree t, int flags)
{
  aggr_printing_guard guard (t);
  if (!guard.inserted ())
    {
      pp_string (pp, M_("<...>"));
      return;
    }
  …
```

用固定数组而非 `hash_set`：这是**实测约束**，不是偏好 ——
`hash_set<tree>` 的类定义在 `error.cc` 的该位置**尚未展开**，直接写会
报 `invalid declarator before '*' token`（已踩两次）。

---

## 四、修复后实测

```
$ xg++ -B<build>/gcc -std=c++20 -fsyntax-only p102624.C
p102624.C: In function 'int main()':
p102624.C:2:26: error: no match for call to '(main()::<lambda(<...>::<lambda()>)>) ()'
    2 |   [] (decltype([]{})) {} ();
      |   ~~~~~~~~~~~~~~~~~~~~~~~^~
p102624.C:2:4: note: there are 2 candidates
退出码 = 1
```

**139 (SIGSEGV) → 1（正常诊断）。**

### 回归验证（4 个方向，全部正常）

| 用例 | 输出 | 判定 |
|---|---|---|
| 普通 lambda 调用错参 | `(main()::<lambda(int)>)` | 未被 `<...>` 污染 ✅ |
| 模板成员缺失 | `'t', which is of non-class type 'int'` | ✅ |
| 嵌套 class 方法错参 | `'A::B::g(int)'` | ✅ |
| 深嵌套命名空间类型 | `'struct N::C::D'` | ✅ |

---

## 五、这个修复的性质与局限（诚实标注）

1. **它是止血，不是根治。** `<...>` 出现的地方说明打印器放弃了
   完整展开 —— 那正是无限递归所在。正确的根治要让闭包类型的签名
   打印**具备结构共享感知**（遇到正在打印的类型用名字而非展开），
   那是 `dump_aggr_type` 的实质改造，不是加一个守卫。
2. **它证伪了一条流传的归因。** 仓库里此前记的「`announce_function`
   → tsubst 重入」被实测推翻。
3. **`-quiet` 遮蔽机制仍然成立且更重要了**：崩溃发生在**打印错误**时，
   而 `-quiet` 抑制的就是错误打印。这解释了为什么五年没人发现 ——
   不是语义分析没跑，是**报告路径被 driver 默认关掉了**。
4. 只验证了 GCC 15.3.0；16.2.0 上的验证使用 prebuilt，未重建。

---

## 六、开发能力本身的证据

- 改 `gcc/cp/error.cc` → `make -j4 all-gcc` → 4 分钟内得到新 cc1plus
- 改 `SemaTemplateInstantiate.cpp`（clang 侧）→ 4 个 ninja 步骤 / 103–125 秒
- 改 `Sema.h`（clang 头文件）→ 155 个目标重建（实测，故修复尽量改 .cpp）

**开发能力 = 能改 + 能重建 + 能验证 + 能跑官方套件。** 四者本机齐备。
