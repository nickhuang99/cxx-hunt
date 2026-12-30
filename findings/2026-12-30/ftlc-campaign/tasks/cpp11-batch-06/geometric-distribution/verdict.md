# geometric-distribution — geometric_distribution

**判定：支持**

- **规范**：geometric_distribution；C++11 标准库 Numerics 章节 [rand.dist.bern.geo] 29.6.8.3.4；论文 N1933（C++11 随机数库的标准化提案是 N1932 工作稿 + N1933 理由书，fenv 随 C99 纳入 <cfenv>）；cppreference `cpp/numeric/random/geometric_distribution.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（rand.dist.*.html / rand.device.html）。
- **为什么引入**：[rand.dist.bern.geo] 29.6.8.3.4；几何分布（首次成功前的失败计数）。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；本目录其余 `*.cpp` 为探针/最小复现，见 result.txt 的 ## 分节。
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run: gcc=0 clang=0 ftlc=0；case.cpp stdout md5 gcc=09ea665a78d4 clang=09ea665a78d4 ftlc=09ea665a78d4（run_same=true）。
- **判定依据**：case.cpp（非负/均值带、p、min/max、p 接近 1 时多为 0、param 重设）+ 探针 stream-eq/reset：三方 cc=0 run=0 输出相同。注意 p=1.0 是 libstdc++ 的 assert 非法参数（gcc 运行 abort），用例改用 p=.999999 以保三方都可运行。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm（brief 口径的 clang 在本机会经 /usr/include/c++/11/fenv.h 探到 gcc-12 头并因缺 -lm 报 libm DSO，故补 -nostdinc++、显式 /usr/include 与 -lm；gcc/ftlc 无此问题）。
