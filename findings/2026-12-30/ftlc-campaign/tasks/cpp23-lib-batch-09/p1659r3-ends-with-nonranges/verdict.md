# p1659r3-ends-with-nonranges — string/string_view::ends_with

**判定：支持**

- **规范**：P0457R2；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/ends with.html`。
- **为什么引入**：—（同页非 ranges 名是 C++20 P0457R2 的 string_view::ends_with）
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：member string_view/string ends_with identical all 3 (md5 1f984e9395b12ba3fa4fa88b335ec692)
- **FTM**：__cpp_lib_starts_ends_with=201711L (all 3 same)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
