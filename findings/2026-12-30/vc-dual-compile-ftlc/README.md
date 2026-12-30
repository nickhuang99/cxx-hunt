# VC 双编译实战检验 ftlc — HP 协助交付（2026-12-30）

nick 想法：VC 项目用「GCC 主力 + ftlc 备用复编」实战检验 ftlc（同源码两套编译，看差异）。

## HP 做了什么
1. 核实 PM 在 sager 的安装：/home/nick/opt/ftlc/versions/04df8fc49ed8/ftlc，sha256 2d10f303...（与 HP /mnt/sda2/clangdev/ftlc/bin/ftlc 逐字节一致），静态链接零依赖、sager 可直接跑；另装了一份 /home/nick/bin/ftlc（HP 放的）。
2. 写 sager 双编译脚本：/home/nick/opt/ftlc/dual-compile.sh（md5 6746752183b96af8ff947e47722b606e，4228B）；
   说明 /home/nick/opt/ftlc/README-dual-compile.md（2424B）；HP 副本在本目录 dual-compile.sh。
   - 用法 dual-compile.sh <src.cpp> [std] [extra flags]；std 默认 c++23，支持 17/23 短写。
   - 先用 g++ -std=$STD -O0 编+跑，再 FTLC_NOCACHE=1 ftlc -std=$STD -O0 编+跑；比 rc 与 stdout；
     一行 TSV: file std gcc_rc gcc_run_rc ftlc_rc ftlc_run_rc verdict note
     verdict ∈ MATCH / MATCH_REJECT / DIFF_RUN / GCC_FAILED_ONLY / FTLC_ONLY_FAILS；差异 exit 1。
   - DUAL_LEDGER 追加账本；DUAL_SYNTAX_ONLY 只编译；DUAL_TIMEOUT 10s/次；产物全在 mktemp -d（沙盒，不污染源码树）。
   - 不碰 PATH：g++ 仍是 /usr/bin/g++（12.3.0），ftlc 只在 /home/nick/.local/bin 和 /home/nick/opt/ftlc。
3. smoke 实跑（sager）：
   - /tmp/dc_ok.cpp  c++23 → 0 0 0 0 MATCH
   - /tmp/dc_rc.cpp  c++23 → 0 3 0 3 MATCH（run rc 也比）
   - /tmp/dc_diff.cpp (int main(){ [[fallthrough]]; return 0; }) c++17 → 1 - 0 0 GCC_FAILED_ONLY gcc: invalid use of attribute fallthrough
   - /tmp/dc_bad.cpp c++23 → 1 - 1 - MATCH_REJECT (都拒)
4. 缺项清单：无缺失。ftlc 静态 ELF 零运行库；版本锁定靠 versions/04df8fc49ed8 目录名 + current 软链；
   sager 参考编译器只有 g++ 12.3 / clang++ 14.0.0（要 3 方对照可回 HP 用 g++16.2/clang23.1.7）。

## VC 接入建议（T3 有 C++ 代码后）
- 主力构建保持 cmake+g++；构建成功后对改动 .cpp 跑 dual-compile.sh 写 devdoc/dual-compile-ledger.tsv；
  可做成 CMake 可选目标 verify_ftlc，绝不做默认门禁。
- verdict≠MATCH 即 ftlc 候选 bug → 按 issue 规则（最小复现+godbolt GCC/Clang 短链+查重节）报 rysana-os/ftlc。
