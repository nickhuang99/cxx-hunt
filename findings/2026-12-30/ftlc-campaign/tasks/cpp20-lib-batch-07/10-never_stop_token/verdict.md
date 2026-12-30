# 10-never_stop_token — std::never_stop_token (P2300R10/C++26)

**判定：拒绝**

- **规范**：P2300R10/C++26；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/never_stop_token.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：永远不可取消的令牌类型（C++26 新增）；-std=c++20 下三方均不存在。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；三方 md5 9ba1736da8ac8eba612209ec13ffd55f，输出 `'macro_absent\n'`。
- **FTM**：__cpp_lib_jthread=201911L __cpp_lib_semaphore=201907L __cpp_lib_latch=201907L __cpp_lib_barrier=201907L（三方同）
- **依据/备注**：反例 repro_std_never_stop_token.cpp（直接写 std::never_stop_token）：gcc_cc=1 clang_cc=1 ftlc_cc=1；gcc: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/10-never_stop_token/repro_std_never_stop_token.cpp:5:10: error: 'never_stop_token' ；clang: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/10-never_stop_token/repro_std_never_stop_token.cpp:5:10: error: no type named 'neve；ftlc: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/10-never_stop_token/repro_std_never_stop_token.cpp:5:5: error: use of undeclared id。该类型按 cppreference 是 C++26（P2300R10 的 never_stop_token），-std=c++20 下三方一致拒绝；-std=c++26 下三方也都不含它 → 非 DIFF。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-6crnbK
