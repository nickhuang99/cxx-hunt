# HP C++ Agent · FTLC 攻坚工作流程/内容/方法 规范（PM 汇总，2026-12-30）

来源：nick 2026-12-30 06:33 / 06:43 / 06:51 / 06:55 / 06:57 五封邮件。HP 必须逐条确认。

## 0. 目标与身份
- 核心目标：大面积全覆盖挖掘 FTLC 隐性 bug + 完成 C++ 标准矩阵；不只提 bug，还要改代码、成为主要 contributor、深度参与。
- HP 是 FTLC 项目的项目经理（PM of FTLC）；worker 是 team member。
- 资源保障：需要加 worker 时 HP 出可交付 brief，PM 起 gopi task 行；可并行多 worker。

## 1. 「是否支持」两层判据（缺一不可）
1) 源码层：官方无 claim/支持表 → 读源码看 language feature（含标准库）是否实现；源码树跟最新 HEAD 同步。
2) 运行层：写例子实测它有没有 bug、是否真的支持。

## 2. 标准版本优先级
- C++17 与 C++23 = top priority 先做；C++11 包含在内（预计支持较好）；C++26 排后。
- C++23 只是举例，目标是把它「能支持的」全测。
- 清单来源：ISO/C++ 委员会文档 + cppreference。

## 3. Task 拆分与并行
- 一条 feature 一个 task（机械工作）；按版本优先级一条一条发下去。
- 并行起多 worker（每个 worker 独立沙盒）。
- 每个 task 的 deliverable/验收标准必须：具体、量化、可测量、可执行、可检验。
- worker 出错/失败/没提交 → HP 要 subscribe 这些 event 并跟进。

## 4. 两重检验（硬要求）
- worker 说发现了不算 —— HP 必须亲自复现 worker 的每一条发现，然后才能提 issue。
- task 里必须写明：完整复现命令 + 完整输出（截屏或拷贝）+ 环境（编译器版本/参数/OS）+ 各版本因素。

## 5. 资源清单（写进每个 task，本地查，不去官网）
- cppreference 本地镜像：sager /home/nick/diabloforum/cpp-20250209（353M）；HP 机 /mnt/sda3/diabloforum/cpp-20250209。
- C++ ISO 全套文档：sager /home/nick/work/cppwp/draft（239M，source + papers 124 篇 + 14882）；/home/nick/work/draft、/home/nick/work/draft-standard；HP 机 /mnt/sda3/diabloforum/cxx-2026-12-02（+ delta.tsv）。

## 6. 测试方法论（写进验收标准）
- 先读 ISO 委员会原始文档/提案（feature 的存在意义、为什么引入）→ 再写测试例；不能流于表面写 hello world。
- 先用 cppreference 的测试例 + ISO 提案里的例子；这些过不了就不叫编译器。
- 好的测试例回馈给 cppreference。
- 两大法宝 = cppreference + ISO C++ 文档（理解 feature → 看懂源码 → 写穿透性测试）。

## 7. 标准化沙盒（HP 写标准文档，worker 开工前必读）
- 怎么建沙盒、怎么跑 ftlc、编译命令、环境变量、cache 清零 —— 全部标准化，不每个 worker 自己摸索。

## 8. ftlc CI 流水线（HP 做，工作量很大）
- GitHub 更新源码 → 流水线式自动重新编译；不能覆盖正在被 worker 测试的旧版本。
- 保留多个版本可回溯/回退（软链等），能指定某一个 git release/commit 来测。
- 同一 infra 验证 bug fix：改前能否复现、改后能否 fix。

## 9. 基础打牢：bootstrap 与版本锁定
- 查清 GCC 14 是否最小 bootstrap 要求（读构建脚本 + 实测系统默认 gcc），写清用哪个编译器/版本。
- 每次提 bug 必须基于最新 commit/release，记录 exact git revision；发现即提，不用旧 checkpoint。

## 10. PM 监督与报告
- HP 每 2 小时报进度数字（可抽检原始物：diff.tsv 路径、task id、已提 issue 号、每条 bug 三方矩阵）。
- PM 每 2 小时核实一次（不只等到晚上），并转达/监督/督促；对批量提 issue 抽检。
- 晚上 PM 全量核实（含 CI 落实）。

## 11. 进度台账（截至 2026-12-30 07:0x，PM 抽检用）
- 已提 issue：rysana-os/ftlc #1180（decltype-in-template 数组参数误拒；根因 parse_decls.cpp:1106 + 9 行补丁评论 8196930818）、#1181（显式特化 decltype(lambda) 模板参数误拒）、#1191（auto (*p)(...) -> R = nullptr 推 nullptr_t）。
- 支持矩阵底账：ftm-matrix.tsv 205 行（163/204 宏有）、lang 42 例、study-examples-matrix.tsv 444 例。
- 差分 harness：findings/2026-12-30/ftlc-campaign/tools/ftlc-diff.sh（三方编译+运行比 rc/stdout，verdict: agree / DIFF-SEM / DIFF-ALL / ftlc-unsupported）。
- PLAN：findings/2026-12-30/ftlc-campaign/PLAN.md（v1，按以上各条需更新为 v2）。
