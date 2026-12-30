# 03-nullptr_t — 支持

**feature**：nullptr_t · **页面**：`cpp/types/nullptr_t` · **paper**：N2431
- **规范/为什么引入**：引入动机：用独立类型的 nullptr 取代 0/NULL 造成的重载歧义与整数推导问题（N2431，ISO 14882:2011 §18.2）。 本地 cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/nullptr_t.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **用例**：`case.cpp`：std::nullptr_t = decltype(nullptr)，独立于指针/成员指针类型，可隐式转任意指针。 写有正反两面的 `static_assert`（编译期判据，若库给错值即编译失败）与运行期打印（`-O0` 实证）。
- **三方实测**：`-std=c++11 -O0`，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7：gcc cc=0 run=0、clang cc=0 run=0、ftlc cc=0 run=0，stdout md5 `93f3652a3089` 三方逐字节一致 → **支持**。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`，沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`。
- **查重**：不适用（无 DIFF）。
