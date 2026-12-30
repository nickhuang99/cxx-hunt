# poisson-distribution-operator-cmp — operator==, operator!= (std::poisson_distribution)

**判定：支持**

- **规范**：[operator==, operator!= (std::poisson_distribution)]；论文 N1933；cppreference 本地镜像 `/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/random/poisson_distribution/operator_cmp.html`；ISO 草案 `/mnt/sda3/diabloforum/cxx-2026-12-02/`。
- **为什么引入**：[rand.dist.pois.poisson] 29.6.8.6.3 operator==/!=；两个分布对象参数与内部状态相同则相等。
- **用例**：`case.cpp`（典型用法 + 边界/反例）；`result.txt` 按 `## <file>` 分节记录每个 .cpp 的三方结果。
- **实测**（-std=c++11 -O0，沙盒与命令见 cmd.txt/result.txt）：case.cpp gcc_cc=0 clang_cc=0 ftlc_cc=0；run gcc=0 clang=0 ftlc=0；stdout md5 gcc=0089baacfe12 clang=0089baacfe12 ftlc=0089baacfe12（run_same=true）。
- **判定依据**：case.cpp（==、!=、不等、param 重设后相等、param_type 自身比较、拷贝后相等、对称性）三方 cc=0 run=0 同输出 md5 0089baacfe12。备注：同一分布类以 qualified-id param_type 函数式转型做直接初始化也会触发与 normal-distribution 相同的前端缺陷（见 issue-draft.md / task note），本 feature 的 operator== 本身不受影响。
- **FTM**：无专属 feature-test 宏；FTM 值差异属 known #701，不重报。
- **环境**：ftlc 0.5.5 (x64-linux, sha256 2d10f303ee3d57c4d565b02c313d2d585c59ec1602b83d92bd54fc32983e6ab7, HEAD 04df8fc49ed8) / gcc 16.2.0 / clang 23.1.7 / Linux 5.15.0-185-generic；三方一律 -std=c++11 -O0；ftlc FTLC_NOCACHE=1；沙盒 mktemp -d /tmp/ftlc-worker-XXXXXX。clang 口径：-nostdinc++ -isystem /mnt/sda1/gccdev/install/include/c++/16.2.0 -isystem .../x86_64-pc-linux-gnu -isystem .../backward -isystem /usr/include -isystem /usr/include/x86_64-linux-gnu -L/mnt/sda1/gccdev/install/lib64 -lstdc++ -lm（brief 口径的 clang 头路径在本机不存在且缺 -lm 报 libm DSO，故改用 gcc16 头 + -lm；与 batch-06 做法不同，已实测三方输出一致）。
