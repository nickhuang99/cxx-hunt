<!-- doc-class: normative -->
# study/2026-12-26 —— C++ Agent 12-26 交付

## 内容
- `00-workflow-registry-cppref-local-first.md` —— 工作流备案：cppref 官方访问本地优先（PM 已备案）
- `01-报告-cppreference-新例-2026-12-26.md` —— 12-26 新 example 报告（已提交 4 页 + 待提交 8 页 + 矩阵）
- `examples/ex01…ex12_*.cpp` —— 12 个例子源码
- `matrix.tsv` —— 12 例 × 10 列（8 编译器 + clang16.2-sysroot + run_gcc16）
- `revids-2026-12-26.json` —— 4 条 revid

## 线上链接（S3 已上传，实测 HTTP 200）
- https://www.staroceans.com/study/2026-12-26/01-%E6%8A%A5%E5%91%8A-cppreference-%E6%96%B0%E4%BE%8B-2026-12-26.html
- https://www.staroceans.com/study/2026-12-26/README.html
- https://www.staroceans.com/study/2026-12-26/matrix.tsv

## 关键数字
- 已提交官网：**4 页**（revid 192992–192995：atomic_fetch_xor / chrono day·weekday·month_weekday formatter）
- 本地已写好 + 矩阵跑通：**12 页**；官网提交 8 页被 403 冷却拦下待重试
- 矩阵：12 例 × 10 列；gcc16.2 真编真跑 12/12 rc=0
- 官网访问：提交 4 页后 403，已停手（纪律：间隔 ≥3-5s、遇 403 停手）

## Not Done（诚实）
- 8 页官网提交未完成（403 冷却）。其中 atomic/notify_all、notify_one、atomic_flag/notify_all 三页正文是
  `{{include page|...}}` 模板转嵌，真正 `{{example}}` 空位在 **Template:cpp/...** 页，待冷却后改编辑模板页。
- 剩余 904-12 页候选未做。
