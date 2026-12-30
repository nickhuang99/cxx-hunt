# linear-congruential-engine — linear_congruential_engine

**判定：DIFF**

- **规范**：linear_congruential_engine；C++11 标准库 Numerics 章节 [rand.eng.lcong] 29.5.4.2；论文 N1933（C++11 随机数库的标准化提案是 N1932 工作稿 + N1933 理由书，fenv 随 C99 纳入 <cfenv>）；cppreference `cpp/numeric/random/linear_congruential_engine.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（rand.eng.lcong.html）。
- **为什么引入**：[rand.eng.lcong] 29.5.4.2；标准化的线性同余引擎（minstd_rand0/minstd_rand 预定义）。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；本目录其余 `*.cpp` 为探针/最小复现，见 result.txt 的 ## 分节。
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run: gcc=0 clang=0 ftlc=0；case.cpp stdout md5 gcc=4782dbe3b337 clang=4782dbe3b337 ftlc=4782dbe3b337（run_same=true）。
- **判定依据**：case.cpp 三方一致（参数常量、seed=0 当 1、首值 16807、discard、流往返、seed_seq）。DIFF：probe_invalid_params.cpp（a>=m 的非法实例化，[rand.eng.lcong]/3）gcc/clang 拒绝、ftlc 接受 rc=0 → known #1002 item 2；probe_seedseq_2p32.cpp（m=2^32 时 seed_seq k 应为 1，[rand.eng.lcong]/6 产生 4 字）gcc==clang 输出 3820020411 1920232872，ftlc 输出 87908366 439541831 → known #1002 item 1（open）。均不新开 issue。
- **DIFF 材料**：最小复现与探针 `.cpp` 见本目录；GitHub 查重记录 `dedup-search.txt`；`issue-draft.md`（known issue，不新开）。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm（brief 口径的 clang 在本机会经 /usr/include/c++/11/fenv.h 探到 gcc-12 头并因缺 -lm 报 libm DSO，故补 -nostdinc++、显式 /usr/include 与 -lm；gcc/ftlc 无此问题）。
