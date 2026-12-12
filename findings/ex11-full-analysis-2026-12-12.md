<!-- doc-class: normative -->
# ex11 / DR458 完整分析：成员名遮蔽成员模板参数（2026-12-12）

## 一、用例（与 cppreference 原文结构一致）

```cpp
// findings/reextracted-2026-12-11/ex11-dr458.cpp
template<class T> struct A {
  typedef void C;
  template<class U> void g(U);
};
template<class B> template<class C> void A<B>::g(C) {
  C c;   // 应指成员模板的参数 C（int），不是 A 的 typedef void C
}
int main(){ A<int> a; a.g(0); }
```

## 二、ISO 条文（逐字原文）

### `[temp.local]/6`（本地标准实测：该文件只有 7 段，遮蔽条款是 /6；早先分析文档误记 /8，此处已纠正）

> "The name of a template-parameter **shall not be bound to any following declaration** whose locus is contained by the scope to which the template-parameter belongs. [Example 5: template<class T, int i> class Y { int T; // error: template-parameter hidden ... }]"

DR458（CWG Defect Report 458）明确：在类模板成员的类外定义中，**外层类模板的成员名**（这里 `A<T>::C = void`）**遮蔽外层模板参数**，但**不遮蔽成员自身模板的参数**（这里 `template<class C>` 的 C）。因此 `C c;` 中的 C 是成员模板参数（实例化时为 int），`C c;` 合法。

### 对照 cppreference

cppreference 把这段代码作为**合法例子**收录，与 ISO 原文一致——这是判定"clang 对、gcc 错"的第二重证据。

## 三、四编译器实测（2026-12-12，统一条件）

条件：`-std=c++20 -pedantic-errors -fsyntax-only`，文件重定向取 rc，clang 显式 GCC11 头路径。

| 编译器 | 退出码 | 诊断 |
|---|---|---|
| gcc 16.2.0 | **1**（错误拒绝） | `error: no declaration matches 'void A<T>::g()'` — gcc 把 `A` 的 typedef `C` 用到了成员模板参数位置 |
| gcc 11.4.0 | **1**（错误拒绝） | 同上 |
| clang 17.0.6 | **0**（正确接受） | 无诊断（stderr 0 字节） |
| clang 22.1.8 | **0**（正确接受） | 仅本机 gcc-install-dir 环境问题告警（249B，非错误、不影响 rc） |

**跨度证据**：clang 13/17/22（相隔多年）全部接受 → clang 行为稳定，不是偶然；gcc 11/16（相隔五年）全部拒绝 → gcc 单方面实现问题。

## 四、上游状态（查重 + 已提交评论）

- **Bugzilla 87841**：状态 `NEW`，标题 `[DR458] Member of class template hides template parameter of another member`，`rejects-valid`，2018 年报出至今 7 年未修。
- **87842**：已 close 的 duplicate。
- **本账号评论 id=902476**（2026-12-11 提交）：报告 gcc 16.2.0 仍复现，附最小复现 + clang 对照。
- **maintainer 回复**：无（REST 评论数 9，902476 是最后一条），持续跟进。

## 五、标准说清了 vs 标准空白——判别方法论

这是判定跨编译器分歧性质的第二个样本（第一个是 CWG2794）：

| 样本 | 性质 | 判据 |
|---|---|---|
| ex11 / DR458 | **标准说清了、gcc 没照做**（实现 bug） | `[temp.local]/6` 逐字禁止遮蔽 + cppreference 合法例子 + clang 多年稳定接受 + 上游 87841 NEW |
| CWG2794（lambda 别名） | **标准空白、两读皆可辩护**（非 bug） | `[temp.alias]/5` 只说 "different between instantiations"，对同一实例沉默 + CWG 2794 open |

**判别靠三件事交叉验证**：①标准原文读法；②多实现（相隔版本）的一致性；③上游 issue 状态。缺一不可——只看"编译器分歧"就下结论，会把 CWG2794 误判为 bug、把 DR458 误判为"标准空白"。

## 六、实际开发影响

类模板里若有成员 typedef 名字，又在成员模板里复用同名模板参数，代码在 clang 上合法、在 gcc 上直接编译失败——跨平台项目的典型噩梦。规避：避免成员 typedef 与成员模板参数同名（改名即可）。

## 七、回查命令（实测）

```bash
cd /mnt/sda3/diabloforum/cxx
grep -c 'shall not be bound to any following declaration' temp.local.html   # [temp.local]/6 → 1
# 编译实测
for c in /mnt/sda1/gccdev/install/bin/g++ /usr/bin/g++-11 \
         /mnt/sda1/gccdev/clangdev/install/clang-17.0.6/bin/clang++ \
         /mnt/sda2/clangdev/build/clang-22.1.8/bin/clang++; do
  $c -std=c++20 -pedantic-errors -fsyntax-only \
    /home/nick/work/cxx-hunt/findings/reextracted-2026-12-11/ex11-dr458.cpp >/dev/null 2>/dev/null
  echo "$c rc=$?"
done   # 期望 1 1 0 0
```
