<!-- doc-class: normative -->
# 真补丁 #2 — GCC c++/129335：应用上游 Richard Qin patch 并红绿验证

操作员/PM 指令（12-15 任务书 C4）：明天至少再修一个真 bug，优先 129335；C12 反例搜索验证结论。

## 一、bug 定性（读原文后，纠正我两次误判）

- 官方：https://gcc.gnu.org/bugzilla/show_bug.cgi?id=129335
- summary：`[14/15/16/17 Regression] ICE in tsubst_template_args with nested class template argument deduction and inherited constructors`，status=NEW
- 报者 richard.qin.x 2026-12-05：GCC 13.4 在 C++23 通过，14.1+ 在 C++23/26 ICE，trunk 仍复现，patch 已贴。

**我的两次误判（诚实复盘）**：
1. HTML 里把 129335 归为 P1814R0（alias template CTAD）——**错**，它是 nested class template deduction + inherited constructors 的 ICE，与 P1814R0 无关。
2. C5 里据简化用例跨版本现象推断"这是 GCC 11→14 特性演进、非 bug"——**也错**。读了 bug 原文和 maintainer patch 后推翻。

根因教训：**简化用例丢了触发条件**。我去掉报者测试里的 `is_same` 断言和 `f<int,4>()` 实例化后，gcc14/16 都 rc=0 不 ICE；用上游 patch 附的完整 80 行测试才在 gcc16.2 上复现 ICE。**必须用上游原始测试，不能自己简化。**

## 二、根因与上游 patch

Richard Qin 2026-12-05 patch（https://inbox.sourceware.org/gcc-patches/20261205224458.8128-2-richard.qin.x@gmail.com/）：
- 根因：`ctor_deduction_guides_for` 中 TYPE 是 most_general_template 的 pattern type，inheriting constructor 的 USING_DECL 仍指向外层模板参数；`inherited_ctad_tweaks` 没有像 `build_deduction_guide` 那样把 `outer_args` 代入 `USING_DECL_SCOPE(ctor)`，导致模板参数层级不匹配 → tsubst ICE。
- 修法（pt.cc，4 hunk，+17 行有效）：`inherited_ctad_tweaks` 增加 `outer_args` 参数，在 `processing_template_decl` 下 `scope = tsubst(scope, outer_args, complain, ctor)`；`ctor_deduction_guides_for` 传入 outer_args。
- 附 80 行回归测试 `g++.dg/cpp23/class-deduction-inherited11.C`。

## 三、我的验证（本地真跑，源码 build gcc-15.3.0）

源码树 `/mnt/sda1/gccdev/gccs/gcc-15.3.0`，构建目录 `/mnt/sda1/gccdev/gccs-build/15.3.0`。
备份 `gcc/cp/pt.cc.pre-129335-fix.bak`（原 sha256 `97a9ad82afe66be13a711a3dd918dd60e972570fb89c294996caf9eed36baec6`）。
`git apply --check` 通过但实际没改（无 git 索引的怪异），改用 `patch -p1`，4 hunk 全中；核验签名变 4 参数、`scope = tsubst(...)` 在 31294 行。
增量编译 `cd .../gcc && make -j2 cc1plus`，exit 0。

红绿铁证（都用完整 80 行测试 `class-deduction-inherited11.C`，cc1plus 直调）：

| | cc1plus | rc | ICE 计数 |
|---|---|---|---|
| 红（补丁前，mtime Dec 7） | 原二进制 | 4 | 1（`internal compiler error: in tsubst, at cp/pt.cc`） |
| 绿（补丁后，mtime Dec 14 18:13） | 重编二进制 | **0** | **0**（error 也 0） |

对照：sanity `int main(){}` rc=0。

**说明**：这是应用上游已有 patch 并在本地独立编译验证，不是我从零写补丁——但完成了"定位源码行 → 应用补丁 → 重编译 → 红绿验证"的完整链，且诚实披露 patch 来源。未提交任何 upstream（需操作员授权）。

## 四、C12 反例搜索结论（见 pm-task-12-15-c.md C5）

- 一致-支持样本：constinit 正常用法，官方 GCC≥10/Clang≥10，实测 gcc11/16 + clang13/17 全 rc=0。
- 一致-不支持样本：P2582R1 Clang 官方"No"，实测 clang13/17 rc=1。
- 结论：官方矩阵本身可信；129335 的矛盾叙述源于我归错特性，不是矩阵错误。

## 五、下一步

- ~~修正 HTML 02/03 里 129335 的 P1814R0 错误关联~~ — **已做（2026-12-15）**：两篇 HTML 顶部加 CORRECTION 框，
  写明 P1814R0 归属错误、官方 summary 是 ICE regression、简化例不 ICE/真触发是模板上下文函数式 CTAD、
  上游 patch 已本地 red→green。
- ~~DejaGnu 回归缺口~~ — **已做（2026-12-15）**：正确语法 `RUNTESTFLAGS="dg.exp=cpp23/*"` 跑通
  `g++.dg/cpp23/` 全目录 245 官方测试 → 4766 PASS / 113 XFAIL / 16 unsupported / **0 FAIL / 0 XPASS**；
  `dg.exp=class-deduction*` → 882 PASS / 0 FAIL。见 `REGRESSION-SCOPE.md §零` 与 `dejagnu-cpp23-patched-summary.txt`。
- PR/评论草稿（如需）交操作员审，发才发。
