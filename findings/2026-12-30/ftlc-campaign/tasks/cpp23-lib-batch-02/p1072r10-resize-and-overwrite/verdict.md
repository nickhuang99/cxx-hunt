# p1072r10-resize-and-overwrite — basic_string::resize_and_overwrite (P1072R10)

**判定：支持**

- **规范**：cppreference `string/basic_string/resize_and_overwrite.html`；提案 P1072R10。
- **为什么引入**：允许在单次调用内就地重写字符串缓冲并返回新长度，避免 resize 后再写入的二次零初始化。
- **正例**：case.cpp：增长到 8 并写 'a'..'h'；返回 n 保留前缀；返回 0 清空；等长原地改写末字符；三方 cc=0 run_rc=0 md5 b1626692d8a875175addc8c7d43d1206 一致。
- **边界/负例**：未单独写负例（API 是普通成员模板，无语法扩展）。
- **FTM**：`__cpp_lib_string_resize_and_overwrite`: ftlc=202110L, gcc=202110L, clang=202110L（一致）。
- **结论**：支持 — 正例三方一致；FTM 一致。
