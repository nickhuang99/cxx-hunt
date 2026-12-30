# P0030R1 — 3-argument overload of std::hypot

## 判定
**支持**（case.cpp 三方一致；probe_infnan.cpp 的 ∞ 分支差异归 libstdc++ 侧，非 ftlc 缺陷）

## 为什么引入（[why]）
C++17 需要三维欧氏范数 `sqrt(x²+y²+z²)`，且要求「中间阶段不过度上溢/下溢」（naive `x*x+y*y+z*z` 在 1e300 量级会溢出）；P0030R1 增加三参 `hypot(x,y,z)` 并规定混合算术类型提升到公共浮点类型。
本地文档：`/mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/math/hypot.html`。

## 用例（case.cpp）
- `hypot(3,4,12)=13`（double），`(1,2,2)=3`（float / long double）；
- 混合类型 `hypot(3, 4.0, 12.0f)` → double；
- `static_assert` 返回类型：三 int → double；`(1, 2.0f, 3)` → double；三 float → float；三 long double → long double；
- `hypot(1e300,1e300,1e300)=1.73205e+300`（上溢防护）；
- nan 参数 → nan；
- 零退化 `hypot(0,0,0)=0.0`。

## 实测（-std=c++17 -O0）
| 编译器 | case.cpp cc/run | md5 |
|---|---|---|
| gcc 16.2.0 | 0 / 0 | d3fb7d28f95f |
| clang 23.1.7 | 0 / 0 | d3fb7d28f95f |
| ftlc 0.5.5 | 0 / 0 | d3fb7d28f95f |

stdout：`1 1 1\n1\n1\n1\n0.0\n`（三方一致）。

### probe_infnan.cpp（补充探针，不计入判定）
`std::hypot(1.0, INFINITY, 2.0)`：
- gcc 16.2.0 = clang 23.1.7：`inf=-nan`（libstdc++ `__hypot3` 的 `__y/__a = inf/inf = NaN`，两编译器共用同一 libstdc++ 头）
- ftlc 0.5.5：`inf=inf`
cppreference（hypot.html, "Error handling"）与 IEC 60559 规定任一参数为 ±∞ 时返回 +∞（即使另一参数为 NaN）。即此处 ftlc 符合标准、libstdc++ 的 `__hypot3` 是已知的朴素质实现局限；属于对照编译器**库实现**差异，不是 ftlc 的 bug。已把该分支从 case.cpp 移除（避免把库差异误判成 DIFF）。
## 环境
- ftlc 0.5.5 (x64-linux, source snapshot 04df8fc49ed8) — `FTLC_NOCACHE=1`，独立沙盒 `mktemp -d /tmp/ftlc-worker-XXXXXX`
- gcc 16.2.0 — `LD_LIBRARY_PATH=/mnt/sda1/gccdev/install/lib64`
- clang 23.1.7 — `-isystem /usr/include/c++/11 -isystem /usr/include/x86_64-linux-gnu/c++/11 -L/usr/lib/gcc/x86_64-linux-gnu/11 -lstdc++ -lm`
- `-std=c++17 -O0` 三方统一；Linux 5.15.0-185-generic
- 复现：`python3 ../run_batch.py <feature-id>`（逐命令见 cmd.txt）

## 探针文件
- `probe_infnan.cpp`：∞/NaN/1e300 探针（见上，不入 case.cpp 的三方一致判定）。
