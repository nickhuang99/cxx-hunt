# p1272r4-byteswap — std::byteswap

**判定：支持**

- **规范**：P1272R4；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/byteswap.html`。
- **为什么引入**：reverse the bytes of an integer (endianness conversion) as constexpr.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 e29e191666d01adba42b17da004ffd91; 8/16/32/64-bit signed+unsigned + constexpr static_assert; neg float arg rejected by all 3
- **FTM**：__cpp_lib_byteswap=202110L (all 3 same)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
