# 07-header-shared-mutex — 支持（+ DIFF 观察：std::shared_mutex（C++17 类型）在 ftlc -std=c++14 被接受）

**feature**：<shared_mutex> header · **std**：C++14（[shared.mutex.syn]；C++17 版本 [shared.mutex]）· **page**：header/shared mutex
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/shared_mutex.html`；C++14 该头提供 shared_timed_mutex/shared_lock，C++17 增加 shared_mutex/lock_guard/unique_lock 包含。
- **用例**：`case.cpp`：C++14 可用的 shared_timed_mutex、shared_lock、lock_shared/unlock_shared、shared_lock move-only（is_move_constructible / !is_copy_constructible）。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `26eeb7d4ad475679cf95bde68efe25ec` 三方一致 → **支持**（C++14 部分）。
- **探针**：`neg_shared_mutex_cxx17.cpp`（`std::shared_mutex` under -std=c++14）gcc=clang cc=1（'shared_mutex' is not a member of 'std'），ftlc cc=0 → **DIFF（std-mode leak）**：ftlc 把 -std=c++14 当 C++17/23 编译（`__cplusplus=202302L`，docs/differences.md:33-35 声明「Every -std=c++ below c++26 compiles C++23」）。与已知 std-mode leak 同族（#1329/#1330/#1332/#1233/#1301），非本批新问题；记录不新开 issue（#701 不涉及）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
