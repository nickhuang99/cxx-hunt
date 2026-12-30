# random-device — random_device

**判定：DIFF**

- **规范**：random_device；C++11 标准库 Numerics 章节 [rand.device] 29.5.7；论文 N1933（C++11 随机数库的标准化提案是 N1932 工作稿 + N1933 理由书，fenv 随 C99 纳入 <cfenv>）；cppreference `cpp/numeric/random/random_device.html`（本地镜像 /mnt/sda3/diabloforum/cpp-20250209/en/cpp/）；ISO 草案 /mnt/sda3/diabloforum/cxx-2026-12-02/（rand.device.html）。
- **为什么引入**：[rand.device] 29.5.7；提供非确定性均匀随机位生成器（OS 熵源），C++11 正式纳入。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；本目录其余 `*.cpp` 为探针/最小复现，见 result.txt 的 ## 分节。
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：gcc_cc=0 clang_cc=0 ftlc_cc=0；run: gcc=0 clang=0 ftlc=0；case.cpp stdout md5 gcc=306892c1c213 clang=306892c1c213 ftlc=306892c1c213（run_same=true）。
- **判定依据**：case.cpp 三方一致（entropy>=0、min=0 max=UINT_MAX、两次输出不全为 0）。DIFF：min_repro_copy.cpp 复制构造 std::random_device（[rand.device] 明确 = delete）gcc/clang 编译拒绝、ftlc 接受并运行（输出 copied ...）；probe_copyability.cpp static_assert(!is_copy_constructible) gcc/clang cc=0、ftlc cc=1。→ known #1080（open，item 3，已含 copy/move 可复制），不新开 issue。另 probe_token.cpp：非法 token 构造 gcc/clang 抛异常（bad-token-threw=1），ftlc 不抛（bad-token-threw=0）——token 语义 implementation-defined（[rand.device]/3-4 的 Throws 也属 implementation-defined 范围；#1080 未列），按能力记录但不单独判 DIFF，不新开。
- **DIFF 材料**：最小复现与探针 `.cpp` 见本目录；GitHub 查重记录 `dedup-search.txt`；`issue-draft.md`（known issue，不新开）。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm（brief 口径的 clang 在本机会经 /usr/include/c++/11/fenv.h 探到 gcc-12 头并因缺 -lm 报 libm DSO，故补 -nostdinc++、显式 /usr/include 与 -lm；gcc/ftlc 无此问题）。
