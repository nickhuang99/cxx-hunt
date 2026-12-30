# piecewise-constant-distribution — std::piecewise_constant_distribution

**判定：DIFF**

- **规范**：[std::piecewise_constant_distribution]；论文 N1933；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/random/piecewise_constant_distribution.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **为什么引入**：[rand.dist.samp.pconst] 29.6.8.7.2；分段常值分布（边界 b_i + 权重 w_i）。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；`result.txt` 按 `## <file>` 分节记录每个 .cpp 的三方结果。
- **附加用例**：`min_repro.cpp`、`probe_param_type.cpp`
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：case.cpp gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc=0 clang=0 ftlc=0；stdout md5 gcc=dc692fc99d8f clang=dc692fc99d8f ftlc=dc692fc99d8f（run_same=true）。
- **判定依据**：case.cpp（densities()/intervals()、min/max、落域与各段频率、零权重段、density×width 和为 1、==）三方 cc=0 run=0 同输出。（注意：该类在标准里没有 probabilities() 成员——最初用例误用被三方一致拒绝，已删除改用 densities()×width。）DIFF：`probe_param_type.cpp`（param_type(b,b+3,w) 函数式转型直接初始化）gcc/clang cc=0 输 n=2，ftlc cc=1 `expected ')' but found '('`；`min_repro.cpp` 同。同一前端根因。
- **DIFF 材料**：`min_repro.cpp`（最小复现：`S<int>::T2 x(S<int>::T2(3));` gcc/clang cc=0、ftlc cc=1 `expected ')' but found '('`）、`probe_param_type.cpp`（本 feature 的真实形状）、`issue-draft.md`、`dedup-search.txt`。
- **FTM**：无专属 feature-test 宏；FTM 值差异属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu -isystem .../backward -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm（brief 口径的 clang 头路径在本机不存在且缺 -lm 报 libm DSO，故改用 gcc16 头 + -lm；与 batch-06 做法不同，已实测三方输出一致）。
