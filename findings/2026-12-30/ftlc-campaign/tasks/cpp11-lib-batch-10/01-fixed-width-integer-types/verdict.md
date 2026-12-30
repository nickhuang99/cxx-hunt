# 01-fixed-width-integer-types — 支持

**feature**：Fixed width integer types · **页面**：`cpp/types/integer` · **paper**：N/A (C++11 <cstdint>, ISO 14882:2011 §18.4.1)
- **规范/为什么引入**：引入动机：C++11 前无法保证整型宽度，C++11 用 <cstdint> 给出精确宽度与极限宏（N, ISO 14882:2011 §18.4.1 [cstdint.syn]）。 本地 cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/integer.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **用例**：`case.cpp`：[cstdint] 的定宽/最小/最快整型（int8_t…int64_t、int_leastN_t、int_fastN_t、intmax_t、intptr_t/uintptr_t）及 INT8_C 等宏。 写有正反两面的 `static_assert`（编译期判据，若库给错值即编译失败）与运行期打印（`-O0` 实证）。
- **三方实测**：`-std=c++11 -O0`，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7：gcc cc=0 run=0、clang cc=0 run=0、ftlc cc=0 run=0，stdout md5 `a094aff66d37` 三方逐字节一致 → **支持**。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`，沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`。
- **查重**：不适用（无 DIFF）。
