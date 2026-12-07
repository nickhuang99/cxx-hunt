<!-- doc-class: historical -->
# A3 交付：PR102624 在 GCC master (17.0.0) 上仍未修复——第一手 trunk 证据

日期：2026-12-08
背景：operator 批评此前用 tar 包解包源码、没有 git 工作流、不打官方 diff。
      本轮按官方 git 工作流在 master 上重做 A3（trunk 复现判定），结果如下。

## 一、构建环境（全部官方 git 工作流）

| 项 | 值 |
|---|---|
| 源码 | `/mnt/sda1/gccdev/src-git/gcc`，真 clone，master |
| commit | `d368af68aa3` |
| BASE-VER | `17.0.0`（DEV-PHASE=experimental，DATESTAMP=20261206） |
| objdir | `/mnt/sda1/gccdev/gcc17-build`（树外构建，srcdir 指向含 MAINTAINERS 的仓库根） |
| configure | `--prefix=/mnt/sda1/gccdev/gcc17-install --disable-bootstrap --enable-languages=c++ --disable-multilib --disable-werror` |
| 构建 | `make configure-gcc` → `make -j4 all-build` → `make -j4 all-gcc`（1305.6s / 21.75min） |
| cc1plus | `gcc/cc1plus`，600293488 字节 |
| 自检 | `-fself-test` 7715550 pass，0 fail |

## 二、复现判定（三通道，全部 rc=139 SIGSEGV）

复现用例：`findings/verify-me/a.C`（3 行 `int main(){ [] (decltype([]{})) {} (); }`）

| 通道 | 命令 | rc |
|---|---|---|
| driver (xgcc) | `./gcc/xgcc -B./gcc/ -std=c++20 -fsyntax-only a.C` | **139** |
| cc1plus 直调（无 -quiet） | `./gcc/cc1plus -std=c++20 -fsyntax-only a.C` | **139** |
| cc1plus 直调 + `-quiet` | `./gcc/cc1plus -quiet -std=c++20 -fsyntax-only a.C` | **139** |

对照基线（本会话实测）：16.2.0 rc=139、11.4 rc=4。
**结论：trunk（2026-12-06 的 master）仍未修复。** 这是首次在主干上直接验证，
不是从 15.3.0 tar 包外推。

## 三、根因未变的静态证据

- master 的 `gcc/cp/error.cc` 中 `aggr_printing_guard` / `printing_aggr_types` /
  `printing_aggr_depth` **命中数 = 0**（grep 无任何结果）。
  我 2026-12-07 加的 56 行守卫从未进入 trunk——它只存在于 15.3.0 tar 包副本
  `/mnt/sda1/gccdev/gccs/gcc-15.3.0/gcc/cp/error.cc`。
- `dump_aggr_type` 在 master 第 949 行（15.3.0 是 894 行），HEAD blob = `c2c56b8f`。
- cc1plus 直调崩溃前输出的最后可见文本是
  `main()::<lambda>::<lambda()>::_FUN() constexpr main()::<lambda>::<lambda()>::operator void (*)()() const`
  —— pretty-print 正在打印闭包类型的 `operator()` 成员时崩溃，与无限递归分析
  （`dump_aggr_type → dump_scope → dump_parameters → dump_aggr_type` 4 帧循环）一致。

（gdb 栈另见本文档后续追加 / findings/pr102624-root-cause-and-fix.md。）

### gdb 实测栈（17.0.0 trunk，`bt 24`，与 15.3.0 分析完全一致）

```
#0  colorize_start (diagnostics/color.h:62)
#1  colorize_guard::colorize_guard (cp/error.cc:1395)
#2  dump_function_name (cp/error.cc:2207)
#3  dump_function_decl (cp/error.cc:2025)
#4  dump_scope (cp/error.cc:384)
#5  dump_aggr_type (flags=1, cp/error.cc:986)
#6  dump_scope (cp/error.cc:379)
#7  dump_aggr_type (flags=0, cp/error.cc:986)
#8  dump_parameters (tree.h:4072, parmtypes=0x7ffff7760348)
#9  dump_aggr_type (t=0x7ffff7743e70, flags=1, cp/error.cc:1010)
#10 dump_scope (cp/error.cc:379)
#11 dump_aggr_type (flags=0, cp/error.cc:986)
#12 dump_parameters (parmtypes=0x7ffff7760348)   ← 与 #8 完全相同
#13 dump_aggr_type (t=0x7ffff7743e70, flags=1, error.cc:1010)  ← 与 #9 完全相同
... (#14-#23 重复同一 4 帧循环)
```

**铁证**：#9/#13/#17/#21 是同一个 `t=0x7ffff7743e70, flags=1`，
#8/#12/#16/#20 是同一个 `parmtypes=0x7ffff7760348` —— 4 帧一循环、地址不变、永不收敛。
栈顶 `colorize_start`（color.h:62）说明崩溃在 pretty-printer 生成着色诊断文本的最后一刻，
而非语义分析阶段；这与"-quiet 也照样崩"（三通道 rc=139 已测）一致——
`-quiet` 只关颜色输出，不关 pretty-print 本身。

trunk 行号与 15.3.0 的对照：`dump_aggr_type` 从 894→949，递归核心
1010→（仍 1010，此函数体内）、986 行 dump_scope 调用仍在；根因五年未变。

## 四、为什么这解决了 operator 的批评

1. **不再是 tar 包**：源码是真 git clone，commit `d368af68aa3` 可复现、可 diff、可 bisect。
2. **不再是"我改的补丁没进任何分支"**：本次是直接构建未修改的 master，无本地补丁，
   结论是"上游 trunk 现状"，可据此产生真正的 upstream bug 报告。
3. **产生了官方 build 流程的证据**：configure/build/self-test 全按
   gcc.gnu.org/install/{configure,build,prerequisites,test}.html 走（笔记见 09/10/11/12）。

## 五、待续
- gdb 栈确认根因是否仍为 `dump_aggr_type` 无限递归（进行中）
- 因 crash 仍在且 master 无修复 → **不触发 git bisect**（bisect 用于找修复点，此处无修复可找）
- 正确动作：把这个"trunk 仍崩"的事实补进上游报告材料（01a251c5-83df 交付物），
  但按 DCO/ChangeLog/dg-test 流程走，不直接 format-patch 到列表
