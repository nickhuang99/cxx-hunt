# p1048r1-is-scoped-enum — std::is_scoped_enum (FTM)*

**判定：支持**

- **规范**：P1048R1（std::is_scoped_enum (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：提供类型特征 std::is_scoped_enum，区分 scoped 与 unscoped 枚举（此前只能用 is_convertible 技巧），使重载/约束能按枚举种类分派。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：is_scoped_enum_v: Plain=0 Scoped=1 Scoped2=1 int=0; neg_unscoped_with_base (enum Fixed:int)=0 all 3
- **FTM**：__cpp_lib_is_scoped_enum

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
