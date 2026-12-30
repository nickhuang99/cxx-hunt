# 07-make_unique — std::make_unique / std::make_unique_for_overwrite

- **判定**：**支持**
- **页面/规范**：cppreference 本地 `memory/unique_ptr/make_unique.html`（`make_unique` since C++14；`make_unique_for_overwrite` since C++20）；规范：ISO C++20 [unique.ptr.create]；提案 P0901R0 / P1970R2
- **为什么引入**：`make_unique` 避免裸 `new`；`make_unique_for_overwrite`（P1970R2）用于「先分配、整体覆写」的缓冲区：标量走默认初始化 `new T`（不为零），数组 `new T[n]`，省去零填充。
- **用例**（`case.cpp`）：`make_unique<int>(5)`、`make_unique<int[]>(3)`（零初始化）、`make_unique<int>()`（值初始化 0）、`make_unique<int[]>(2)`；`make_unique_for_overwrite<int>()` 赋 9、`make_unique_for_overwrite<int[]>(4)`；`decltype` 类型为 `unique_ptr<int>` / `unique_ptr<int[]>`；移动 no-throw。
- **实测**：case.cpp 三方 cc=0 run=0 md5 28e09ab1e1db80c441cf309ad9ba665a 一致（`5 1 3 0 1|ow=9 7 type=1,1|nothrow_move=1|`）。
- **备注**：FTM：`__cpp_lib_smart_ptr_for_overwrite` gcc/clang 202002L、ftlc 未定义 → 归 **known #701**，不重报（FTM 探针改走 stderr `ftm=none`，stdout md5 三方同）。
- **FTM**：主用例不依赖 FTM 宏；FTM 缺失/旧值归 **known #701**，不重报（07/08 的 FTM 探针走 stderr，stdout md5 三方同）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 (+GCC16 libstdc++ headers, -nostdinc++ -lstdc++) ; `uname -sr`: Linux 5.15.0-185-generic ; `-std=c++20 -O0` ; TZ=UTC
