<!-- doc-class: normative -->
# clang 源码开发循环 —— 实测可用的「改-编-验」闭环

**建立日期**：2026-12-07
**目的**：证明本机对 clang 具备**开发能力**（改源码 → 重建 → 验证），
不只是**测试能力**（跑现成二进制）。

---

## 一、为什么必须自己构建

官方二进制只能**消费** clang：能编译、能跑、能报错。但它不能：
- `git log` / `git blame` 定位是哪次 commit 引入的
- 改一行再重编，看行为是否改变
- 加调试符号，`gdb` 进 `TransformLambdaExpr` 看真实数据
- 跑 `check-clang` 验证修改没破坏别处

**修 bug 需要全部四项。** 所以预编译包作为"开发环境"是不够的。

---

## 二、增量构建实测：改一行 = 4 个 ninja 步骤

```
[1/4] Building CXX object tools/clang/lib/Sema/.../SemaTemplateInstantiate.cpp.o
[2/4] Linking CXX static library lib/libclangSema.a
[3/4] Linking CXX executable bin/clang-23
[4/4] Creating executable symlink bin/clang
```

**耗时 103–125 秒。** 不是数小时的全量重建。

### 这是整个闭环成立的关键

一个 3973 个构建目标的 LLVM 如果每次改一行都要全量重编，那么"修改"就是
一场赌博，没人会去做第二次。**因为只有 4 个步骤，改-编-验是一个可以
在几分钟内重复的循环**，调试才有可能。

脚本：`tools/clang-dev-loop.sh <src> <build> <test.C> [期望rc]`

---

## 三、用它定位到的真事实（同一实例 lambda 闭包类型）

### 插桩代码

```cpp
ExprResult TransformLambdaExpr(LambdaExpr *E) {
  {
    static llvm::DenseMap<LambdaExpr *, unsigned> Hits;
    unsigned &n = Hits[E]; ++n;
    llvm::errs() << "[PROBE] E=" << (void*)E << " count=" << n
                 << " levels=" << TemplateArgs.getNumSubstitutedLevels();
    for (const auto &TA : TemplateArgs)
      for (const auto &A : TA.Args)
        llvm::errs() << " kind=" << (int)A.getKind();
  }
  ...
}
```

### 实测输出

```
[PROBE] E=0x5594863c2268 count=1 levels=1 kind=4(非类型)
[PROBE]   result.isInvalid=0 isUsable=1 ptr=0x55948638a608
[PROBE]   after store cacheSize=1
[PROBE] E=0x5594863c2268 count=2 levels=1 kind=4(非类型)
[PROBE]   result.isInvalid=0 isUsable=1 ptr=0x55948638aea8
[PROBE]   after store cacheSize=1
```

### 三个结论

1. **同一个 `LambdaExpr *` 被转换了两次** —— 不是两个源位置，是同一个。
2. **两次的模板实参完全相同**（`levels=1`，一个非类型参数）——
   所以产出两个不同闭包类型**没有语义依据**。
3. **两次产出不同的 `ExprResult` 指针**（`...8a608` vs `...8aea8`）——
   确实建了两个不同的闭包类型。

### 一个设计上的坑（实测，不是推断）

往 `TemplateInstantiator` 加成员缓存**不生效**：
两次调用时 `this` 地址相同（栈复用），但 `cacheSize` 各自从 0 开始 —— 说明
**中间创建过新的 `TemplateInstantiator` 实例**，第一个已析构。栈地址复用
骗过了"`this` 相同"这个判据。

**正确的缓存位置必须能跨 `TemplateInstantiator` 实例存活**，即挂在 `Sema`
上（`clang/include/clang/Sema/Sema.h`），且键必须包含模板实参签名——
同一个 `LambdaExpr` 在不同实参下**应当**产出不同类型。

---

## 四、当前局限（诚实标注）

- 只验证到「同一 LambdaExpr + 同一实参 → 两个类型」这个事实；
- **修复本身尚未完成**：把缓存挂到 `Sema` 上需要处理生命周期（TU 结束清空）
  与键的正确性（实参签名），这是实质性的设计工作，不是加一个 map 就完事。
- 源码树上目前留着探针代码，未还原。
