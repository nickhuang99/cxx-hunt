<!-- doc-class: normative -->
# 操作员的两条关键告知（2026-12）与本地权威文档的正确用法

**这份文档是我此后所有工作的地基，写在最前面，不许忘。**

---

## 一、两个本地离线权威文档库（此前我理解反了）

| 路径 | 是什么 | 规模 | 证据 |
|---|---|---|---|
| `/mnt/sda3/diabloforum/cxx` | **C++ 标准全文**（Draft C++ Standard，ISO/IEC **14882**） | 3404 HTML / **186 MB** | `<title>Draft C++ Standard: Contents</title>`，样式表 `14882.css` |
| `/mnt/sda3/diabloforum/cpp` | **cppreference.com 离线站** | **352 MB** | `en/c/cpp.html`、`en/Main_Page.html`、`common/`（字体/css） |

### 我此前错在哪
我在 `cwg-2794-standard-defect.md` 里靠**网上搜到的片段**引条文，而
**完整的、按条文编号组织的标准全文一直就在本机 `/mnt/sda3/diabloforum/cxx`**。
**这不是资源缺失，是我没去找。**

### 使用方法（一个条文一个文件）

```bash
# 文件名 = 条文编号去掉方括号
/mnt/sda3/diabloforum/cxx/temp.alias.html              → [temp.alias]
/mnt/sda3/diabloforum/cxx/expr.prim.lambda.closure.html → [expr.prim.lambda.closure]
/mnt/sda3/diabloforum/cxx/basic.def.odr.html           → [basic.def.odr]
```

**提取正文（HTML → 纯文本）**：

```bash
python3 - <<'EOF'
import re,html
p='/mnt/sda3/diabloforum/cxx/temp.alias.html'
t=open(p,encoding='utf-8',errors='replace').read()
t=re.sub(r'<script.*?</script>','',t,flags=re.S)
t=re.sub(r'<style.*?</style>','',t,flags=re.S)
t=re.sub(r'<[^>]+>',' ',t)
print(re.sub(r'[ \t]+',' ',html.unescape(t)))
EOF
```

**导航页**：`fulltoc.html`（总目录）、`generalindex.html`、`grammarindex.html`、`conceptindex.html`

### 一个必须知道的细节：三种视图样式

| 样式表 | 作用 |
|---|---|
| `expanded.css` | 正常视图 |
| `colored.css` | 注释与例子着色 |
| **`normative-only.css`** | **隐藏注释（Note）与例子（Example），只看规范正文** |

**判定「这是 normative 还是 note」时，这个视图就是工具。** 我此前争论过
「这句话是规范还是示例」，其实页面自己就分得清。

### 两个目录的分工（不能混用）

| 问题 | 用哪个 |
|---|---|
| 条文原文怎么写 / normative 还是 note | **`cxx`**（标准） |
| 某个 API 怎么用 / 示例 / 哪个标准版本引入 | **`cpp`**（cppreference，好用但非规范） |
| **CWG 缺陷报告 DR / issue 状态** | **都不是** → 本地 `cxx` 里 `grep -i cwg` = **0**，必须走官网 |

---

## 二、**立刻用它查到的关键条文：`[temp.alias]/5`**

**这一条我此前完全不知道它存在，而它讲的正是 lambda。**

### 原文（`/mnt/sda3/diabloforum/cxx/temp.alias.html`，第 5 段）

> **5** # The type of a **lambda-expression** appearing in an alias template declaration
> is **different between instantiations** of that template, **even when the
> lambda-expression is not dependent**.
> [ *Example 4*: `template<class T> using A = decltype([]{ });`
> // A\<int\> and A\<char\> refer to different closure types — *end example* ]

### 与 `[expr.prim.lambda.closure]/1` 合起来看

`/mnt/sda3/diabloforum/cxx/expr.prim.lambda.closure.html` 第 1 段：

> **1** # The type of a lambda-expression (which is also the type of the closure object)
> is a **unique, unnamed non-union class type**, called the *closure type*, ...

### 两条合起来的完整图景 —— 这就是缺陷所在

| 条文 | 说的是什么 | 覆盖了什么 |
|---|---|---|
| `[expr.prim.lambda.closure]/1` | lambda 的类型是 **unique** | 每个 lambda 表达式唯一 |
| `[temp.alias]/5` | **不同实例之间**不同（`A<int>` vs `A<char>`） | 跨实例 |
| **空白** | **同一个实例的两次出现**（`LN<1>` 与 `LN<1>`） | **没有规定！** |

**我的用例正是第三种情况**：

```cpp
template<int N> using LN = decltype([]{ return N; });
LN<1> a;   // 第 1 次出现
LN<1> b;   // 第 2 次出现 —— 同一个实例 LN<1>
```

- `[temp.alias]/5` 说「different between **instantiations**」—— 这是**跨实例**
- `[temp.alias]/2` 说「equivalent to the associated type obtained by **substitution**」——
  每次命名做一次替换，而替换得到 `decltype([]{...})`，`[expr.prim.lambda.closure]/1` 说它 unique
- **两条读法的交界处，标准没有明确说「同一实例的两次替换是否得到同一闭包类型」**

**⇒ 这是标准缺陷（CWG 2794），不是 clang 的实现 bug。**
GCC 的 `dependent_opaque_alias_p` 注释说「would **incorrectly** yield a distinct lambda type」，
是 GCC 选择了「同一实例应得同一类型」这一读法 —— **一个合理的实现选择，但标准没这么写。**

### 这个发现纠正了什么

我此前写的「clang 有 bug、GCC 正确」是**错的**。
正确表述：**标准在这一点上有空白，clang 按字面实现（每次替换产生新类型），
GCC 按意图实现（同一实例保持同一类型）。两者都能从现有条文推出来。**

---

## 三、第二条指令：从上游原始源码从零构建，方法查官方文档

### 指令原文

> "you should search and download **original version of source** and build **from scratch**,
> both gcc and clang website has **full detail guide of how to do development**,
> you have to **search and find out yourself**."

### GCC 官方入口

- **`https://gcc.gnu.org/install/`** —— "Installing GCC"，五步：
  Prerequisites → Downloading the source → Configuration → Building → Final install
- **源码**：`git clone https://github.com/gcc-mirror/gcc.git`
- **文档真身在源码树里**：`gcc/doc/install.texi`（网页版的源文件，可本地读）
- 要点：`srcdir != objdir`（**必须 out-of-tree**）；shell **必须 bash（zsh 不行）**；
  GNU make ≥ 3.80；GMP/MPFR/MPC（可放进源码树子目录自动编）；multilib 宿主需 32 位 libc 或 `--disable-multilib`

### LLVM/clang 官方入口

- **`https://llvm.org/docs/GettingStarted.html`**
- **Clang 专用**：`https://clang.llvm.org/get_started.html`（官方自称 GettingStarted 可能过时）
- **源码**：`git clone https://github.com/llvm/llvm-project.git`
- 要点：
  ```bash
  cmake -S llvm -B build -G Ninja \
    -DLLVM_ENABLE_PROJECTS="clang" \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DLLVM_ENABLE_ASSERTIONS=ON \
    -DLLVM_USE_LINKER=lld \
    -DLLVM_PARALLEL_LINK_JOBS=2      # 链接吃内存，OOM 时用它
  ninja -C build check-clang
  ```
  `CMAKE_BUILD_TYPE` 默认 **Debug**；`LLVM_ENABLE_ASSERTIONS` 在非 Debug 下**默认 OFF，必须显式开**

### 为什么必须这样（实测代价）

| 做法 | 后果 |
|---|---|
| 用预编译二进制 | `readelf -S bin/clang-17 \| grep -c debug_` = **0** → gdb 进不去 |
| 没有 git 历史 | 不能 `git log -S <symbol>` 问「哪个 commit 加的」，不能 `git bisect` |
| **净结果** | **只能得到「差异」，得不到「原因」** |

GCC 侧因为我构建时带了 `-ggdb3`，`cc1plus` 有 **8 个 `debug_` 段** → gdb 已实测可用，
拿到了 `dependent_opaque_alias_p` 的调用栈与 `pt` 的 tree 结构。
**clang 侧没有这个待遇，所以「clang 没有对应机制」至今仍是推断，不是实测。**

### 一行命令判断二进制能否调试

```bash
readelf -S <binary> | grep -c debug_                                  # 0 = 进不去
grep -E "CMAKE_BUILD_TYPE|LLVM_ENABLE_ASSERTIONS" CMakeCache.txt      # clang 的构建配置
```

### 全历史 clone 又不吃盘

```bash
git clone --filter=blob:none https://github.com/gcc-mirror/gcc.git
git clone --filter=blob:none https://github.com/llvm/llvm-project.git
```

保留全部 commit（`log` / `bisect` 可用），文件内容按需下载。

---

## 四、这两条合起来意味着什么

**我这几天的调查有两处根本性错误，都是「有资源不用，去猜」：**

1. **标准条文** —— 我在网上搜片段、靠 DeepSeek 转述，而**完整标准在本机**。
   结果我引了 `[temp.alias]/2` 好几天，**不知道紧挨着的 /5 专门讲 lambda**，
   而 /5 正是判定这个缺陷的关键。
2. **编译器内部** —— 我下载预编译二进制、跑用例、看退出码，得到一堆「行为差异」，
   **但不知道任何一方为什么那样做**。读源码 + gdb 之后，一个 `dependent_opaque_alias_p`
   的注释就回答了一切。

**共同形状：把「能拿到一手材料」的事，做成了「靠二手转述」的事。**

**新规矩（写给自己）**：
- 引用标准 → **先 `ls /mnt/sda3/diabloforum/cxx`**，读全文小节，不只 grep 关键词
- 判定实现 → **先读源码**，能 gdb 就 gdb，不做纯行为推断
- 构建/配置 → **先查官方文档**（gcc.gnu.org / llvm.org），不凭记忆
- 推断面标注 → 任何「grep 不到所以没有」的结论，标明是推断

---

## 五、下一步（用地基上的东西）

1. **用 `normative-only.css` 视图复核** `[temp.alias]/5` 附近的每句话是否为 normative
2. **读 `[temp.deduct]`、`[temp.over.link]` 全小节**，找「同一实例两次替换」是否在别处有隐含规定
3. **`git log -S dependent_opaque_alias_p`**（等 GCC 全历史 clone）查 GCC 何时、为何加这个特判
4. **构建 clang RelWithDebInfo** → gdb 进 clang，验证「无对应机制」这个推断
5. **用本地标准原文重写 `cwg-2794-standard-defect.md`** —— 之前的引用来自网上片段，现在是权威原文
