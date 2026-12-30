# 04-type_index — 支持

**feature**：type_index · **页面**：`cpp/types/type_index` · **paper**：N3077
- **规范/为什么引入**：引入动机：type_info 不可拷贝且无 operator<，无法直接作为 map/unordered_map 键（N3077，ISO 14882:2011 §20.15 [type.index]）。 本地 cppreference 镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/type_index.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **用例**：`case.cpp`：std::type_index：包装 std::type_info 的可拷贝/可比较值类型，可用作关联/无序容器键（含 std::hash 特化）。 写有正反两面的 `static_assert`（编译期判据，若库给错值即编译失败）与运行期打印（`-O0` 实证）。
- **三方实测**：`-std=c++11 -O0`，ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7：gcc cc=0 run=0、clang cc=0 run=0、ftlc cc=0 run=0，stdout md5 `7038084f21c4` 三方逐字节一致 → **支持**。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`，沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`。
- **查重**：不适用（无 DIFF）。
