<!-- doc-class: normative -->
# clang 23.1.7 纯净重编 + 重跑（2026-12-15）

## 为什么

12-15 全量 check-clang 的 42 FAIL 里，8 条是本地研究补丁的 `[PROBE]` 污染；
要消掉「非纯净 23.1.7」这条口径，必须把本地补丁 revert 掉重编。

## 本地补丁是什么（实测 diff vs pristine tar）

`/mnt/sda1/gccdev/clangdev/src/llvm-project-23.1.7.src/clang/lib/Sema/SemaTemplateInstantiate.cpp`
与 `dl/llvm-project-23.1.7.src.tar.xz` 里的原版对比出 **3 个 hunk**（不只是 4 处 `[PROBE]`）：

1. `TransformedLambdas` DenseMap（`LambdaExpr* → ExprResult`）——lambda 闭包类型缓存（CWG 研究补丁）
2. `TemplateArgsHashValue.emplace()` 去掉 `CurrentCachedTemplateArgs` 守卫（无条件）
3. `TransformLambdaExpr` 里 4 处 `llvm::errs() << "[PROBE] …"` 输出

→ 要纯净必须 revert 全部 3 个 hunk。`Sema.h` diff 为空。
（diff 存档：session `artifacts/sema-template-instantiate-local-patch.diff`，69 行）

## 做了什么

- 从 tar 取出 pristine `SemaTemplateInstantiate.cpp`（md5 `6defbea056b8c01fdf9abc292f3daaf7`）覆盖回 src 树
- patched 原文件备份 `/mnt/sda2/clangdev/pristine23/SemaTemplateInstantiate.cpp.patched-backup`
- 原 clang-23 二进制备份 `/mnt/sda2/clangdev/pristine23/clang-23-patched-with-PROBE.bin`（md5 `5ccfbde9…`）
- `ninja -j4 clang` 重编 274 目标（256 CXX），1700s（28min），exit=0；
  `bin/clang-23` 167052808 B（Dec 15 20:28），`clang-23 --version` 正常

## 结果

### 42 条原 FAIL 重跑（`/mnt/sda1/gccdev/clang23-pristine-rerun42.log`）

```
Total Discovered Tests: 42
  Passed: 42 (100.00%)
```
**42/42 PASS** — 原 8 条 `[PROBE]` 失败全部转 PASS，证明根因就是本地补丁。

### 全量（`/mnt/sda1/gccdev/clang23-pristine-full.log`）

命令同前（清 PATH）：
```
cd /mnt/sda1/gccdev/clangdev/build/clang-23.1.7
env PATH=$PWD/bin:/usr/bin:/bin:/usr/sbin:/sbin ./bin/llvm-lit -sv tools/clang/test
```
结果见下次追加。
