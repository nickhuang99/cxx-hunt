# 20-quoted — 支持

**feature**：std::quoted · **paper**：N3654 · **std**：C++14（[quoted.manip]）· **page**：io/manip/quoted
- **规范/为什么引入**：cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/io/manip/quoted.html`；N3654 提供 std::quoted：输出时加分隔符并转义内部 delimiter/escape，输入时解析并还原，用于字符串的往返读写（含空格/引号）。
- **用例**：`case.cpp`：含 `"` 与 `\` 的 payload 输出与输入往返；空串 `""`；自定义 delimiter/escape ('|','#'）；输入含转义序列；const char* 输出与 mutable string 输入重载。
- **三方实测**：gcc/clang/ftlc 全部 cc=0, run=0，stdout md5 `35a611f2a2372bed892e57fc9751e483` 三方一致 → **支持**。
- **探针**：`neg_quoted_int.cpp`（`std::quoted(int)`）三方 cc=1 都拒。
- **备注**：FTM `__cpp_lib_quoted_string_io` 201304L(gcc)/201304(clang)/201304L(ftlc) 一致。与 cpp14-lib-batch-01 10-quoted 结论相同（支持）。
- **环境**：ftlc 0.5.5 (x64-linux) (source HEAD 04df8fc49ed8) / gcc (GCC) 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；`-std=c++14 -O0`，ftlc FTLC_NOCACHE=1。
