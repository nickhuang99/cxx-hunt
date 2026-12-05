# 你那 40 个 GCC bug —— 现在的真实状态

**取证时间**：2026-12-05
**工具**：GCC 16.2.0（自建，`/mnt/sda1/gccdev/install`）、系统 GCC 11.4.0、Clang 13.0.1
**数据源**：`https://gcc.gnu.org/bugzilla/rest/bug/<id>`（REST 接口可用；`show_bug.cgi` 网页被 Anubis 拦）

## 一、总账（40 个 bug 全部查得）

| 状态 | 数量 | 含义 |
|---|---|---|
| RESOLVED / FIXED | 17 | 真的修了 |
| RESOLVED / DUPLICATE | 5 | 并入别的 bug，那个修了 |
| RESOLVED / WORKSFORME | 1 | 复现不出来 |
| RESOLVED / INVALID | 2 | 判定不是 bug |
| **NEW** | **10** | **仍未修复** |
| UNCONFIRMED | 3 | 没人确认过 |
| SUSPENDED | 2 | 挂起 |

**结论：40 个里 25 个已结案，15 个没结（10 NEW + 3 UNCONFIRMED + 2 SUSPENDED）。**

## 二、仍未修复的 10 个（含摘要原文）

| PR | 关键词 | 摘要 |
|---|---|---|
| 91262 | rejects-valid | using template type parameter after typename |
| 94501 | rejects-valid | arrays are not decaying to pointers in variadic function t... |
| 99505 | c++-lambda, ice-on-invalid-code | ICE Segmentation fault when decltype lambda in parameter list |
| **102624** | c++-lambda, **ice-on-valid-code** | testcase lambda-uneval11.C causes cc1plus segment fault |
| **102721** | c++-lambda, rejects-valid | out-of-line member function definition fails to allow lambda in unevaluated-context of new feature in c++20 |
| 102728 | c++-lambda, rejects-valid | requires statement fails to recognize lambda in unevaluated context |
| 104091 | diagnostic | -std=c++20 causing meaningless error message "'auto' not allowed in alias declaration" |
| 104113 | diagnostic, FIXME | invalid template argument causes the type to become int which confuses the rest of the diagnostic |
| 104255 | rejects-valid | parsing function signature fails when it uses a function p... |
| **107430** | c++-lambda, **meta-bug** | **[meta-bug] lambda in decltype（挂 77 个依赖 bug）** |

三个 UNCONFIRMED：102235、102410、104358。两个 SUSPENDED：49051、51851。

## 三、PR102721：我在 gcc 16.2 上复现成功（15 年未修）

这是十个里最硬的一个 —— 它是**功能缺失**（标准要求接受，gcc 拒绝），不是诊断质量问题。

### 最小复现（与 Bugzilla comment #2 Pinski 的归约逐字一致）

```cpp
template<class T> struct A { void foo(const T){} };
template<> void A<decltype(+[]{})>::foo(const decltype(+[]{})) {}
int main(){}
```

gcc 16.2.0 输出：

```
错误： ambiguating new declaration of 'void A<void (*)()>::foo(void (*)())'
 附注： old declaration 'void A<T>::foo(T) [with T = void (*)()]'
```

三方对照（`-std=c++20 -fsyntax-only`）：

| 用例 | gcc 16.2 | gcc 11.4 | clang 13 |
|---|---|---|---|
| PR102721 原始用例（`decltype(+[]{})[3]`） | 1 | 1 | **0** |
| Pinski 归约版（上面这段） | 1 | 1 | **0** |

### 根因

`decltype(+[]{})` 在两处出现时 gcc 认为是**两个不同的闭包类型**，于是
`A<decltype(+[]{})>` 与参数 `const decltype(+[]{})` 被解析成不同的类型，
特化成员定义无法与主模板的隐式声明配对 → "ambiguating new declaration"。

注：**不是 const 丢失**。我专门验证过 `const decltype(+[]{})` 仍是 const
类型（`IsConst<const L>::v == true`）；gcc 诊断里打印成 `void(*)()` 是因为
函数参数类型的顶层 cv 本来就会被剥掉，属正常打印。

### 三种可用变通（全部在 gcc 16.2 上验过，三方都通过）

| 变通 | 写法 |
|---|---|
| C1 改用自由函数模板 | `template<class T> void foo(const T){}` + `template<> void foo<decltype(+[]{})>(const decltype(+[]{})) {}` |
| C2 普通类 + 模板成员 | `struct A{ template<class T> void foo(const T){} };` + `template<> void A::foo<decltype(+[]{})>(const decltype(+[]{})) {}` |
| C3 用 `using` 别名 | `using L = decltype(+[]{});` + `template<> void A<L>::foo(const L) {}` |

（C1/C2 出自你 2021-10-13 的 comment #4/#5；C3 是我实测补充的。）

## 四、Bugzilla 标记 FIXED 的，抽查确认真的修了

| PR | 判据 | gcc16 结果 |
|---|---|---|
| 104548 | alias template id of lambda in unevaluated context | 通过 ✓ |
| 92707 | type alias on type alias on lambda | 通过 ✓ |

## 五、一处需要纠正的判断

**PR104537** 在 Bugzilla 是 `RESOLVED/FIXED`，但实测 gcc16 **接受**、clang13 **拒绝** ——
这是 clang 的问题，不是 gcc 的。凡遇三方分歧，方向要按标准判，不能只看"谁报错"。

## 六、证据文件位置

- 40 个 bug 的原始 JSON：`/mnt/sda1/gccdev/hunt/bugz/*.json`
- 判定脚本：`/mnt/sda1/gccdev/hunt/verdict.py`
- 复现用例：`/mnt/sda1/gccdev/hunt/final/`（a0_original.C, a1_pinski.C, c1/c2/c3）
- PR102721 全部 6 条评论原文：`/mnt/sda1/gccdev/hunt/bugz/c102721.json`
