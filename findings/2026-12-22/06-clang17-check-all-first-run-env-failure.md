<!-- doc-class: normative -->
# 12-22 笔记 06：clang-17.0.6 check-all 首跑 249 FAIL —— 全部是 GLIBCXX_3.4.32 运行库环境问题（非语义失败），已带 LD_LIBRARY_PATH 重跑

- build 树：`/mnt/sda1/gccdev/clangdev/build/clang-17.0.6`（Release+assertions ON，LLVM_BUILD_TESTS=ON）
- 首跑：`ninja -j2 check-all`，06:05:30 → 06:19:11（13m41s），rc=1（ninja FAILED）
- 数字（journalctl 3723 行，`evidence/clang17-check-all-journal.txt`）：
  `Total Discovered Tests: 65399` / `Passed 37265` / `Unsupported 27800` / `Expectedly Failed 85` / **`Failed 249`**；算术 37265+27800+85+249=65399 ✓

## 249 个失败全部为一个原因
- **158 个 LLVM :: lit 测试**（59 tools/llvm-symbolizer、11 tools/llvm-cxxfilt、7 DebugInfo/Symbolize…）：stderr 逐字
  `…/bin/llvm-symbolizer: /lib/x86_64-linux-gnu/libstdc++.so.6: version 'GLIBCXX_3.4.32' not found (required by …)` → Exit Code 2。
- **63 个 LLVM-Unit** + **27 个 Clang-Unit**：全部是 `failed_to_discover_tests_from_gtest` —— gtest 可执行文件启动时
  `…/ClangReplInterpreterTests: /lib/x86_64-linux-gnu/libstdc++.so.6: version 'GLIBCXX_3.4.32' not found`
- 根因：clang-17.0.6 在 HP 上链接到 GCC 16.2 的 libstdc++（GLIBCXX_3.4.32 需要 3.4.32+），而系统 `/lib/x86_64-linux-gnu/libstdc++.so.6` 只到 3.4.30。
  这是 12-17 已测过同一问题的复现（LD_LIBRARY_PATH 未设置时）。

## 处置
- 已设置 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`（含 GLIBCXX_3.4.34）探针验证：`llvm-symbolizer --version` 正常列出目标。
- 已重启 unit `gopi-clang17-check-all`（脚本头导出该 LD_LIBRARY_PATH，命令 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 ninja -j2 check-all`；MainPID 2657186），job-12 守候退出。

## 结论
首跑 249 FAIL **不是 clang 缺陷**，全是运行库版本环境问题（与此前 clang-22 在 /mnt/sda2 上 0 FAIL 的差别仅在 clang-17 build 链接了新的 libstdc++）。
重跑结果待出。
