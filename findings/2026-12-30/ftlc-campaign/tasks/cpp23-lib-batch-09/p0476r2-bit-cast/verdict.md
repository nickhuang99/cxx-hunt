# p0476r2-bit-cast — std::bit_cast()

**判定：支持**

- **规范**：P0476R2；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/bit cast.html`。
- **为什么引入**：constexpr-safe type punning between trivially-copyable same-size types (replaces memcpy/reinterpret_cast UB).
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：constexpr static_assert 0x3f800000 + double/bytes round-trip identical all 3 (md5 5140b43569e120ac10696523fd4f28b6); neg sizeof mismatch bit_cast<uint64_t>(float) rejected by all 3
- **FTM**：__cpp_lib_bit_cast=201806L (all 3 same)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
