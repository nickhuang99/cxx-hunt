<!-- doc-class: normative -->
# LLVM issue **已提交** #253589 https://github.com/llvm/llvm-project/issues/253589 （2026-12-17T07:48:17Z, open, user=nickhuang99）

> 原为草稿；2026-12-17 15:48 CST 已按本文内容提交为 llvm-project issue #253589（open，等维护者确认）。
> 提交前查重：同断言 21 条 issue 中 #52954（-Ofast c++2b 不同触发）、#170991/#161082 不同 Sema 断言，
> P2686R5 tracking #214006 仍 open 但不是此 codegen 断言 → 判定新 issue。

## 原标题：LLVM issue 草稿（DRAFT）—— clang 22/23 constexpr structured binding 在 -c 下断言崩

> 状态：草稿，未提交上游，等操作员点头。发现/验证：agent C（HP，自建 clang 22.1.8/23.1.7 assertions 构建）。

Title: `[clang] Assertion failure in EmitDeclRefLValue ("Should not use decl without marking it used!") for constexpr structured binding (P2686R5, C++26)`

## 复现

```cpp
// repr.cpp
struct S { int a; };
constexpr S s{1};
constexpr auto [x] = s;
int main() { return x; }
```

```bash
clang++ -std=c++26 -c repr.cpp -o repr.o
```

## 结果

- clang 23.1.7（自建, assertions ON）：
  `CGExpr.cpp:3715: ... Assertion '(ND->isUsed(false) || !isa<VarDecl>(ND) || E->isNonOdrUse() || !E->getLocation().isValid()) && "Should not use decl without marking it used!"' failed.` → SIGABRT (rc=134)
- clang 22.1.8（自建, assertions ON）：
  `CGExpr.cpp:3509` 同一断言 → rc=1（crash recovery 捕获）
- `-std=c++26 -fsyntax-only`：22 与 23 都 rc=0（接受，无诊断）
- clang 13–17：rc=1，`error: decomposition declaration cannot be declared 'constexpr'`（未实现 P2686R5）
- GCC 11.4/14.4/15.3/16.2：rc=0 接受，实跑 `return x` 得 rc=1（语义正确）

变体（均已测）：
- `x` 未使用（`int main(){}`）→ clang 23 rc=0
- `auto y = x;` → rc=134
- `static constexpr S s{1};` → rc=134
- 非 constexpr 绑定 `auto [x] = s;` → rc=0

触发条件：P2686R5 引入的 constexpr structured binding，且绑定名在运行时被使用。

## 上游状态（2026-12-16 现查）

- P2686R5 的 partial 实现 = llvm/llvm-project PR #160337（2025-09-24 merged）。
- Issue #214006 "Mark P2686R5 as partial implemented" 仍 open（2026-08-04）。
- 查重：断言文本在 llvm/llvm-project 有 19 条 issue；唯一 open 的 #52954（2022-01-02）是**同一断言但不同触发**
  （`-Ofast -std=c++2b` 的 main-129347 程序）；structured binding + constexpr 的触发未搜到 issue。

## 限制/诚实边界

- 只在 assertions ON 构建观测到 abort；release 构建（无断言）下的表现未测 —— 官方二进制 12-15 已删，本机暂无 release 23。
- 若 maintainer 需要 release 表现，可要求补充。

## 复现命令（本机）

```bash
LD_LIBRARY_PATH=/mnt/sda1/gccdev/clangdev/build/clang-23.1.7/lib \
  /mnt/sda1/gccdev/clangdev/build/clang-23.1.7/bin/clang-23 -std=c++26 -c repr.cpp -o /tmp/o.o
```
证据文件：`/home/nick/diabloforum/study/2026-12-17/evidence/p2686-codegen-crash-evidence.txt`
