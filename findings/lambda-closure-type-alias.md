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
| GCC 13.1 / 14.1 / 16.1 | **rc=0**（断言成立） |
| clang 13.0.1 / 14.0.0 / 16.0.0 / 17.0.1 / 18.1.0 / 19.1.0 / 20.1.0 | **rc=1（断言失败）** |

godbolt：https://godbolt.org/z/hf447M185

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

### 4.4 收敛结论

失败只在「**模板别名** + **指向 lambda 闭包类型**」这一组合。三个条件缺一不可：

1. 别名必须是**模板**别名（非模板别名没事 → 4.3）
2. 别名体必须展开成**闭包类型**（否则没事）
3. 必须是**函数模板**的特化（用**类**模板特化时 clang rc=0，实测）

第 3 条是实测出来的反直觉点：

```cpp
template<int N> using LN = decltype([]{});
template<class T> struct S {};
template<> struct S<LN<1>> {};        // clang rc=0 ✅
```

⇒ 限缩在「模板别名 + 闭包类型 + **函数模板**特化」。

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
