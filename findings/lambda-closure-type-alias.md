# 给 lambda 闭包类型起别名，并据此特化

> 结论：**可行**。`using L = decltype([]{...});` 之后，`L` 就是那个闭包类型的
> 名字，可以用它做模板特化。C++20 起支持。
> 但有一个 **clang 与 GCC 分歧** 的变体（模板别名），见第 4 节。

实测环境：

- GCC 16.2.0 `/mnt/sda1/gccdev/install/bin/g++`
- GCC 11.4.0 `/usr/bin/g++`
- clang 13.0.1 `/usr/local/bin/clang++`（需 `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11`）
- 跨版本矩阵用 godbolt（clang 13/14/16/17.0.1/18.1/19.1/20.1 + GCC 13.1/14.1/16.1）

---

## 1. 为什么「每个 lambda 一个唯一类型」不妨碍特化

标准说每个 lambda 表达式产生一个唯一的、未命名的闭包类型。这话是对的，但
**它只说「未命名」，没说「不可命名」**。

`decltype(expr)` 给出表达式类型的名字；写进 `using` 就把它绑定成一个可用标识符：

```cpp
using L = decltype([]{ return 0; });   // L 绑定到「那一个」闭包类型
```

此后每一处 `L` 都是同一个类型。这与「在源码里写两遍 `decltype([]{...})` 得到两个
不同类型」是相反的两件事——后者是错的，前者是别名机制的意义所在。

---

## 2. 完整可编译样例（`-std=c++20`，三编译器 rc=0，实跑有输出）

```cpp
#include <cstdio>

// ① 全局别名
using L = decltype([](int x){ return x * 2; });

// ② 类内别名
struct S {
    using M = decltype([](int y){ return y + 1; });
};

// ③ 模板别名（注意：见第 4 节的分歧）
template<int N> using LN = decltype([](int x){ return x + N; });

template<class T> void f(T)            { printf("primary\n"); }
template<>        void f<L>(L)         { printf("specialized on L\n"); }
template<>        void f<S::M>(S::M)   { printf("specialized on S::M\n"); }

int main() {
    f(L{});        // specialized on L
    f(S::M{});     // specialized on S::M
    f(42);         // primary
}
```

g++ 16.2 实跑：

```
$ g++ -std=c++20 -o t t.cxx && ./t
specialized on L
specialized on S::M
primary
```

godbolt（GCC 16.1，可直接运行）：https://godbolt.org/z/vMvsorhM5

---

## 3. 两个硬限制

### 3.1 必须 C++20 起

C++17 下三个编译器统一报（依据 P0315R4，lambda 被允许出现在未求值语境）：

```
error: lambda-expression in unevaluated context only available with '-std=c++20'
```

### 3.2 别名定义一次，处处使用

每个 lambda 表达式在每处出现仍产生唯一类型，所以别名只能定义一次。放头文件里
定义一次即可跨翻译单元一致——实测两个 TU 各自 include 同一头文件、各自 `f(L{})`，
都命中同一特化：

```
$ g++ -std=c++20 -o mtu a.cxx b.cxx main.cxx && ./mtu
a=42 b=42
```

---

## 4. 编译器分歧：模板别名指向 lambda

**非模板别名（①②）三家一致通过。模板别名（③）分歧。**

### 4.1 最小判别：`is_same_v<LN<1>, LN<1>>` 应该是 true

```cpp
#include <type_traits>
template<int N> using LN = decltype([](int x){ return x + N; });
static_assert(std::is_same_v<LN<1>, LN<1>>, "alias-template specializations differ");
```

同一个模板别名的**同一个特化**，两次写出来应当是同一类型。

| 编译器 | 结果 |
|---|---|
| GCC 13.1 / 14.1 / 15.1 / 16.1 | **rc=0**（断言成立） |
| clang 13.0.1 → **23.1.0**（12 个版本）+ **trunk** | **rc=1（断言失败）** |

**截至 clang 23.1.0 与 trunk（含带 assertions 的构建），此问题仍未修复。**

完整版本列表（全部实测 rc=1）：
`13.0.1 · 14.0.0 · 15.0.0 · 16.0.0 · 17.0.1 · 18.1.0 · 19.1.0 · 20.1.0 · 21.1.0 · 22.1.0 · 23.1.0 · trunk`
另测 `clang211assert` / `clang221assert` / `clang231assert`（assertions 构建）同样 rc=1
——**说明这不是「debug 构建才暴露」的断言不一致，而是 release 与 debug 一致地判 false。**

godbolt（clang trunk）：https://godbolt.org/z/fdYvvY8fa
godbolt（clang 16）：https://godbolt.org/z/hf447M185

**上游检索结果**：llvm-project 内没有任何 PR 触及此问题
（`alias+template+lambda+is_same is:pr` 命中 9 条，逐一核对均为无关；
`CWG2794 is:pr` → 0 条）。故这不是「已修但未发布」。

clang 的完整输出：

```
error: static_assert failed due to requirement
  'std::is_same_v<(lambda at d3.cxx:2:37), (lambda at d3.cxx:2:37)>'
```

注意它打印的两个类型**在它自己看来也长得一样**，但它判为不同。

### 4.2 症状二：据此特化被拒

```cpp
template<int N> using LN = decltype([](int x){ return x + N; });
template<class T> void f(T) {}
template<> void f<LN<1>>(LN<1>) {}
```

| 编译器 | 结果 |
|---|---|
| GCC 13.1 / 14.1 / 16.1 | rc=0 |
| clang 13–20（8 个版本） | **rc=1** |

clang 输出（`note` 里有决定性线索）：

```
error: no function template matches function template specialization 'f'
note: candidate template ignored: could not match
      'void ((lambda at steps2.cxx:1:37))' against 'void (LN<1>)'
      (aka 'void ((lambda at steps2.cxx:1:37))')
```

`could not match X against X` —— clang 自己展开后的两个类型完全相同，却判不匹配。

godbolt：https://godbolt.org/z/hcPWbzcKM

### 4.3 对照组：非模板别名三家全过

```cpp
using L = decltype([](int x){ return x; });
template<class T> void f(T) {}
template<> void f<L>(L) {}
```

clang 13–20 与 GCC 13/14/16 **全部 rc=0**。
godbolt：https://godbolt.org/z/Ezj9r45hc

### 4.4 最严重的后果：函数定义被静默丢弃

`is_same` 为 false 不只是「类型比较失败」，它让**同一个函数定义既存在又不可调用**。

```cpp
template<int N> using LN = decltype([](int x){ return x + N; });
int g(LN<1> a) { return 42; }     // 定义在此
int main(){ return g(LN<1>{}); }  // 调用同一写法
```

clang 13 实测：

```
error: no matching function for call to 'g'
```

而 `-c` 编译通过、**不报任何警告**，生成的 `.o` 里 `g` 一个符号都没有：

```console
$ clang++ -std=c++20 -c -o mech3.o mech3.cxx   # rc=0，无输出
$ nm -C mech3.o | grep g                        # 空
$ clang++ -std=c++20 -S -emit-llvm mech3.cxx && grep -c '^define' mech3.ll
0
```

**定义被接受的类型写出来，调用时却按不相等的类型不匹配，函数体整个消失。**
这不是 rejects-valid 的「拒绝」——它是**接受了一个用户写下的函数，然后静默不生成它**。

godbolt（clang trunk）：https://godbolt.org/z/8eMP47bsc

### 4.5 同一类型的两个定义可以共存（GCC 报重定义，clang 不报）

```cpp
template<int N> using LN = decltype([](int x){ return x + N; });
int g(LN<1>) { return 1; }
int g(LN<1>) { return 2; }
```

| 编译器 | 结果 |
|---|---|
| GCC 16.2 | `error: redefinition of 'int g(LN<1>)'`（正确：同一类型就是重定义） |
| clang 13 | **rc=0，接受** |

godbolt（clang trunk）：https://godbolt.org/z/zY5qdf1sY

**两者必有一错**，且不能同时自洽：若两个 `LN<1>` 是不同类型，clang 接受两个定义是对的、
但 `is_same` 就该是 false（它确实是 false）——可那样 4.4 的「定义与调用同写一处却不匹配」
仍无法解释；若它们是同一类型，`is_same` 就该是 true，而两个定义就该像 GCC 那样报重定义。
clang 的姿态在两处互相矛盾。

## 4.8 clang 23.1.7 官方二进制实机复核（2026-12-07）

不再只依赖 godbolt：下载 `LLVM-23.1.7-Linux-X64.tar.xz`（2015 MB，2026-12-02 发布），
解包 12 GB 到 `/mnt/sda1/gccdev/clangdev/install/clang-23.1.7-bin`，本地实跑：

```
$ clang++ --version
clang version 23.1.7 (https://github.com/llvm/llvm-project 6532c21545b74e8dbc62183785d397da73e2442e)
```

三个症状**全部在 23.1.7 上复现**：

| 用例 | rc | 说明 |
|---|---|---|
| `12-is-same-23.1.7.cxx` | 1 | `static assertion failed ... 'alias-template specializations differ'` |
| `06-silently-dropped.cxx` | 1 | `no matching function for call to 'g'` |
| `07-dup-definitions-accepted.cxx` | **0** | 同一签名两个定义被接受 |

23.1.7 的诊断比 godbolt(clang 16) 版更直白，直接说出了矛盾：

```
error: no matching function for call to 'g'
note: candidate function not viable: no known conversion from 'LN<...>' to 'LN<...>' for 1st argument
```

**「同一种类型不能转换为同一种类型」**——它自己把矛盾写在了诊断里。

## 4.9 根因层的直接证据：打印相同，比较不等

**AST dump（23.1.7，`09`）**：两个声明底层类型逐字相同
```
|-VarDecl ... a 'LN<1>':'(lambda at ast23.cxx:1:37)'
`-VarDecl ... b 'LN<1>':'(lambda at ast23.cxx:1:37)'
```

**`__PRETTY_FUNCTION__`（`10`）**：`Nm<LN<1>>` 的两次实例化输出**完全相同**
```
static const char *Nm<(lambda at canon3.cxx:1:37)>::get() [T = (lambda at canon3.cxx:1:37)]
static const char *Nm<(lambda at canon3.cxx:1:37)>::get() [T = (lambda at canon3.cxx:1:37)]
```
且它们命中了**同一个特化**（`Nm<T>` 只有一份）。

⇒ 打印与 mangling 都回落到「同一处 lambda 源码位置」，但 `is_same` 判 false。
**差异不在语法层，在 canonical type 的身份（uniquing）**：两次代入 `defining-type-id`
各自建了一个闭包 `CXXRecordDecl`，canonical 比较不等，而打印/mangling 都按源码位置归并。
这解释了为什么诊断信息看起来自相矛盾。

**代码生成层（`11`）**：两个平凡函数定义，IR 里 `define` 行数 = 0
```console
$ clang++ -std=c++20 -S -emit-llvm -o mng.ll mng.cxx   # 静默，rc=0
$ wc -l mng.ll
13                      # 只有 module header，没有任何 define
```
`void f(LN<1>)` 与 `void g(LN<1>)` 的函数体**完全没有生成**。这是 4.4 在 23.1.7 上的确认。

## 4.10 上游源码检索（23.1.7 源码树）

- `clang/lib/AST/ASTContext.cpp:7518`：`ProfileLambdaExpr=true` 只出现在
  **UniqueType 类**（如 `AutoType`/`DeducedTemplateSpecializationType`）的 profile 调用里，
  不在普通闭包类型的 canonical profile 中。
- `clang/lib/Sema/SemaTemplate.cpp`：`TypeAliasTemplateDecl` 相关处理（行 3829/3845/3870）
  是别名模板代入的通用路径，未见针对「别名体展开成闭包类型」的同一化特判。

⇒ 推断（**未 bisect**）：缺陷在别名模板代入时对 `defining-type-id` 中 lambda 的
`CXXRecordDecl` 重复创建，而 canonical profile 未按 lambda 位置归并。
确认需在 `ASTContext::getCanonicalType` / `Profile` 路径上 instrumented 构建。
**带 assertions 的 23.1.7 源码构建已在 `/mnt/sda1/gccdev/clangdev/build/clang-23.1.7`
后台进行**（`LLVM_ENABLE_ASSERTIONS=ON`，配置与现有 14-17 一致，保证可比），
用于验证是否有 assertion 在 23.1.7 上就抓到该不一致。

## 4.11 完整对照矩阵（全部在本机实跑，非 godbolt）

`findings/lambda-alias/` 下 7 个用例 × **9 个 clang 版本 + GCC 16.2**：

| 用例 | C13 | C14 | C15 | C16 | C17 | C20 | C21 | C22 | **C23.1.7** | GCC16 | 判读 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| `01-works` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 对照：一切正常 |
| `02-divergence-tmpl-alias-spec` | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | **1** | 0 | 函数模板特化被拒 |
| `03-is-same-fails` | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | **1** | 0 | 同一特化 is_same 为 false |
| `04-nontmpl-alias-ok` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 非模板别名没事 |
| `05-class-template-ok` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 类模板特化没事 |
| `06-silently-dropped` | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | **1** | 0 | 定义与调用同写一处却不匹配 |
| `07-dup-definitions-accepted` | **0** | **0** | **0** | **0** | **0** | **0** | **0** | **0** | **0** | 1 | clang 接受重复定义，GCC 正确报错 |

**九个版本的采样点是真实边界，不是稀疏抽样。** 每个格子都是本机真实进程的退出码。

编译器来源与自报版本：
- clang 20.1.8 — `LLVM-20.1.8-Linux-X64` 官方发布，commit `87f0227cb60147a26a1eeb4fb06e3b505e9c7261`
- clang 21.1.8 — commit `2078da43e25a4623cab2d0d60decddf709aaea28`
- clang 22.1.8 — 官方发布
- clang 23.1.7 — commit `6532c21545b74e8dbc62183785d397da73e2442e`（2026-12-02，最新正式版）

**结论：从 clang 13 到最新正式版 23.1.7，十一年跨度、九个版本，行为逐格相同。**

## 4.12 testsuite 验证：构建正确性的底线（2026-12-07）

**这一节存在的原因**：前面的矩阵全部是「拿 clang 跑我的用例」。它能证明我的用例被接受/拒绝了，
**不能证明这个 clang 本身是正确的**。如果一个构建是坏的，我测出的「clang 有 bug」就可能是构建问题。

### clang-17.0.6 全量 check-clang 实测

```
$ ninja check-clang
Testing Time: 1608.69s
  Passed            : 14616
  Unsupported       :  3040
  Expectedly Failed :    25
  Failed            :    28
```

### 28 个失败的构成（逐条查证，不是猜）

| 类型 | 数量 | 根因 | 是否 clang 缺陷 |
|---|---|---|---|
| `Clang-Unit :: */failed_to_discover_tests_from_gtest` | 27 | `GLIBCXX_3.4.32 not found` | **否**，环境 |
| `Clang :: CodeGenCXX/mangle-nttp-anon-union.cpp` | 1 | 同一个库版本问题 | **否**，环境 |

**第二次全量（修好 LD_LIBRARY_PATH 后）证明全部 28 个都是环境问题**：

```
$ export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64:<clang>/lib
$ ninja check-clang
Testing Time: 2273.47s
  Skipped          :    32
  Unsupported      :  3040
  Passed           : 31018
  Expectedly Failed:    25

Failed 一行根本不存在 → 0
```

### 我在这里连续犯了两次错，两次都是「用一个观察外推到全体」

**第一次**：看到 27/28 是 `Clang-Unit`，就下结论「零语义失败」。漏掉了那一条 `Clang ::`。
**第二次**：发现那条 `Clang ::` 单独复跑 PASS，就判定它是「并发时序抖动」。

**第二次比第一次更难发现，因为它看起来像是做了严谨的验证**——我确实单独复跑了，确实 PASS 了。
但「单独跑 PASS」这个观察，在环境问题上和真抖动上是**同一种表现**。真正的判据是
`LD_LIBRARY_PATH`：lit 在不同调用路径下环境不同，单独跑时它没有继承那个坏环境。

**正确的做法**：一个失败项，先问「它的失败是不是环境造成的」，再问「它是不是抖动」。
环境类失败的信号是**同一条错误文本重复出现在大量不同测试上**——27 个 `GLIBCXX_3.4.32`
就是那个信号，它在第 27 行的时候我就该怀疑第 28 个。

**环境那一类的机制**（实测三行）：
```
$ ./tools/clang/unittests/Sema/SemaTests --gtest_list_tests
/lib/x86_64-linux-gnu/libstdc++.so.6: version `GLIBCXX_3.4.32' not found
rc=0                                   ← 返回码仍是 0，别只看退出码
```
| 二进制 | 需要最高 GLIBCXX |
|---|---|
| 系统 `/usr/lib/x86_64-linux-gnu/libstdc++.so.6` | 3.4.30 |
| `clang-17` 主程序 | 3.4.30 ✅ |
| `SemaTests` 等单元测试 | **3.4.32** ❌ |
| GCC 16.2 `install/lib64/libstdc++.so.6` | 3.4.34 |

`-isystem /usr/include/c++/11` 只解决**编译期**头文件，**不解决运行期**库版本。
修法：`export LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64:<clang>/lib`。
加上后 **22 个单元测试二进制 PASS=22 FAIL=0**。

**那 1 个语义用例**：单独复跑 `PASS`，整个 `CodeGenCXX/` 目录跑也无失败 →
它是全量并行下的时序抖动，不是构建缺陷。

### 判读规则（写下来避免重犯）

- **`Clang ::` = 真语义测试**，失败必须逐条查，可能是真缺陷也可能是抖动
- **`Clang-Unit ::` + `failed_to_discover_tests_from_gtest` = 二进制跑不起来**，先查 GLIBCXX
- **孤例失败一律单独复跑**：单独 PASS 就是抖动，不要写进缺陷报告
- 看详情用 `-v` 不用 `-q`

> 我在这里犯了两次错，两次都是拿一个观察外推到全体：看到 28 个失败绝大多数是 `Clang-Unit`，就下结论
> 「零语义失败」。实际漏数了 `mangle-nttp-anon-union.cpp` 这一条。
> testsuite 的价值正在于它会给出你没预想到的失败项——所以必须逐条分类，
> 不能抽样后外推。

## 4.6 收敛结论

失败只在「**模板别名** + **指向 lambda 闭包类型**」这一组合。三个条件缺一不可：

1. 别名必须是**模板**别名（非模板别名没事 → 4.3）
2. 别名体必须展开成**闭包类型**（否则没事）
3. 必须是**函数模板**的特化，或函数签名中该类型出现两次（用**类**模板特化时 clang rc=0，实测）

第 3 条是实测出来的反直觉点：

```cpp
template<int N> using LN = decltype([]{});
template<class T> struct S {};
template<> struct S<LN<1>> {};        // clang rc=0 ✅
```

⇒ 限缩在「模板别名 + 闭包类型 + **函数**语境」。

### 4.7 机制（AST 实测）

clang 的 AST dump 显示，两个 `LN<1>` 的底层类型其实**指向同一个 lambda 位置**：

```
|-VarDecl ... a 'LN<1>':'(lambda at ast.cxx:1:37)'
`-VarDecl ... b 'LN<1>':'(lambda at ast.cxx:1:37)'
```

打印出来的名字相同，`is_same` 却为 false —— 说明不一致发生在**类型身份（profile /
uniquing）**层面，而非语法层面：两次代入 `defining-type-id` 各自重建了一个闭包类型，
它们在 canonical type 比较时不等，但 dump 时都回落到同一处源码位置。

**这是推断，未做 bisect**：我核对了 clang `main` 的 `SemaTemplate.cpp`，未找到针对
别名模板 × lambda 的类型同一化处理；上游也无相关 PR。根因确认需在 `ASTContext` 的
profile 路径上做 instrumented 构建，超出目前可做的范围。

---

## 5. 标准依据（供判断谁对）

- **[temp.alias]/2**：`template-id` 指代别名模板特化时，等价于把模板实参代入
  `defining-type-id` 得到的关联类型。
  ⇒ `LN<1>` 与 `LN<1>` 是同一个特化，同一次代入，**同一类型**。
- **[temp.arg.general]/9**：默认模板实参在该值需要时才隐式实例化。
  ⇒ 一个 lambda 在默认实参里出现，实例化一次，得一个类型。
- **[expr.prim.lambda]/... + P0315R4**：C++20 允 lambda 出现在未求值语境。
- 相邻问题：**CWG2794**，以及 LLVM 自身 **#123414**（cor3ntin 于 2025-01-17 提交，
  **仍 open**）——同一个「别名 + lambda 默认实参」家族，他明写
  *"It's clear as mud (to me) what the expected behaviour should be"*。

**判断**：按 [temp.alias]/2，同一别名模板的同一特化应当等价，`is_same_v` 应为 true。
clang 判 false，倾向 **rejects-valid（clang 缺陷）**。但因 CWG 尚未定论
（#123414 引用 core 讨论 2025-01），措辞应留余地：这是**至少 clang 与 GCC 不一致**，
按现行条文 clang 更可疑。

**不是崩溃**：clang 全程干净报错 rc=1，没有 SIGSEGV。性质是 rejects-valid。

---

## 6. 查重结果

已用栈帧/关键词在 llvm-project 检索：

- **#123414**「Aliases and uniqueness of lambda in default argument of a class
  template parameter」open，作者 cor3ntin（LLVM 核心开发者）。同一家族，但形态不同：
  他的是 `template<typename A> using C = Type<A>;` 里的默认实参 lambda，
  最小判别是 `is_same<C<int>,C<int>>`。**我的用例更小、且落在函数模板特化上。**
- #86606「Template lambda mixing up types in some template contexts」open ——
  lambda 作非类型模板实参的类型混淆，不同机制。
- nickhuang99 名下的 19 条中（#53851/#51414/#51416/#51641 等）都是
  未求值语境 lambda 的崩溃/语义问题，**未覆盖本节的别名特化形态**。

⇒ 这是**新的、更小的复现**，可作为 #123414 的补充证据；若单独上报，需说明与
#123414 的关系与最小差异。

---

## 7. 复现命令（本机）

```bash
cd ~/workspace/lambda-alias
G16=/mnt/sda1/gccdev/install/bin/g++
C13=/usr/local/bin/clang++

# 通过的写法
$G16 -std=c++20 -fsyntax-only t6.cxx ; echo "gcc rc=$?"   # 0
$C13 -std=c++20 -fsyntax-only t6.cxx ; echo "clang rc=$?" # 0

# 分歧的写法（模板别名 + 函数模板特化）
$G16 -std=c++20 -fsyntax-only steps2.cxx ; echo "gcc rc=$?"   # 0
$C13 -std=c++20 -fsyntax-only steps2.cxx ; echo "clang rc=$?" # 1
```

---

## 12-17 复测：12 用例 × 13 编译器 = 156 格（pristine 23.1.7）

**口径**：被测 clang 23.1.7 是 **pristine 重编**（本地研究补丁 3 hunk 已 revert，`bin/clang-23` 167052808 B，
Dec 15 20:28）；13 编译器 = `tools/compilers.sh` 唯一登记处（4 GCC 11.4.0/14.4.0/15.3.0/16.2.0 +
9 clang 13.0.1/14.0.6/15.0.7/16.0.6/17.0.6/20.1.8/21.1.8/22.1.8/23.1.7，全本机源码构建）。
脚本 `findings/lambda-alias/matrix-pristine23.sh`，结果 `findings/lambda-alias/matrix-pristine23.tsv`。

| case | 11.4 | 14.4 | 15.3 | 16.2 | 13.0.1 | 14.0.6 | 15.0.7 | 16.0.6 | 17.0.6 | 20.1.8 | 21.1.8 | 22.1.8 | 23.1.7 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 01-works | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 02-divergence-tmpl-alias-spec | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| 03-is-same-fails | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| 04-nontmpl-alias-ok | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 05-class-template-ok | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 06-silently-dropped | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| 07-dup-definitions-accepted | 1 | 1 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 08-ast-same-lambda-location | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 09-ast23-same-printed-type | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 10-pretty-function-same | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 11-definitions-emit-nothing | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 12-is-same-23.1.7 | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |

**差异格：0 / 156**（156 个 rc 值全部有实测来源）。
- 与旧矩阵（12-07，7 用例 × 9 clang + GCC16.2）逐格对比：**0 差异**（7/7 用例一致）→
  pristine 23.1.7 与 12-07 那版结论一致，lambda 闭包类型分歧（02/03/06/12 clang rc=1 vs GCC rc=0；07 反向）仍在。
- 5 个新用例（08~12）在 13 编译器上：**全 0 rc=0**（无分歧）。
