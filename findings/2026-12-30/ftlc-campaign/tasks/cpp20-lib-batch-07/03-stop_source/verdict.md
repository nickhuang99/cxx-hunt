# 03-stop_source — std::stop_source (P0660R10)

**判定：支持**

- **规范**：P0660R10；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/stop_source.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：取消状态的持有方，request_stop 幂等且对所有 token 可见。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；三方 md5 2791f4f5a050b6542fe7763d4dd30606，输出 `'poss=1 req=0\nr1=1 r2=0 req=1\ntok=1\nnone=0 0 0\nshared=1 1\nbefore=0 after=1\n'`。
- **FTM**：__cpp_lib_jthread=201911L __cpp_lib_semaphore=201907L __cpp_lib_latch=201907L __cpp_lib_barrier=201907L（三方同）
- **依据/备注**：反例 neg_case.cpp 三方均拒: gcc_cc=1 clang_cc=1 ftlc_cc=1；gcc: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/03-stop_source/neg_case.cpp:3:57: error: no match for 'operator=' (operand types ar；clang: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/03-stop_source/neg_case.cpp:3:55: error: no viable overloaded '='；ftlc: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/03-stop_source/neg_case.cpp:3:57: error: no matching constructor for call to 'std::。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-6crnbK
