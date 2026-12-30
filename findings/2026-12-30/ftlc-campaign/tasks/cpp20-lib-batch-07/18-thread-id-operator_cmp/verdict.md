# 18-thread-id-operator_cmp — thread::id 比较运算符(含<=>) (C++11/C++20)

**判定：支持**

- **规范**：C++11/C++20；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/thread/id/operator_cmp.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：线程 id 全序，可作有序容器键；C++20 增 <=>。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；三方 md5 45423b71434ae2b7b7ab6a85473e6488，输出 `'self=1 eq=1\nvs_main=1 ne=0\nord=1\nspaceship=1\nset=1\n'`。
- **FTM**：__cpp_lib_jthread=201911L __cpp_lib_semaphore=201907L __cpp_lib_latch=201907L __cpp_lib_barrier=201907L（三方同）
- **依据/备注**：反例 neg_case.cpp 三方均拒: gcc_cc=1 clang_cc=1 ftlc_cc=1；gcc: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/18-thread-id-operator_cmp/neg_case.cpp:3:50: error: no match for 'operator==' (oper；clang: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/18-thread-id-operator_cmp/neg_case.cpp:3:50: error: invalid operands to binary expr；ftlc: /home/nick/workspace/01a2c5a4-d273-746f-963b-7d97e0c969f7/findings/2026-12-30/ftlc-campaign/tasks/cpp20-lib-batch-07/18-thread-id-operator_cmp/neg_case.cpp:3:50: error: invalid operands 'std::thread::。
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-6crnbK
