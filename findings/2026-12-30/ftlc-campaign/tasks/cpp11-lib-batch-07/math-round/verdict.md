# math-round — std::round / roundf / roundl / lround / llround / lroundf / llroundf / lroundl / llroundl

**判定：支持**

- **规范**：[std::round / roundf / roundl / lround / llround / lroundf / llroundf / lroundl / llroundl]；论文 C99/C++11 [c.math]；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/round.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **为什么引入**：[c.math] C99 引入的 round 家族（半数远离零）+ lround/llround 整型返回重载，C++11 起 std:: 限定名可用。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；`result.txt` 按 `## <file>` 分节记录每个 .cpp 的三方结果。
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：case.cpp gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc=0 clang=0 ftlc=0；stdout md5 gcc=3466e4cefabe clang=3466e4cefabe ftlc=3466e4cefabe（run_same=true）。
- **判定依据**：case.cpp（±2.5、±2.4、-0.4→-0.0、roundf/roundl、六个 lround/llround 重载、±inf/nan、大数、整值）三方 cc=0 run=0 同输出 md5 3466e4cefabe。
- **FTM**：无专属 feature-test 宏；FTM 值差异属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu -isystem .../backward -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm（brief 口径的 clang 头路径在本机不存在且缺 -lm 报 libm DSO，故改用 gcc16 头 + -lm；与 batch-06 做法不同，已实测三方输出一致）。
