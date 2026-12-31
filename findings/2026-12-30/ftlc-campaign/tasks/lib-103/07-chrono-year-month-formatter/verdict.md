# 07-chrono-year-month-formatter - std::formatter<std::chrono::year_month>

**判定：DIFF**

- **feature**：std::formatter<std::chrono::year_month>（P2592R3）
- **page**：cppreference `en/cpp/chrono/year month/formatter.html`；本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year month/formatter.html`
- **标准**：-std=c++26 -O0

| 编译器 | cc | run | stdout md5(12) | stdout |
|---|---|---|---|---|
| gcc | 124 | None | - | `` |
| clang | 124 | None | - | `` |
| ftlc | 0 | 0 | 415e3dcaf10f | `[2025/Dec]\n` |
- gcc error: `TIMEOUT`
- clang error: `TIMEOUT`
- clang 列说明：clang 22.1.8 在 -std=c++26 下因 libstdc++ 16.2.0 的 `_CwOperators`（constant_wrapper, deducing-this）触发断言 `isPRValue()` 崩溃（ExprClassification.cpp:72），故以 clang 23.1.7 对照列（cc=124 run=None）作为 clang 判定
- **三方同输出**：false
- **备注**：known? 本地 issue 命中: #730, #753, #776, #778
- **环境**：ftlc 0.5.9 (x64-linux official) / g++ (GCC) 16.2.0 / clang 22.1.8 / clang 23.1.7 (control) / Linux 5.15.0-185-generic；`FTLC_NOCACHE=1`；沙盒 /tmp（mktemp）
