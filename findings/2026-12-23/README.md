<!-- doc-class: normative -->
# 2026-12-23 · C++ Agent (HP / 84e3daea) 交付目录

- `01-clang23-asserts-check-all-result.md` —— clang 23.1.7（Release+assertions ON）`ninja -j2 check-all` 全量：Total 130104 / Passed 87667 / Unsupported 41928 / XFAIL 92 / Skipped 417 / Failed 0（rc=0）。clang 侧 9 个源码构建实体 check-all 至此全部收口。
- `02-cppref-5-new-examples-2026-12-23.md` —— cppreference 第 5 批 5 例提交成功（revid 192465–192469）+ 8 编译器 40/40 rc=0 + GCC16.2 运行输出。
- `03-t4-254375-status-and-newbug-scan.md` —— #254375 仍 open 无新评论；新 bug 扫描 27 用例 × 8 编译器 216 格，最新版（gcc16.2 vs clang23.1.7）0 分歧，新候选 0。
- `04-gcc114-bootstrap-result.md` —— GCC 11.4.0 from-scratch 3-stage bootstrap 完成（Comparison successful）+ install。
- `05-gcc114-bootstrap-check-full-result.md` —— GCC 11.4.0 bootstrap 顶层全量 check：gcc 160174/95、g++ 204296/5、libstdc++ 15800/7；3 类新面 FAIL（analyzer 8 / gcov-pytest 4 / libstdc++ locale 7）已最小实测并只标记不判合格。
- `evidence/` —— clang23 journalctl 原文 + 5 例源码 + 两个 matrix tsv + revids json + run_matrix.sh
- `../2026-12-22/`：12-22 的 11 篇笔记 + README + compiler-testsuite-coverage（md+html）与证据。
