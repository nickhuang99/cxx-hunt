# p2437r1-warning-directive — 支持

**判定：支持**

- **规范**：P2437R1（`#warning`）；cppreference `preprocessor/error.html`（本地 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/preprocessor/error.html`，`#warning` 自 C++23 为标准诊断指令）。
- **为什么引入**：`#warning` 早为各家扩展（GCC 标 `Yes*`），P2437R1 将其标准化，让 `#warning` 在所有标准 C++23 实现里合法并产生一条诊断。
- **用例**：`case.cpp`：`#warning "P2437R1: ..."` + `__cplusplus >= 202302L` 判定（运行返回 0）。另实测空 `#warning` 也三方接受（警告无文本）。
- **实测**（-std=c++23 -O0）：gcc 16.2 / clang 23.1.7 / ftlc 0.5.5 均 cc=0（各输出一条 warning；ftlc `warning: #warning ... [-Wcpp]`）、run_rc=0、md5 `d41d8cd98f00b204e9800998ecf8427e` 相同。
- **判定：支持**（三方一致）。
