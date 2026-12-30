# 02-max_align_t — 支持

**feature**：max_align_t · **页面**：`cpp/types/max_align_t` · **paper**：N/A (C++11 <cstddef>, ISO 14882:2011 §18.2)
- **规范/为什么引入**：引入动机：为任意对象提供统一对齐上限，malloc 返回的指针对齐至少等于 max_align_t（ISO 14882:2011 §18.2 [support.types]）。 本地 cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/max_align_t.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **用例**：`case.cpp`：std::max_align_t：对齐要求不小于任何标量类型的标准布局平凡类型。 写有正反两面的 `static_assert`（编译期判据，若库给错值即编译失败）与运行期打印（`-O0` 实证）。
- **三方实测**：`-std=c++11 -O0`，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7：gcc cc=0 run=0、clang cc=0 run=0、ftlc cc=0 run=0，stdout md5 `0c26c57eb9e5` 三方逐字节一致 → **支持**。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`，沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`。
- **查重**：不适用（无 DIFF）。
