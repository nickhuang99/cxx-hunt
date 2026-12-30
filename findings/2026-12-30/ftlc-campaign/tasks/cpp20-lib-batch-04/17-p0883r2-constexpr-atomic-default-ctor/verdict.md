# 17-p0883r2-constexpr-atomic-default-ctor — constexpr default constructor of std::atomic and std::atomic_flag (FTM)*

**判定：DIFF**

- **规范**：P0883R2；cppreference 本地：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomic/atomic/atomic.html ; atomic/atomic_flag/atomic_flag.html`；ISO 草案目录：`/mnt/sda3/diabloforum/cxx-2026-12-02/`（本批无 P 提案 PDF，条文以 cppreference 镜像 + 标准条款引用为准）
- **为什么引入**：atomic/atomic_flag 默认构造 constexpr 且值初始化底层对象（C++20 前不初始化）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）；详细矩阵见 `result.txt`，复现命令见 `cmd.txt`。
- **实测**（-std=c++20 -O0；ftlc 0.5.5 FTLC_NOCACHE=1 / gcc 16.2.0 / clang 23.1.7+GCC16 libstdc++）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；**正例 case.cpp：constexpr std::atomic<int> ai{} 与 constexpr std::atomic_flag af{} 均可常量求值默认构造（P0883R2）、运行时 std::atomic<int>{}/long{}/float{} 值初始化 0、atomic_flag 默认构造为 clear、is_lock_free=1；三方 md5 13d0faf3a556。**反例 repro_min.cpp/n17load.cpp**：`constexpr std::atomic<int> ai{}; static_assert(ai.load()==0);` C++20 的 atomic::load 不是 constexpr → gcc/clang cc=1；ftlc cc=0，仅警告 'static assertion not checked: FTLC cannot evaluate ... [-Wstatic-assert-unchecked]' 并让静态断言通过。见 issue-draft.md（属 static_assert 跳过家族 #410/#888/#925/#1223）。**
- **FTM**：__cpp_lib_atomic_value_initialization=201911L (all 3)
- **依据/备注**：正例 case.cpp 三方 cc=0 同输出（md5 13d0faf3a556：value-init 0 flag clear）。反例 n17load/repro_min.cpp：`constexpr std::atomic<int> ai{}; static_assert(ai.load()==0);` C++20 的 atomic::load 非 constexpr，gcc/clang cc=1；ftlc cc=0 仅 warning 'static assertion not checked: FTLC cannot evaluate'（-Wstatic-assert-unchecked），静态断言被跳过 → DIFF，属 static_assert 未求值跳过家族（#410/#888/#925/#1223 同类），issue-draft.md 注明可能合并
- **环境**：ftlc 0.5.5 (x64-linux) / gcc 16.2.0 / clang 23.1.7 ; Linux 5.15.0-185-generic ; 沙盒 /tmp/ftlc-worker-tNXMzh
