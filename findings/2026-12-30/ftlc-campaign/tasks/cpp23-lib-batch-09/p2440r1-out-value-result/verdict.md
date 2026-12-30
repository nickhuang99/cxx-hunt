# p2440r1-out-value-result — ranges::out_value_result

**判定：支持**

- **规范**：P2322R6；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/algorithm/ranges/return types/out value result.html`。
- **为什么引入**：result type pairing an output iterator with a value; alias ranges::iota_result.
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：3-way cc=0 run md5 16130c48cc1b57cf9d7f429c7606ae3d; aggregate/CTAD/conversion/sizeof; iota_result alias is_same_v + iota returns it
- **FTM**：—

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-JZFtgT (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
