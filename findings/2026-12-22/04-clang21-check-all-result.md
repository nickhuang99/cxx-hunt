<!-- doc-class: normative -->
# 12-22 笔记 04：clang-21.1.8（Release+assertions ON）`ninja -j2 check-all` 全量结果

- build 树：`/mnt/sda2/clangdev/build/clang-21.1.8-full`（源码 `/mnt/sda2/clangdev/src/llvm-21.1.8.src`）
- 起止：2026-12-22T04:00:33 CST → 05:02:56 CST（墙钟 1h02m）；`rc=0`，`Result=success ExecMainStatus=0`；CPU 3h48m34s
- 日志原文（`findings/2026-12-22/evidence/clang21-check-all-journal.txt`）：
```
Ran 166 tests in 1.757s   (python bindings)
OK
[708/709] Running all regression tests
-- Testing: 80143 tests, 8 workers --
Testing Time: 1143.16s
Total Discovered Tests: 115315
  Skipped          :   378 (0.33%)
  Unsupported      : 36158 (31.36%)
  Passed           : 78681 (68.23%)
  Expectedly Failed:    98 (0.08%)
END 2026-12-22T05:02:56+08:00 rc=0
```
- `FAIL:` 计数 0；算术守恒 378+36158+78681+98 = 115315。
- 前置 708/709 步编译 LLVM unittests 与示例成功。
- 日志里 `fatal: 不是 git 仓库 … rev-parse` 是 lit 读源码树 git revision（tarball 无 .git），非失败。
