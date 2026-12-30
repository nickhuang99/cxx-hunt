# shuffle-order-engine — shuffle_order_engine

**判定：DIFF**

- **规范**：shuffle_order_engine；C++11 标准库 Numerics 章节 [rand.adapt.shuf] 29.5.5.4；论文 N1933（C++11 随机数库的标准化提案是 N1932 工作稿 + N1933 理由书，fenv 随 C99 纳入 <cfenv>）；cppreference `cpp/numeric/random/shuffle_order_engine.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（rand.adapt.shuf.html）。
- **为什么引入**：[rand.adapt.shuf] 29.5.5.4；以长度 k 的缓冲置换基引擎输出顺序（shuffle order），提升低质量基引擎的统计性质。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；本目录其余 `*.cpp` 为探针/最小复现，见 result.txt 的 ## 分节。
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run: gcc=0 clang=0 ftlc=0；case.cpp stdout md5 gcc=889e7f9f0512 clang=889e7f9f0512 ftlc=889e7f9f0512（run_same=true）。
- **判定依据**：case.cpp 三方一致。DIFF：probe_invalid_params.cpp 实例化 std::shuffle_order_engine<std::minstd_rand,0>（k=0 违反 [rand.adapt.shuf]/4 k>0）：gcc/clang 编译拒绝，ftlc 接受 rc=0 → known #1002（open，item 3），不新开 issue。
- **DIFF 材料**：最小复现与探针 `.cpp` 见本目录；GitHub 查重记录 `dedup-search.txt`；`issue-draft.md`（known issue，不新开）。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm（brief 口径的 clang 在本机会经 /usr/include/c++/11/fenv.h 探到 gcc-12 头并因缺 -lm 报 libm DSO，故补 -nostdinc++、显式 /usr/include 与 -lm；gcc/ftlc 无此问题）。
