# 11-n3891-shared_timed_mutex-ftm — 支持（FTM 属 known #701）

**feature**：std::shared_timed_mutex (FTM) · **paper**：N3891
- **规范/为什么引入**：N3891 修订 shared_timed_mutex 的措辞（LWG 相关 wording fix，无 API 变化），对应功能测试宏 `__cpp_lib_shared_timed_mutex = 201402L`。
- **用例**：`case.cpp`：`try_lock` / `try_lock_shared` / `try_lock_for` / `try_lock_shared_until` 均成功 + 打印 FTM。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，`ok=1111` 一致；**唯一差异**是 FTM 行：gcc/clang `ftm=201402L`，ftlc `ftm=absent`（`-dM -E` 确认 ftlc `-std=c++14` 不定义 `__cpp_lib_shared_timed_mutex`）。
- **判定**：**支持**（功能三方一致）；FTM 缺失属 issue **#701**（已核实其正文列出 `__cpp_lib_shared_timed_mutex` 在 43 个未定义宏中）→ 不重复报新 issue。`run_same=false` 因 FTM 输出行不同。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`。
