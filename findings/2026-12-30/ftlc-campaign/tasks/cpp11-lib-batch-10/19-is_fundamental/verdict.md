# 19-is_fundamental — 支持

**feature**：is_fundamental · **页面**：`cpp/types/is_fundamental` · **paper**：C++11 <type_traits> (TR1/Boost origin, ISO 14882:2011 §20.9)
- **规范/为什么引入**：引入动机：C++11 把 <type_traits> 的 UnaryTypeTrait 类别判别纳入标准库（源自 TR1/Boost），用于编译期重载/分派（ISO 14882:2011 §20.9 [meta.rel]/[meta.unary.prop]）。 本地 cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_fundamental.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **用例**：`case.cpp`：is_fundamental：算术类型、void、nullptr_t（含 cv）为 true；指针、引用、数组、类、union、enum、函数类型为 false。 写有正反两面的 `static_assert`（编译期判据，若库给错值即编译失败）与运行期打印（`-O0` 实证）。
- **三方实测**：`-std=c++11 -O0`，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7：gcc cc=0 run=0、clang cc=0 run=0、ftlc cc=0 run=0，stdout md5 `66f7d6c55ee2` 三方逐字节一致 → **支持**。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`，沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`。
- **查重**：不适用（无 DIFF）。
