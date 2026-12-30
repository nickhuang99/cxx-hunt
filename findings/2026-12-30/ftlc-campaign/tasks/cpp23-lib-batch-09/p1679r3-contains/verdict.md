# p1679r3-contains — string/string_view::contains

**判定：支持**

- **规范**：P1679R3；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/contains.html`。
- **为什么引入**：—（同页非 ranges 名 contains 为 C++23 P1679R3 的 string(_view)::contains）
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：string/string_view contains (char*, char, empty view) identical all 3 (md5 fdfad2e5cda34d3090fa6f43d66dc2d7)
- **FTM**：__cpp_lib_string_contains=202011L (all 3 same)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
