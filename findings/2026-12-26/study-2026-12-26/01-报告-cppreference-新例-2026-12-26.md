<!-- doc-class: normative -->
# 报告：cppreference 新 example（2026-12-26，第一批 12 页，已提交 4 页）

## 一、今天提交（官网已落地，revid 实测回读）
| # | 页面 | revid | 时间 (UTC) | 状态 |
|---|---|---|---|---|
| 1 | cpp/atomic/atomic_fetch_xor | 192992 | 2026-12-26T02:12:15Z | 已提交 |
| 2 | cpp/chrono/day/formatter | 192993 | 2026-12-26T02:13:03Z | 已提交 |
| 3 | cpp/chrono/weekday/formatter | 192994 | 2026-12-26T02:13:26Z | 已提交 |
| 4 | cpp/chrono/month_weekday/formatter | 192995 | 2026-12-26T02:14:00Z | 已提交 |

永久链接：`https://en.cppreference.com/w/index.php?oldid=<revid>`
（页面直链可能被 Cloudflare CDN 缓存滞后，加 `?cb=<random>` 或 oldid 可见最新。）

## 二、本地已写好 + 矩阵已跑通但**官网提交被 403 冷却拦下**（8 页待提交）
| 页面 | 文件 | since | 状态 |
|---|---|---|---|
| cpp/atomic/atomic/notify_all | ex02 | C++20 | 官网 403，待重试 |
| cpp/atomic/atomic/notify_one | ex03 | C++20 | 官网 403，待重试 |
| cpp/atomic/atomic_flag/notify_all | ex04 | C++20 | 官网 403，待重试 |
| cpp/utility/functional/ranges/less | ex08 | C++20 | 官网 403，待重试 |
| cpp/utility/functional/ranges/greater | ex09 | C++20 | 官网 403，待重试 |
| cpp/utility/functional/bit_and_void | ex10 | C++14 | 官网 403，待重试 |
| cpp/utility/functional/reference_wrapper/reference_wrapper | ex11 | C++11 | 官网 403，待重试 |
| cpp/utility/functional/copyable_function | ex12 | C++26 | 官网 403，待重试 |

**重要发现（提交时实测）**：atomic/atomic/notify_all、atomic/atomic/notify_one、atomic_flag/notify_all
三页正文只是 `{{include page|cpp/atomic/atomic/notify_all|atomic}}` 之类的**模板转嵌**，
真正含 `{{example}}` 空占位的是 **Template:cpp/atomic/atomic/notify_all**（revid 191468，实测有 `===Example===\n{{example}}`）。
例子里写的 `std::atomic_wait` / `std::atomic_notify_all` 就是该模板页的 Example，
故这三页需改为编辑 Template 页（不是主页面）。已定位，待 403 冷却后按同样方式提交。

## 三、本地编译矩阵（matrix.tsv，12 例 × 10 列）
列：gcc11.4/14.4/15.3/16.2、clang13.0.1/17.0.6/22.1.8/23.1.7（均 `-fsyntax-only`）、
`clang(16.2-sysroot)`（clang22+23 用 `--gcc-install-dir=/mnt/sda1/gccdev/install/lib/gcc/x86_64-pc-linux-gnu/16.2.0` 指 libstdc++16.2）、
`run_gcc16`（gcc16.2 真编真跑 `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`，退出码）。
- 12/12 例 gcc16.2 真编真跑 rc=0，输出即报告里的代码输出。
- ex05/06/07（chrono formatter 三例）：gcc11.4 与 clang 默认链（libstdc++-11）rc=1，gcc14.4/15.3/16.2 rc=0
  且 clang22/23 + libstdc++16.2 rc=0 → 是 libstdc++ 11 缺 C++20 formatter 实现（实现年代差），非代码错。
- ex12 copyable_function（C++26）：只有 gcc16.2 rc=0，其余 11 格 rc=1（标准库尚无 C++26 copyable_function），
  属预期，不是缺陷。
- 其余 8 例：8/8 编译器 + sysroot 全 rc=0。

## 四、复现命令
```
# 单例矩阵（例）
g++-11 / g++14.4 / g++15.3 / g++16.2 -std=c++20 -fsyntax-only ex05_day_formatter.cpp
clang++ -std=c++20 -fsyntax-only -L/usr/lib/gcc/x86_64-linux-gnu/11 \
   -isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 ex05_day_formatter.cpp
clang++(22/23) -std=c++20 -fsyntax-only --gcc-install-dir=/mnt/sda1/gccdev/install/lib/gcc/x86_64-pc-linux-gnu/16.2.0 ex05_day_formatter.cpp
/mnt/sda1/gccdev/install/bin/g++ -std=c++20 ex05_day_formatter.cpp -o /tmp/t && LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64 /tmp/t
```

## 五、官网访问纪律（操作员 2026-12-26 指令）
- 本地做全部工作（候选读取本地镜像 /mnt/sda3/diabloforum/cpp-20250209；写 .cpp；跑矩阵）后才碰官网。
- 每页 1-2 请求（验空 query + submit + 回读 revid），间隔 ≥3-5s，遇 403 立即停手。
- 今天提交 4 页后出现 403 限流，已停手等待冷却，未继续重试。

## 附：operator 反馈 → atomic_fetch_xor 例子已改（revid 193007，2026-12-26T04:24:22Z）
操作员 12:2x 邮件：`oldid=192992` 的例子「应该打印得更友好，把二进制 bit 打出来，展示 XOR 之前与之后的状态」。
已改为用 `std::bitset<8>` 打印 8 位比特：
- before: 00001100（0x0C）
- xor   : 00001010（mask 0x0A）
- after : 00000110（0x06 = 0x0C ^ 0x0A）
- prev  : 00001100（atomic_fetch_xor 返回的旧值）
gcc16.2 真编真跑、8 编译器 `-std=c++11 -fsyntax-only` 全 rc=0；提交 revid 193007，parse/回读确认 bitset 代码与输出段落完整。
