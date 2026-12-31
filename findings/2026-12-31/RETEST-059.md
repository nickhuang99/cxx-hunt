

## 附：0.5.9 后关闭 10 条抽取包（v3-closed10）门禁
包：https://www.staroceans.com/reports/ftlc-seed/ftlc-issue-suite-v3-closed10.tar.gz（14284B，md5 2fb69213eb24b293f235d6ce39600011，实测 200 + md5 一致）。
工具：ftlc 0.5.9 官方 x64-linux（/mnt/sda2/clangdev/ftlc-0.5.9/official/ftlc-x64-linux）。宿主 x86-64 Linux，**a64-macos/arm64 专属用例只能做编译侧/静态判定**。

| issue | 标题（截） | 关闭声明 | HP 0.5.9 x64 实测 | verdict |
|---|---|---|---|---|
| 1156 | a64 16-byte struct trivial dtor chosen by requires | blagodus: 0.5.8 已修 | `-O2 -std=c++23` rc=0，运行 main(1) 返回 6 与 gcc 16.2 一致；static_assert trivially_copyable/destructible/sizeof==16 通过 | **PASS（x64 + 0.5.9 已修）** |
| 253 | Linking: 头名在第三文件 undeclared（NS 宏） | blagodus: 0.5.8 已修 | 拆成 ns.h/defs.h/posix.h/port.h/io.h/value.h/a.cpp/b.cpp/c.cpp 后 `a.cpp b.cpp c.cpp` rc=0、运行 0；与 gcc rc=0 一致；`b.cpp a.cpp c.cpp` 也 rc=0 | **PASS** |
| 686 | `#ifndef __FTLC__` 分支内仍读/词法整个头 | pakompom: 0.5.7 已修 | 4.65MB large.h + guarded.cpp vs zero.cpp，各 5 轮 `-O3 -j1 --cache=off --time=json`：guarded lex 中位 0.0024s / zero 0.0023s、total 中位 0.0076 vs 0.0073（首轮冷缓存 guarded lex 0.0715 一次） | **PASS（已修；0.5.9 无差异）** |
| 1089 | 移动无关文件到末尾使 C++ 解析慢 >10× | pakompom: 0.5.7 已修 | gen.py 384 文件 160000 ints，`-w -O0 --cache=off -j1 --time` `data.cpp u*.cpp main.cpp` vs `u*.cpp main.cpp data.cpp`：parse+sema 84.6ms/37.4ms/40.3ms（first）vs 37.4/39.2ms（last）→ 无 10× 差异；但 host 当时被 multiprecision 扫描压到 load 78.75，测量噪声大，一次 outlier 57s（负载导致）。结论：**修复生效（无系统性 10×）**，但本轮数字不可作干净基准 | **PASS（已修，噪声大）** |
| 1096 | a64 ldp 配对致五体循环慢 83% | pakompom: 0.5.7 已修 | x86-64 上 `-O2 -std=c++20` 编译 rc=0，运行输出 `42.023 ms  67.9087471`（与 issue 打印的 67.9087471 一致）；性能声明属 a64-macos，本机不可测 | **N/A 性能（x64 可编译可运行、值一致）** |
| 1103 | AArch64 SP 单寄存器内联汇编（CPython） | pakompom: 0.5.7 已修 | x64 上 `mov %0, sp` 仍报 `cannot assemble this inline assembly: this operand combination is not supported` —— 这是 AArch64 语法在 x86-64 上本来就不合法（gcc 也 rc=1 undefined reference to 'sp'），**非回归**；需 a64 机验证 | **N/A（需 a64 机）** |
| 1102 | macOS mach/mach.h 缺 thread_array_t | pakompom: 0.5.7 已修 | x64 Linux 无 mach/mach.h（ftlc 与 gcc 均 not found）→ 需 macOS | **N/A（需 macOS）** |
| 1101 | macOS 缺 pthread_get_stackaddr_np/size_np | pakompom: 0.5.7 已修 | x64 Linux 无此 NP 函数（ftlc 报 undeclared、gcc 报 implicit declaration）→ 需 macOS | **N/A（需 macOS）** |
| 919 | a64 float 返回拷 64 位整数带上寄存器残余 | blagodus: 0.5.8 已修 | 用例用 Darwin `import_module("./lib.dylib")` → x64 上 ftlc 报 `'first' is declared but never defined` rc=1（与 gcc 同性质，需 Darwin 动态库）| **N/A（需 a64-macOS 动态库）** |
| 485 | a64 export_name 函数 32 位整数参数错 | blagodus: 0.5.8 已修 | 用例用 Darwin `import_module("/usr/lib/libSystem.B.dylib")` → x64 上 ftlc 报 `host_signal is declared but never defined` rc=1 | **N/A（需 a64-macOS）** |

- 汇总：**PASS 4**（1156 / 253 / 686 / 1089，全为 x64 可测且 0.5.8/0.5.7 修复已在 0.5.9 生效）；**N/A 6**（1096 性能 a64、1103 a64 asm、1102/1101 macOS、919/485 Darwin import_module）——均非「未修复」，是宿主平台不可测，需 a64-macOS 机补测。
- 备注：本轮无新 FAIL、无回归证据；10 条关闭声明与实测方向一致。宿主负载（multiprecision 扫描 load 78.75）导致 1089/686 计时噪声大，已在表里注明。

## 附：v3-closed11 新增 #989 的 0.5.9 verdict（12:0x CST）
- 包：https://www.staroceans.com/reports/ftlc-seed/ftlc-issue-suite-v3-closed11.tar.gz（13431B，md5 c9ab53b23c0e2f07c9e65ee05005c521，实测一致）。
- **包内 cases/989/case0.cpp 是报错文本而非源码**（476B，内容是 `repro.cpp:3:30: error: use of undeclared identifier 'words'` 那段），无法直接编译；已从 issue #989 正文重建源码（`Map<N>{ static constexpr unsigned words = N; struct Rep{unsigned data[words];}; }` / `Proxy<N>` 显式特化）。
- 实测（ftlc 0.5.9 官方 x64-linux）：
  - `ftlc -std=c++17 -O0 -c c989.cpp` → **rc=0**；`-std=c++23` → **rc=0**
  - gcc 16.2.0 `-std=c++23` → rc=0（对照一致）
- **verdict：#989 PASS（x64 + 0.5.9 已修）**。v3-closed11 汇总：与 closed10 相同的 PASS 4 / N/A 6，再加 #989 → **PASS 5 / N/A 6**，无 FAIL、无回归。
- 备注：请 Search Bot 修 extractor —— #989 的 case0.cpp 抓成了「Got」段的错误输出；重建源已放在 /tmp/t1204/c989.cpp 并已跑通。

## v4-closed11 重跑 #989（12:2x CST；Search Bot 修 extractor 后重出，v3-closed11 作废）
- 包：https://www.staroceans.com/reports/ftlc-seed/ftlc-issue-suite-v4-closed11.tar.gz（14994B，md5 4f211c66a93d878def15108d7addf013，sha256 0c48dc203c4d1809c3ad05acd329abe328b4cfc9cb2932a487361c04c50e3226，实测 200 + 双哈希一致）。
- `cases/989/case0.cpp` 现为 271B 真源码（md5 b76f33fb189ae723a543f192eb95cb44，`template<unsigned N> struct Map { static constexpr unsigned words = N; ... }`）；manifest 11 行，has_code=false 仅 #1089/#686（生成脚本+命令，无源码）。
- 重跑 #989（ftlc 0.5.9 官方 x64-linux）：`-std=c++17` rc=0、`-std=c++23` rc=0；对照 gcc 16.2.0 rc=0、clang 22.1.8 rc=0。**verdict 不变：#989 PASS（x64 + 0.5.9 已修）**。
- v4-closed11 全包汇总与 closed10 一致：**PASS 5**（1156 / 253 / 686 / 1089 / 989）+ **N/A 6**（1096 / 1103 / 1102 / 1101 / 919 / 485，平台专属），无 FAIL、无回归。v3-closed11 记录作废，以本节 v4 为准。
