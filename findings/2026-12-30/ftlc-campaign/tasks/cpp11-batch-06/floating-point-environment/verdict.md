# floating-point-environment — Floating-point environment

**判定：支持**

- **规范**：Floating-point environment；C++11 标准库 Numerics 章节 [cfenv] 29.3；论文 N1933（C++11 随机数库的标准化提案是 N1932 工作稿 + N1933 理由书，fenv 随 C99 纳入 <cfenv>）；cppreference `cpp/numeric/fenv.html, numeric/fenv/fegetenv.html ... feupdateenv.html, FE_DFL_ENV.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（cfenv.html）。
- **为什么引入**：C++11 把 C99 浮点环境（<cfenv>：舍入模式、异常标志、save/restore）纳入标准库，[cfenv] 29.3；动机是在 C++ 里可靠地控制/恢复 FPU 状态、检测 over/underflow/invalid。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；本目录其余 `*.cpp` 为探针/最小复现，见 result.txt 的 ## 分节。
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run: gcc=0 clang=0 ftlc=0；case.cpp stdout md5 gcc=81a0db6643d1 clang=81a0db6643d1 ftlc=81a0db6643d1（run_same=true）。
- **判定依据**：case.cpp（fegetenv/fesetround/feraiseexcept/fetestexcept/feclearexcept/fesetenv/FE_DFL_ENV + 真实 1/0 触发 FE_DIVBYZERO）与 probe_extra.cpp（fesetexceptflag/feholdexcept/feupdateenv/四种舍入模式/FE_DFL_ENV 清标志）三方 cc=0 run=0 且 stdout 逐字节相同。注意：-O2 下 #pragma STDC FENV_ACCESS ON 常折叠丢弃 FE_OVERFLOW 属已关闭 known #725（-O0 同批口径下三方一致，probe_fenv_access_overflow.cpp）。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm（brief 口径的 clang 在本机会经 /usr/include/c++/11/fenv.h 探到 gcc-12 头并因缺 -lm 报 libm DSO，故补 -nostdinc++、显式 /usr/include 与 -lm；gcc/ftlc 无此问题）。
