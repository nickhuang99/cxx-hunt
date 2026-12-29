# p0002r1-remove-operator-inc-bool — 支持

**判定：支持**

- **规范**：P0002R1（Remove deprecated `operator++(bool)`）；cppreference `language/operator_incdec.html`（本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/operator_incdec.html`）；C++98 已弃用，C++17 移出。
- **为什么引入**：`++bool` 在 C++17 前被弃用已久，保留 `bool` 上的自增/自减语义（`true++` 变 `false`）容易误用，直接删除。
- **用例**：`case.cpp` 覆盖普通 `int` 与自定义 `operator++()/operator++(int)` 的典型用法（合法）；`ext_inc_bool.cpp` 是反例：对 `bool` 执行 `++flag`/`flag++`，C++17 必须拒绝。
- **实测**（-std=c++17 -O0）：
  - case.cpp：gcc_cc=0 clang_cc=0 ftlc_cc=0，三方运行 rc=0 且输出逐字节相同（md5 881a1677ca1ac5dd17e326e5986f5440，`i=2 j=2 counter=11`）。
  - ext_inc_bool.cpp（反例）：gcc_cc=1 clang_cc=1 ftlc_cc=1，三方均报 "forbidden in C++17"（ftlc: `use of an operand of type 'bool' in 'operator++' is forbidden in C++17`）；拒绝行为一致。
- **判定：支持**（正例同一输出，反例三方一致拒绝）。
