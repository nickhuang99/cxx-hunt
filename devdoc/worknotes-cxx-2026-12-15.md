<!-- doc-class: historical -->
## 12-16 计划执行（续 12-15）

- 已确认 23.1.7 的本地研究补丁不只 4 处 errs：diff 与 pristine tar 对比共 3 hunk —
  (1) `TransformedLambdas` DenseMap 缓存（lambda closure 类型缓存，CW 研究补丁）
  (2) TemplateArgsHashValue 无条件 emplace
  (3) 4 处 `[PROBE]` errs 输出
  → 要"纯净 23.1.7"，必须 revert 全部 3 个 hunk，不只删 [PROBE]。
  已把 pristine 的 SemaTemplateInstantiate.cpp 覆盖回 src 树（md5 6defbea0 与 tar 一致），
  patched 版备份到 /mnt/sda2/clangdev/pristine23/SemaTemplateInstantiate.cpp.patched-backup
  与 clang-23 二进制备份 clang-23-patched-with-PROBE.bin。Sema.h diff 为空。
- ninja -n clang 显示 274 目标 / 256 CXX 重编（因为 Sema.h 时间戳旧？）；已起 ninja -j4 clang（job-11）。
- 129335 上游评论草稿落盘 findings/gcc-129335-fix/comment-draft.md（44 行/1783 B），commit 0a18c6b，只备不发。
- 第 5 条扫描：515 矩阵中 gcc>=15 有 134 行，挑 18 个可编译验证 → 18/18 rc=0 → 0 候选。
  落盘 findings/gcc15-16-feature-probe-2026-12-15.md，commit 8969241。
