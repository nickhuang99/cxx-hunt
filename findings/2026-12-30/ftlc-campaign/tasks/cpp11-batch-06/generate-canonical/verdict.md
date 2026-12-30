# generate-canonical — generate_canonical

**判定：支持**

- **规范**：generate_canonical；C++11 标准库 Numerics 章节 [rand.util.canonical] 29.5.6；论文 N1933（C++11 随机数库的标准化提案是 N1932 工作稿 + N1933 理由书，fenv 随 C99 纳入 <cfenv>）；cppreference `cpp/numeric/random/generate_canonical.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（rand.util.canonical.html）。
- **为什么引入**：[rand.util.canonical] 29.5.7；把任意 UniformRandomBitGenerator 输出映射到 [0,1) 的实数值，供 uniform_real_distribution 等复用。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；本目录其余 `*.cpp` 为探针/最小复现，见 result.txt 的 ## 分节。
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run: gcc=0 clang=0 ftlc=0；case.cpp stdout md5 gcc=ddb86f46d048 clang=ddb86f46d048 ftlc=ddb86f46d048（run_same=true）。
- **判定依据**：case.cpp（double/53 位 10000 次全在 [0,1)、均值 0.4~0.6、bits=24、float/10）三方一致；另探针（9 个引擎的 canonical 双精度/float/long double）gcc==ftlc 逐字节一致；clang 与二者差异来自 clang 用 /usr/include/c++/11 旧 libstdc++ 头（同源不同版本），非 ftlc 差异。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm（brief 口径的 clang 在本机会经 /usr/include/c++/11/fenv.h 探到 gcc-12 头并因缺 -lm 报 libm DSO，故补 -nostdinc++、显式 /usr/include 与 -lm；gcc/ftlc 无此问题）。
