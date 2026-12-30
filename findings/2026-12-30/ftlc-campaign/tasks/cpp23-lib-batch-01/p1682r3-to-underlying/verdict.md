# p1682r3-to-underlying — std::to_underlying (FTM)*

**判定：支持**

- **规范**：P1682R3（std::to_underlying (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：提供 std::to_underlying，安全地把枚举转换到其底层类型（替代 static_cast<underlying_type_t<E>>），便于比较/序列化/位运算。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：to_underlying preserves underlying type (unsigned char) and signed value: md5 d3803a4d same all 3; neg_non_enum.cpp rejected by all 3
- **FTM**：__cpp_lib_to_underlying

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
