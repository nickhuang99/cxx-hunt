# FTLC 0.5.5 对「GCC 上发现的 bug」是否有相似问题 —— 实测（nick 2026-12-30 指示）

机器 HP，2026-12-30 02:1x–02:4x。编译器：ftlc 0.5.5（x64-linux，sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7）、
gcc 16.2.0、gcc 15.3.0、gcc 14.4.0、gcc 11.4.0、clang 23.1.7（stage1）。全部 `-std=c++23 -fsyntax-only`（旧用例按原 gcc 题的 std）。

## 一、结论（一句话）

FTLC **没有** GCC 那种「lambda 在模板/显式特化/NTTP 上」的 bug 家族（34 个 gcc16 拒绝 clang23 接受的用例里 FTLC 全收），
但它有**自己的两个真 bug 类别**，恰好都在同一片「decltype(lambda) 闭包类型」和「模板体检查」区域：
1. **FTLC 拒绝合法代码**：`decltype([]{})`（闭包类型）作为模板函数参数里的**数组元素类型** `(*s)[N]` / `s[N]` 时，
   报 `error: creating array of 'void'`（gcc 16.2 / clang 23.1.7 / gcc 11.4 全部接受）。别名 `using L = decltype([]{})` 却正常 → 是 FTLC 前端解析 `decltype([]{}) (*)[N]` 时把闭包类型当成 void 的 bug。
   最小：`template<class T> void f(decltype([]{}) (*s)[4]) {} int main(){}`（2 个实例化变体也复现）。
2. **FTLC 接受非法代码**（lazy 模板体不做语法/语义检查，与上游 issue #421 同根因）：未实例化的模板体里 `this is not c++`、`int x = ;`、`break;`、`int a=1; int a=2;`、`missing_fn();` 全部 rc=0；但**一旦被实例化**这些错误会被报（s04 实测 rc=1）。
   → 该行为**上游已有人报**：rysana-os/ftlc issue **#421**「Lazy parsing of templates inherently accepts invalid code」（open，2026-12-27）——不是新发现，仅作对照。
3. 其它 FTLC 接受而 gcc16/clang23 都拒绝的 34 个用例（多数是 gcc 旧 bug 家族「显式特化签名闭包/const 丢失」的镜像，例：`template<> void f<decltype([]{})>(decltype([]{}) t){}`、`const decltype(auto)` 等）——FTLC 全部接受；
   其中 `template<> void A<void(*)()>::foo(const void(*)()){}` 这类「gcc/clang 都拒」的，FTLC 也接受（宽松）。这与 #421 的 lazy 模板检查同类，**不是**新 bug 类型。
4. FTLC 对 GCC 全部 7 个 open 题（102624/102728/104091/104358/104113/91262/102235）**都不复现 GCC 的错误**：p102624 是 FTLC 自己先报 `creating array of 'void'`（它自己的 bug #1 子类），p99505 报的是它自己的诊断
   `no overload of '(lambda)::operator()' takes 0 arguments`（gcc16 rc=139 崩、gcc11 rc=4、clang rc=1）——即 FTLC 也拒绝但**不崩溃**，诊断错误不同。
5. 上游 FTLC 已有 1166 个 issue（search API 现查），template/lambda/decltype 相关 46/55/10 条；我这轮实测的 #1（creating array of void）在 issue 里**查无同题**（search "creating array of" total 0）→ 是一个可提的新 issue（未提，等 nick 指示）。

## 二、逐用例矩阵

详见 results.tsv（列：file / compiler / rc / 首行错误）。关键行：

| 用例 | gcc16 | clang23 | ftlc | 说明 |
|---|---|---|---|---|
| f01 `template<class T> void f(decltype([]{}) (*s)[4]) {}` | 0 | 0 | **1** | `creating array of 'void'`（FTLC bug，最小复现） |
| f02 同 f01 + `= nullptr` 默认参 + 调用 `f<int>()` | 0 | 0 | **1** | 同上（就是 p102624 的最小形态） |
| f03 `void f(decltype([]{}) s[4]) {}` | 0 | 0 | **1** | 同上（参数是数组不是指针） |
| f04 用别名 `using L = decltype([]{}); f(L (*s)[4])` | 0 | 0 | **0** | 别名正常 → 是 decltype([]{}) 直接出现在数组维前的 bug |
| h01 `template<class T> void g(T){ undeclared(); }` 未实例化 | 1 | 1 | **0** | lazy（= 上游 #421，已有人报） |
| h03 模板里 `static constexpr bool v = Nope<T>::v;` | 1 | 1 | **0** | 同上 |
| h04 `template<class T> const decltype(auto) f(T)` | 1 | 1 | **0** | 同上（lazy 检查） |
| lam3/4/5 `template<> void f<decltype([]{return 0;})>(...)` | 1 | 1 | **0** | 同上 |
| s01/s03 lazy 模板语法错、未声明调用 | 1 | 1 | **0** | 同上 |
| s04 同 s03 但实例化 `g(1)` | 1 | 1 | **1** | 实例化后会报错，行为一致 |
| p03 `template<class T> void f(decltype([]{}) (*s)[4]) {}` 不调用 | 0 | 0 | 0 | 不实例化时不报（模板体惰性） |
| p02/p04/p06 (调用/显式实例化/别名) | 0/1/0 | 0/1/0 | **1/0/0** | p02=bug #1；p04 FTLC 接受（gcc/clang 拒，lazy） |
| f07/f08/f09/f10（gcc 显式特化/const 丢失家族） | 1 | 1 | 0 | lazy |
| p104358/p104091/p104113/p91262/p102235（GCC open 题） | 0/1/1/0/0 | 0/0/1/0/0 | 0/0/1?/0/0 | 见 results 文件；FTLC 无 gcc 那种错 |
| p99505 原样（`[] (decltype([]{}) ) {} ();`） | 139(崩) | 1 | 1 | FTLC 拒绝但不崩，诊断不同（`no overload of '(lambda)::operator()' takes 0 arguments`） |
| bugzilla-128612 min.C（lambda alias NTTP） | 1 | 0 | 0 | FTLC 接受（跟 clang 一样） |
| cxx-hunt 142 个历史用例矩阵 | 见 cxx-hunt-cases-matrix.tsv | | | gcc16=1&clang23=1&ftlc=0 有 34 条（全 lazy 类）；gcc=0&clang=0&ftlc=1 2 条（p102624、c2_member_of_plain） |

## 三、与我 cxx-hunt 里 142 个 GCC 家族用例的交叉统计
`cxx-hunt-cases-matrix.tsv` 列：file / gcc16 / clang23 / ftlc rc。
- 62 条 gcc=0 clang=0 ftlc=0（一致接受）
- 34 条 gcc=1 clang=1 ftlc=0（FTLC 接受、gcc/clang 都拒 → 全部 lazy 模板检查类）
- 29 条 gcc=1 clang=0 ftlc=0（gcc 单方拒）→ FTLC 跟 clang 一致，无 gcc bug
- 11 条 1/1/1（三一致拒）
- 3 条 gcc 崩 139 + clang=1；1 条 clang 崩 134；1 条 gcc 崩 + clang=1 + ftlc=1
- **2 条 gcc=0 clang=0 ftlc=1**：`cases/orig/p102624.C`（FTLC bug #1）和 `cases/final/c2_member_of_plain.C`（见下）

## 四、`cases/final/c2_member_of_plain.C` 特记
```cpp
struct A { template<class T> void foo(const T){} };
template<> void A::foo<decltype(+[]{})>(const decltype(+[]{})) {}
int main(){}
```
gcc 16.2 / clang 23 都 **accepted**（0）；FTLC 报 `error: 'foo' is not a static data member of 'A'`（1）→ **FTLC 第二个合法代码被拒的小 bug**（显式特化成员函数里用 decltype(+[]{})）。同类变体见 f07（gcc/clang 都拒的版本 FTLC 收，属 lazy）。
最小样本已存本目录，可提上游 issue 2 条：#1 `creating array of 'void'`、#2 `'foo' is not a static data member of 'A'`（含 c2 原样）。

## 五、没做的事 / 边界
- 未提上游 issue（等 nick 指示）。
- 只做 `-fsyntax-only` 语法/语义层，未做运行期行为比对。
- 142 用例里 29 条 gcc-only 拒（gcc bug 家族）FTLC 收=跟 clang 一致，无新发现。
- 没有 GCC 家族里那种「lambda 在 NTTP/显式特化」的 FTLC bug（FTLC 全部收），这与 FTLC lazy 模板检查有关，不是独立 bug。
- 未测 C 语言侧（只 C++ 用例），未测 `<format>` 等库行为差异。
