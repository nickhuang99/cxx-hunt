# p1679r3-string-contains — std::basic_string::contains(), std::basic_string_view::contains() (FTM)*

**判定：支持**

- **规范**：P1679R3（std::basic_string::contains(), std::basic_string_view::contains() (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：给 string/string_view 增加 contains() 成员，避免 find()!=npos 的笨拙写法，与其它语言及 C++20 starts_with/ends_with 对齐。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：string/string_view/wstring contains(str,char,'') md5 45f3d559 same all 3
- **FTM**：__cpp_lib_string_contains

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
