<!-- doc-class: normative -->
# 12-22 笔记 03：clang-22.1.8（Release+assertions ON）`ninja -j2 check-all` 全量结果

- build 树：`/mnt/sda2/clangdev/build/clang-22.1.8`（与 02 笔记同一树，未被覆盖）
- 命令：`ninja -j2 check-all`（unit `gopi-clang22-check-all`，MainPID 1514612）
- 起止：2026-12-22T03:36:37 CST → 03:59:25 CST（墙钟 22m48s）；`rc=0`，`Result=success ExecMainStatus=0`；CPU 2h50m45s
- 日志原文（journalctl，27 行，`findings/2026-12-22/evidence/clang22-check-all-journal.txt`）：
```
[2/3] cd /mnt/sda2/clangdev/src/llvm-project-llvmorg-22.1.8/clang/bindings/python && ... python3.10 -m unittest discover
Ran 174 tests in 1.669s
OK
-- Testing: 84370 tests, 8 workers --
Testing Time: 1354.68s
Total Discovered Tests: 121152
  Skipped          :   407 (0.34%)
  Unsupported      : 38790 (32.02%)
  Passed           : 81860 (67.57%)
  Expectedly Failed:    95 (0.08%)
END 2026-12-22T03:59:25+08:00 rc=0
```
- `FAIL:` 计数 0（grep 全日志=0）；无 Failed 行。算术守恒 407+38790+81860+95 = 121152。
- 覆盖：clang lit（tools/clang/test）+ LLVM lit（test）+ utils/lit + utils/mlgo-4utils + clang python bindings unittest（174 tests OK）。
- 说明：日志里 `fatal: 不是 git 仓库 … rev-parse` 是 lit 尝试读源码树 git revision（源码为 tarball 无 .git），非失败。

## 汇总（clang-22.1.8 本次三件事，均 rc=0、FAIL 0）
| 入口 | Total | Passed | Unsupported | XFAIL | Skipped | Failed |
|---|---|---|---|---|---|---|
| check-llvm | 71301 | 37213 | 33617 | 70 | 401 | 0 |
| check-llvm-unit | 10974 | 10573 | - | - | 401 | 0 |
| check-clang-unit | 26509 | 26503 | - | - | 6 | 0 |
| check-all（含上面 lit 的并集） | 121152 | 81860 | 38790 | 95 | 407 | 0 |
| python bindings | 174 | 174 | | | | 0 |
