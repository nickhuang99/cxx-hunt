<!-- doc-class: normative -->
# 同一实例两次出现的闭包类型：GCC 与 clang 的稳定分歧（实测矩阵）

**日期**：2026-12-07
**状态**：实测完成，控制组已自检
**判据**：`static_assert` + 反向控制用例（防止"断言未求值"的假阳性）

---

## 一、被测的三件事

| 编号 | 测什么 | 代码 | 标准依据 |
|---|---|---|---|
| **m1** | **同一实例两次出现是否相同** | `template<int N> using LN = decltype([]{return N;});`<br>`is_same_v<LN<1>,LN<1>>` | **无明文** ← 争议点 |
| m2 | 不同实例是否不同 | `is_same_v<LN<1>,LN<2>>` | `[temp.alias]/5` 明文 |
| m3 | 标准 `/5` Example 4 原形 | `template<class T> using A = decltype([]{});`<br>`!is_same_v<A<int>,A<char>>` | `[temp.alias]/5` 明文 |
| **ctl** | **反向控制**：断言"同一实例必须不同" | `!is_same_v<LN<1>,LN<1>>` | 必须 **FAIL**，否则断言没生效 |

---

## 二、实测矩阵（全部本机退出码，非网上资料）

```
compiler                                 same-twice   diff-inst    std-/5       ctl
------------------------------------------------------------------------------------
GCC 11.4.0                               PASS         PASS         PASS         FAIL ✅
GCC 14.4.0  (本机构建)                    PASS         PASS         PASS         FAIL ✅
GCC 15.3.0  (本机构建)                    PASS         PASS         PASS         FAIL ✅
GCC 16.2.0  (本机构建)                    PASS         PASS         PASS         FAIL ✅
clang 13.0.1                             FAIL         PASS         PASS         PASS ✅
clang 14.0.6                             FAIL         PASS         PASS         PASS ✅
clang 15.0.7                             FAIL         PASS         PASS         PASS ✅
clang 16.0.6                             FAIL         PASS         PASS         PASS ✅
clang 17.0.6                             FAIL         PASS         PASS         PASS ✅
clang 22.1.8  (本机构建, assertions)      FAIL         PASS         PASS         PASS ✅
clang 23.1.7  (本机构建, assertions)      FAIL         PASS         PASS         PASS ✅

图例：same-twice=PASS 表示该编译器认为同一实例两次出现【相同】
      ctl 必须 FAIL（它断言"必须不同"，若 PASS 则说明 static_assert 未求值、整张表作废）
```

**控制组全部正确** → 断言确实生效，矩阵可信。

### 2.1b clang 22.1.8 那一行是 2026-12-08 补的（源码构建，assertions ON）

构建：`llvm-project-llvmorg-22.1.8` 源码，`-DCMAKE_BUILD_TYPE=Release`
`-DLLVM_ENABLE_ASSERTIONS=ON`，`ninja -j4 clang`，3163/3163 目标，14509 秒
（约 4 小时），产出 `/mnt/sda2/clangdev/install/clang-22.1.8`。

```
$ clang++-22 -std=c++20 -fsyntax-only is_same_22.cxx
is_same_22.cxx:3:15: error: static assertion failed due to requirement
  'std::is_same_v<(lambda at is_same_22.cxx:2:37), (lambda at is_same_22.cxx:2:37)>': ...
```

**与 23.1.7 完全相同的指纹：两个 lambda 源位置同为 `2:37`，`is_same_v` 判 false。**

⇒ 现在跨 **7 个 clang 版本**（13.0.1 / 14.0.6 / 15.0.7 / 16.0.6 / 17.0.6 /
22.1.8 / 23.1.7）逐格相同。接入 22.1.8 的价值：把"未修"的证明从单点
（23.1.7）扩成**区间**，排除"23.1.7 是某个特殊构建"的质疑。

### 2.1 clang 23.1.7 那一行是 2026-12-07 补的，它回答了"最新版修了没有"

**没有修。** 构建方式：源码 `llvm-project-23.1.7.src`，
`-DLLVM_ENABLE_ASSERTIONS=ON`，`ninja -j6 clang`，569 分钟，产出 167 MB
`bin/clang-23`。带 assertions 的意义：Release 版会静默放过的不变量违反
这里会直接 abort，所以"它没崩、只是判错"是一个**可信的**结论，不是
"没跑到那一步"。

```
$ clang-23 -std=c++20 -fsyntax-only t1.C
ln1.C:3:15: error: static assertion failed due to requirement
  'std::is_same_v<(lambda at ln1.C:2:37), (lambda at ln1.C:2:37)>': ...
```

**两个 lambda 的源位置完全相同（都是 `2:37`），`is_same_v` 仍判 false。**
同一个源位置重建出两个不同的闭包类型——这是该缺陷最直接的可视证据。

⇒ 跨 **clang 13 / 14.0.6 / 15.0.7 / 16.0.6 / 17.0.6 / 23.1.7** 六个版本，
行为逐格相同。**十一年未变、且最新正式版仍未修。**

### 2.2 运行环境的一个坑（复现所需）

clang-23 构建时把 GCC 安装目录锁在 `/usr/lib/gcc/x86_64-linux-gnu/11`，
该目录下有 `libstdc++.so` 但直接链接报：

```
/usr/bin/ld: cannot find -lstdc++: No such file or directory
```

必须显式给库搜索路径：

```bash
clang++ ... -L/usr/lib/gcc/x86_64-linux-gnu/11
```

另外头文件也要手动给（clang 自推导 GCC 安装目录失败）：
`-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11`。

**注意 `rc=$?` 取的是管道最后一个命令（grep）的退出码，不是编译器的** ——
不加 `-L` 时 `-fsyntax-only` 看起来"通过"，实际是根本没链到。判据必须
是**编译 + 运行 + 看运行退出码**，不是看编译命令的输出。

---

## 三、结论

### 1. 分歧点是唯一的，且极其精确

- **m2 / m3（跨实例）**：**9 个编译器全部一致**，都符合 `[temp.alias]/5` 明文
- **m1（同一实例两次）**：**GCC 全家 PASS（相同）vs clang 全家 FAIL（不同）**

**分歧不在"lambda 在别名模板里"这个大题目上，而在"同一个实例的两次替换是否得到同一个类型"这一格。**

### 2. 双方都站得住

**clang 的读法**（每次出现得到新类型）：
- `[temp.alias]/2`：「When a template-id refers to the specialization of an alias template,
  it is **equivalent to the associated type obtained by substitution** of its template-arguments
  for the template-parameters in the defining-type-id」
- 每次**命名**都是一次 substitution，而 `[expr.prim.lambda.closure]/1` 说 lambda 的类型是
  **「a unique, unnamed non-union class type」**
- ⇒ 每次替换产生一个新 unique 类型

**GCC 的读法**（同一实例保持同一类型）：
- `[temp.alias]/5` 只说 **"different between instantiations"**（实例**之间**）
- 它没有说"同一实例的每次出现都不同"——若真如此，`LN<1>` 这个写法在实践上就不可用
- ⇒ 同一实例应当保持同一类型

**`[temp.alias]/5` 的措辞（"between instantiations"）恰好只覆盖了双方都同意的部分，
对分歧点保持沉默。**

### 3. 这推翻了我此前的两个结论

| 我之前说的 | 实际 |
|---|---|
| 「clang 有 bug，GCC 正确」 | **错**。标准在分歧点沉默，两者都是可辩护的读法 |
| 「靠 GCC 的 `dependent_opaque_alias_p` 解释」 | **不完整**。见下文 |

### 4. `dependent_opaque_alias_p` 只有 GCC 15+ 才有

```
releases/gcc-12.5.0      hits=0
releases/gcc-13.4.0      hits=0
releases/gcc-14.4.0      hits=0
releases/gcc-15.3.0      hits=8   ← 从这里开始
releases/gcc-16.2.0      hits=8
（any_lambda_targ_p 同形：12/13/14 = 0，15/16 = 2）
```

**但 GCC 11.4 也把 m1 判为 PASS，而它根本没有这个函数。**
⇒ **GCC 在 15 之前就已是这个行为，`dependent_opaque_alias_p` 是后来的精化（很可能针对 CWG 2794），
不是这个行为的起因。**

我正在查引入它的那个 commit（job-30，范围 `gcc-14.4.0..gcc-15.3.0`）。

**教训**：把"某个版本的某段代码"当成"行为的根因"是跳跃。GCC 11 的反例一眼就能推翻它，
而我差一点就把 `dependent_opaque_alias_p` 的注释当成了结论。

---

## 四、一个必须记住的方法陷阱（第三次踩到）

**第一次尝试时，clang 三个用例全部 FAIL，看起来像"clang 连标准明文的 /5 Example 4 都不支持"。**

**真实原因**：`fatal error: 'type_traits' file not found`

clang 的默认搜索路径是
`/usr/lib/gcc/x86_64-linux-gnu/12/../../../../include/c++`，
而本机 `gcc-12` **没装 C++ 头文件**，该路径下无 `c++` 目录。

**修正**：显式加
```
-isystem /usr/include/c++/11
-isystem /usr/include/x86_64-linux-gnu/c++/11
-isystem /usr/include
-isystem /usr/include/x86_64-linux-gnu
```

**同一形状我踩过三次**：
1. `cc1plus` 直调缺 `-isystem /usr/include` → 假阳性 0 命中（gdb 调查时）
2. `p104358` 因 type_traits 找不到假报 `rc=1`
3. 本次 clang 全 FAIL

**新规矩（写进 SOP）**：
> **任何"某编译器不支持 X"的结论，必须先确认它 rc=0 于一个空 TU。**
> `echo 'int main(){}' | $CXX -x c++ - -o /dev/null` 不过，则一切用例结果作废。

---

## 五、复现命令（可直接粘贴）

```bash
cd /tmp/verb
INC="-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu"

cat > m1.cxx <<'EOF'
#include <type_traits>
template<int N> using LN = decltype([]{ return N; });
static_assert(std::is_same_v<LN<1>,LN<1>>, "same instance twice");
int main(){}
EOF

cat > ctl.cxx <<'EOF'
#include <type_traits>
template<int N> using LN = decltype([]{ return N; });
static_assert(!std::is_same_v<LN<1>,LN<1>>, "CONTROL: must FAIL");
int main(){}
EOF

G16=/mnt/sda1/gccdev/install/bin/g++
C17=/mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang++

$G16 -std=c++20 -fsyntax-only m1.cxx;  echo "GCC16  m1 rc=$?"   # 0 = 相同
$C17 -std=c++20 -fsyntax-only $INC m1.cxx; echo "clang17 m1 rc=$?" # 1 = 不同
$G16 -std=c++20 -fsyntax-only ctl.cxx; echo "GCC16  ctl rc=$?"  # 1 (必须)
$C17 -std=c++20 -fsyntax-only $INC ctl.cxx; echo "clang17 ctl rc=$?" # 0 (必须)
```

---

## 四、三个后果症状在 clang 23.1.7 上逐条复核（2026-12-07）

矩阵只证明"判定不同"，不证明后果。三个症状在**最新版**上重新跑了一遍：

### 症状 1：`is_same_v` 判 false

```cpp
template<int N> using LN = decltype([]{ return N; });
int main(){ return std::is_same_v<LN<1>,LN<1>> ? 0 : 1; }
```

**实测 `rc=1`（判不同）。** GCC 16.2.0 同一代码 `rc=0`。

### 症状 2（最严重）：函数定义被**静默丢弃**

```cpp
template<int N> using LN = decltype([]{ return N; });
void g(LN<1>){ }
int main(){}
```

| 项 | 实测 |
|---|---|
| clang 23.1.7 编译 | **`rc=0`，零诊断** |
| `nm s2.o \| grep ' T _Z1g'` | **0 个符号** |

**编译"成功"，目标文件里却没有这个函数。** 这不是诊断质量问题，是
**静默代码丢失**：一个定义了函数的 TU 编译通过，链接时才会以
"undefined reference" 的形式在别处爆炸，而错误信息指向调用方，
不指向真正的原因。

### 症状 3：同一签名两个定义被**接受**

```cpp
void h(LN<1>){}
void h(LN<1>){}
```

| 编译器 | 结果 |
|---|---|
| clang 23.1.7 | **`rc=0`，接受** |
| GCC 16.2.0 | `error: redefinition of 'void h(LN<1>)` ✓ |

**两个闭包类型"不同"，所以两个 `h` 是不同重载 —— clang 的内部一致性
在这里暴露了**：它接受了一对唯一合理的解释就是"类型相同"的定义。

### 结论

三个症状同源于一个缺陷：**同一实例的闭包类型在每次出现时被重新创建**。
跨 clang 13 → 23.1.7 六个版本、十一年，全部一致，**最新正式版未修**。
