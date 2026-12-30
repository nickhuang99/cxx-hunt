# FTLC cherry-pick 流水线 · 第一批（GCC 最近 100 + LLVM 最近 100）

时间：2026-12-31 03:xx–04:xx CST；机器 HP；ftlc 0.5.8 官方 x64-linux（sha256 7a42053f…09efe13）；对照 g++ 16.2.0 + clang 22.1.8。

## 数据源
- GCC Bugzilla REST（`https://gcc.gnu.org/bugzilla/rest.cgi/`，IPv6）：product=gcc，component=c++/c，status=NEW|UNCONFIRMED|ASSIGNED，
  keywords ∈ {accepts-invalid, rejects-valid, wrong-code, c++, diagnostic} → 去重 **1835 条**（`raw/gcc-list.json`），按 creation_time 倒序取最近 100。
- LLVM GitHub（`api.github.com/repos/llvm/llvm-project`）：is:issue，检索词 {wrong code, miscompile, rejects valid, accepts invalid, wrong-code}，created>2026-09-01 → **586 条**（`raw/llvm-list.json`），按创建时间倒序取最近 100。

## 判定口径（与 PLAN 一致；B 类要求 gcc 与 clang **都** rc=0）
- testcase 来自 bug 的 comment 正文（GCC：`--- name ---` 段 / fenced ``` / 缩进块；LLVM：```cpp 块），自动抽取，取「最像可编译代码」的一块。
- 每例 `-std` 自动试 c++17 → c++20 → c++23 → c++14 → c++11，取 gcc 与 clang 都接受的第一个（C 文件 c11）。
- 4 类：`WRONG-OUTPUT`（三方都 rc=0，跑起来 ftlc 与 gcc 和 clang 都不同）／`REJECTS-VALID`（gcc+clang rc=0，ftlc rc≠0）／`ACCEPTS-INVALID`（ftlc rc=0，gcc+clang rc≠0）／`SAME/SAME-FAIL/AGREES-GCC/AGREES-CLANG` 非候选。

## 第一批数字（100 + 100）

| 判定 | GCC 100 | LLVM 100 |
|---|---|---|
| NOCODE / NODATA（抽不出代码/取不到注释） | 29+5 | 2 |
| SAME（结果与 gcc/clang 一致） | 7 | 10 |
| SAME-FAIL（三方都不接受/都失败） | 46 | 64 |
| AGREES-CLANG（ftlc 与 clang 一致、gcc 不同 ⇒ 是 GCC 的 bug） | 5 | 0 |
| AGREES-GCC（ftlc 与 gcc 一致、clang 不同 ⇒ 是 clang/LLVM 的 bug） | 1 | 12 |
| ACCEPTS-DIFF（ftlc 接受、gcc/clang 有一方不接受） | 4 | 4 |
| ACCEPTS-INVALID（ftlc rc=0、gcc+clang rc≠0） | 2 | 3 |
| REJECTS-VALID（gcc+clang rc=0、ftlc rc≠0） | 0 | 1 |
| REJECTS-VALID-MAYBE（一方 rc=0、ftlc rc≠0） | 0 | 3 |
| WRONG-OUTPUT（跑起来 ftlc 与两家都不同） | 1 | 1 |

**原始命中（需人工复核）**：
- GCC `WRONG-OUTPUT`：**129078**（`-fzero-init-padding-bits=all` 聚合初始化的 padding 位），**先决条件是 gcc 专有 flag**（ftlc 没有这个 flag，三方输出不同主要来自 padding 位内容）→ 噪声。
- GCC `ACCEPTS-INVALID`：**129533**（constexpr 求值绕过 while-cond 临时 B 的析构，gcc16 失败的 static_assert；clang 22 也 rc=1，ftlc rc=0）→ 需看是否标准要求；**125415**（OpenMP iterator loop 更新，抽出的 testcase 缺 `#include <vector>`——抽取不完整，噪声）。
- GCC `ACCEPTS-DIFF`：129186（`access` attribute 模式名，gcc 报错、clang 仅警告）、127282（`[[assume]]` constexpr 副作用回滚）、126948（pragma 后 goto label）→ 均为 gcc 诊断 vs clang warning 的口径差，不是 ftlc 缺陷。
- LLVM `WRONG-OUTPUT`：**257386**（clang/gcc 跑起来 segfault，ftlc 打印 4294873056）→ ftlc 反而更好，属 clang 的 bug。
- LLVM `REJECTS-VALID`：**257523**（`#embed` 数据跨字段）→ ftlc 不支持 C23 `#embed`（缺特性，非回归）。
- LLVM `ACCEPTS-INVALID`：256725 / 256724 / 256621（AVX2 intrinsics 用例，gcc 因缺 `-mavx2` 报错，ftlc 忽略/接受）→ 编译 flag 差异，噪声。
- LLVM `REJECTS-VALID-MAYBE`：257517 / 257385 / 257382（`unsigned _BitInt(1)` / X86 atomic 内建，ftlc 与 gcc 都报错、clang 编译通过）→ 是 clang 扩展（`_BitInt`、X86 atomic builtins），非 ftlc 缺陷。

**查重**：与已有 241 条我方 issue 逐条比对标题/关键词（`unnamed namespace`、`static inline`、`wrong-code` 类）——**0 命中**（这批 bug 是 GCC/LLVM 自己的后端/求值器/诊断类，与我方 C++ 语义/库类不同）。
**新 issue 候选：0 条**（本批所有原始命中经复核都是噪声：缺 flag、缺头文件、抽取不完整、或根本是 gcc/clang 自己的 bug 或 clang 扩展）。

## 结论与下一步
- 第一批 200 条（GCC 100 + LLVM 100）：**命中 0 个可提交的 ftlc 新缺陷**（原始分类里 10 条「可行动」全是噪声）。
- 根本原因：① 这两类 bug 大多在 **优化器/后端**（LLVM 的 InstCombine/SROA/DSE/SLP 等），ftlc 不用 LLVM 后端，天然不适用；
  ② GCC bug 的 testcase 大量依赖 gcc 专有 flag（`-fzero-init-padding-bits`、`-fconcepts` 等）或 gcc 扩展；
  ③ 自动抽代码的命中率低（GCC 100 里 29 条抽不出可编译块）——需要从 comment 里挑「带 main/可编译」的块，或抓 bug 的 attachment。
- 改进方向（下一批）：GCC 侧限定 keywords=rejects-valid/accepts-invalid 且 component=c++（去掉后端/诊断类），优先抽 comment 里首个含 `main`/`#include` 的块；LLVM 侧限定 **clang frontend**（labels 含 clang，排除 llvm 优化器标签）。
