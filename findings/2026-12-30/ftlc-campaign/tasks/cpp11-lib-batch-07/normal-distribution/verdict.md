# normal-distribution — std::normal_distribution

**判定：DIFF**

- **规范**：[std::normal_distribution]；论文 N1933；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/random/normal_distribution.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **为什么引入**：[rand.dist.norm.normal] 29.6.8.5.1；正态分布（mean, stddev），C++11 随机数库标准化的一部分（N1933 随 C++11 入库）。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；`result.txt` 按 `## <file>` 分节记录每个 .cpp 的三方结果。
- **附加用例**：`min_repro.cpp`、`probe_param_type.cpp`
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：case.cpp gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc=0 clang=0 ftlc=0；stdout md5 gcc=f43b66a491bd clang=f43b66a491bd ftlc=f43b66a491bd（run_same=true）。
- **判定依据**：case.cpp（参数、min/max 极端值、2 万样本均值/标准差、param 重设、param_type==、reset）三方 cc=0 run=0 同输出 md5 f43b66a491bd。DIFF：`probe_param_type.cpp`（以 qualified-id param_type 函数式转型做直接初始化：std::normal_distribution<double> d(std::normal_distribution<double>::param_type(1.5,2.5));）gcc/clang cc=0 运行 mean=1.5 stddev=2.5，ftlc cc=1 报 `error: expected ')' but found '('`；`min_repro.cpp`（去 std 的最小复现）gcc/clang cc=0、ftlc cc=1 同错。根因属前端通用缺陷（声明类型为 template-id 且圆括号初始化以该 qualified template-id 函数式转型开头，被误当函数声明），见 issue-draft.md，new issue（查重无相同条目）。
- **DIFF 材料**：`min_repro.cpp`（最小复现：`S<int>::T2 x(S<int>::T2(3));` gcc/clang cc=0、ftlc cc=1 `expected ')' but found '('`）、`probe_param_type.cpp`（本 feature 的真实形状）、`issue-draft.md`、`dedup-search.txt`。
- **FTM**：无专属 feature-test 宏；FTM 值差异属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu -isystem .../backward -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm（brief 口径的 clang 头路径在本机不存在且缺 -lm 报 libm DSO，故改用 gcc16 头 + -lm；与 batch-06 做法不同，已实测三方输出一致）。
