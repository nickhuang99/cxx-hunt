# 16-stop_token-operator_cmp — operator==(std::stop_token) (P0660R10)

**判定：支持**

- **规范**：P0660R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/stop_token/operator_cmp.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：两个 token 相等当且仅当引用同一取消状态。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；三方 md5 09bfe168a4ea270bbdc3670b9b387606，输出 `'same=1 diff=0\nne=0 1\nstill=1\nempty=1 0\nswapped=1\n'`。
- **FTM**：__cpp_lib_jthread=201911L __cpp_lib_semaphore=201907L __cpp_lib_latch=201907L __cpp_lib_barrier=201907L（三方同）
- **依据/备注**：反例 neg_case.cpp 三方均拒: gcc_cc=1 clang_cc=1 ftlc_cc=1；gcc: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/16-stop_token-operator_cmp/neg_case.cpp:3:68: error: no match for 'operator==' (ope；clang: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/16-stop_token-operator_cmp/neg_case.cpp:3:68: error: invalid operands to binary exp；ftlc: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/16-stop_token-operator_cmp/neg_case.cpp:3:68: error: invalid operands 'std::stop_to。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-6crnbK
