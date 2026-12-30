# p1425r4-stack-queue-iter-ctor — Iterator pair constructors for std::stack and std::queue (FTM)*

**判定：支持**

- **规范**：P1425R4（Iterator pair constructors for std::stack and std::queue (FTM)*）；cppreference `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/`（compiler_support/23.html 及对应 feature 页）。
- **为什么引入**：给 std::stack 与 std::queue 增加迭代器区间构造函数（与其它容器一致），能直接用源容器的 begin/end 构造适配器。
- **用例**：`case.cpp`（穿透性：典型用法 + 边界/反例；反例在 `neg_*.cpp`，见 result.txt / 批次 README）。
- **实测**（-std=c++23 -O0）：gcc_cc=0 clang_cc=0 ftlc_cc=0 run_same=true；详见 result.txt 与 cmd.txt
- **依据/备注**：stack/queue iterator-pair ctors (vector, deque, list) md5 bd06cca9 same all 3
- **FTM**：(no macro)

env: ftlc 0.5.5 (x64-linux) / gcc (GCC) 16.2.0 / clang 23.1.7 ; uname -sr: Linux 5.15.0-185-generic
sandbox: /tmp/ftlc-worker-SPA2Cl (mktemp -d /tmp/ftlc-worker-XXXXXX; 中间文件仅在此)
