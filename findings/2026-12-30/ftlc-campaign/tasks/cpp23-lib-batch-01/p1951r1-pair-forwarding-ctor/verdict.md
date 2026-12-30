# p1951r1-pair-forwarding-ctor — Default template arguments for std::pair's forwarding constructor

**判定：支持**

- **规范**：P1951R1（Default template arguments for std::pair's forwarding constructor）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：给 std::pair 的转发构造函数补默认模板参数，使 pair<T1,T2>(u,v) 可用隐式转换构造（此前需显式写类型导致无法使用花括号/隐式转换）。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：pair<string,int> from ('abc',42) implicit conv + pair<long,double> + pair<const int,string> md5 0be95ede same all 3
- **FTM**：(no macro)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
