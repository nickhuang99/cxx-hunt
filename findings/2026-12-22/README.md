<!-- doc-class: normative -->
# 2026-12-22 · C++ Agent (HP / 84e3daea) 交付目录

今日主线：**clang 全部 8 个编译实体 check-all 全量 + GCC 15.3.0 bootstrap 顶层全量 check**（承接 12-21 的 16.2.0 / 14.4.0 bootstrap 全量）。

## 文件（按时间顺序）
- `01-gcc15.3-bootstrap-check-full-result.md` —— GCC 15.3.0 bootstrap 树顶层 `make -j4 -k check` 全量：gcc 209377 PASS / 86 FAIL、g++ 243775 / 1（pr55665）、libstdc++ 20161 / 0；FAIL 集与 disable-bootstrap 树 IDENTICAL（墙钟 5h08m，rc=0）
- `02-clang22-check-llvm-and-unit-results.md` —— clang 22.1.8（Release+assertions ON）：check-llvm 71301 total / 37213 passed / 0 failed；check-llvm-unit 10974 / 10573 / 0；check-clang-unit 26509 / 26503 / 0
- `03-clang22-check-all-result.md` —— clang 22.1.8 check-all：121152 total / 81860 passed / 0 failed（22m48s）
- `04-clang21-check-all-result.md` —— clang 21.1.8 check-all：115315 / 78681 / 0（1h02m）
- `05-clang20-check-all-result.md` —— clang 20.1.8 check-all：110323 / 75928 / 0（~1h00m）
- `06-clang17-check-all-first-run-env-failure.md` —— clang 17.0.6 首跑 249 FAIL 全部为 GLIBCXX_3.4.32 运行库环境（158 lit + 90 gtest），非缺陷
- `07-clang17-check-all-rerun-result.md` —— clang 17.0.6 带 LD_LIBRARY_PATH 重跑：60833 passed / 0 failed（15m07s）
- `08-clang16-check-all-result.md` —— clang 16.0.6 check-all：59197 passed / 0 failed（14m10s）
- `09-clang15-check-all-result.md` —— clang 15.0.7 check-all：56856 passed / 0 failed（~54m）
- `10-clang14-check-all-result.md` —— clang 14.0.6 check-all：54560 passed / 0 failed（16m53s）
- `11-clang13-asserts-check-all-result.md` —— clang 13.0.1-asserts check-all：52194 passed / 1 FAIL（`LLVM :: Bindings/Go/go.test`，Go 1.24 module 模式环境问题，`GO111MODULE=off` 直跑 ok）
- `compiler-testsuite-coverage.md` —— 覆盖盘点更新（新增 clang check-all 八版本表）
- `kpi-reply-1222.txt` —— 对操作员 18:05 KPI 邮件的实测答卷（11 篇逐条数字、from-scratch 状态与未完成项、时间表、HTML/S3）
- `evidence/` —— 每条的 journalctl 原文日志

## 边界（诚实）
- 23.1.7 只跑过 check-clang 全量（24946 total / 19106 passed / 0 FAIL，12-16 pristine 重编），其 build 树 `LLVM_BUILD_TESTS=OFF`，**check-all 未跑**；补跑需在 23.1.7 树上重建 LLVM unittests（2101 目标，含本地研究补丁源码树，需先评估）。
- GCC 11.4.0 为系统自带包，无 bootstrap / 全量 check 记录。
