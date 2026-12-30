# 14-p1135r6-atomic-wait-latch-barrier — Atomic waiting and notifying, std::counting_semaphore, std::latch and std::barrier (FTM)* x6

**判定：支持**

- **规范**：P1135R6；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/latch.html ; thread/barrier.html ; thread/counting_semaphore.html ; atomic/atomic_wait.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：atomic::wait/notify + latch / barrier / counting_semaphore 线程协调原语。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**atomic wait/notify_one 跨线程、latch(3) count_down+wait（再 wait 安全）、barrier(2) 两阶段 completion 函数计数=2、counting_semaphore<4>(0) try_acquire=0/release(2)/acquire×2 后 try=0、binary_semaphore；三方 md5 362aed96f346。n14neg（latch(0)）与 n05 类探针一致。**
- **FTM**：__cpp_lib_atomic_wait=201907L, __cpp_lib_latch=201907L, __cpp_lib_barrier=201907L, __cpp_lib_semaphore=201907L (all 3)
- **依据/备注**：case.cpp: three-way cc=0 run=0 same stdout md5 362aed96f34692bd861c299887f8110f (atomic=1\nlatch_ok=1\nbarrier_phases=2\ntry0=0\nsem_after=0\nbin=1\n)
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
