<!-- doc-class: historical -->
# A3 交付（2026-12-08 修正版）：PR102624 在 GCC master 17.0.0 上仍未修复——但须用对用例

> **修正说明（重要）**：本文件初版用错了复现用例，把 p99505 形态（`a.C`，
> `[] (decltype([]{})) {} ()`）当成 PR102624，误报"三通道 rc=139 无限递归"。
> 经 operator 指令"一步一步做、写笔记"复核，发现两个用例不同，已用**正确的
> PR102624 用例**（`cases/orig/p102624.C`，`spam<T>` 模板版）重测并全面更正。
> 错误经过与教训见 `devdoc/worknotes-gcc-hunt.md` 笔记 4。

日期：2026-12-08（初版 + 当日修正）
背景：operator 批评此前用 tar 包解包源码、没有 git 工作流、不打官方 diff。
      按官方 git 工作流在 master 上重做 A3。

## 一、构建环境（官方 git 工作流）

| 项 | 值 |
|---|---|
| 源码 | `/mnt/sda1/gccdev/src-git/gcc`，真 clone，master |
| commit | `d368af68aa3` |
| BASE-VER | `17.0.0`（DEV-PHASE=experimental，DATESTAMP=20261206） |
| objdir | `/mnt/sda1/gccdev/gcc17-build`（树外构建） |
| 配置 | `--disable-bootstrap --enable-languages=c++ --disable-multilib --disable-werror` |
| 构建 | `make configure-gcc` → `all-build` → `all-gcc`（1305.6s / 21.75min） |
| cc1plus | `gcc/cc1plus`，600293488 字节；`-fself-test` 7715550 pass |

## 二、关键区分：两个用例不是同一个 bug

| 用例 | 源码 | 对应 bug | 机制 |
|---|---|---|---|
| `cases/orig/p102624.C` | `template<class T> void spam(decltype([]{}) (*s)[sizeof(T)]=nullptr){}` | **PR102624** | 模板实例化时 `announce_function` 空指针，rc=4 ICE，**可被引擎遮蔽** |
| `findings/verify-me/a.C` | `int main(){ [] (decltype([]{})) {} (); }` | **p99505** | pretty-print 4 帧无限递归栈溢出，rc=139，**不可遮蔽（-quiet 也崩）** |

初版把两者混为一谈，这是本次修正的核心。

## 三、正确用例的实测判定（PR102624，trunk vs 16.2）

复现用例：`/home/nick/work/cxx-hunt/cases/orig/p102624.C`

| 通道 | 命令 | trunk 17.0.0 rc | 16.2.0 rc |
|---|---|---|---|
| driver（`xgcc`/`g++`，默认加 `-quiet`） | `g++ -std=c++20 -fsyntax-only p102624.C` | **0**（静默） | **0**（静默） |
| cc1plus 直调（无 `-quiet`） | `cc1plus -std=c++20 -fsyntax-only p102624.C` | **4**（ICE） | **4**（ICE） |
| cc1plus + `-quiet` | `cc1plus -quiet -std=c++20 -fsyntax-only p102624.C` | **0** | **0** |

**结论：PR102624 在 master 17.0.0 上仍未修复**，且崩溃机制与 16.2.0 完全一致：
- 非 `-quiet` 时 ICE（rc=4），输出里有
  `internal compiler error: Segmentation fault` @ `p102624.C:1:25`（模板 `spam` 定义处）。
- `-quiet` 抑制 `announce_function` → 不崩（rc=0）。driver 默认加 `-quiet`，
  所以 DejaGnu 经 driver 的所有测试都看不见 —— 这就是五年未修的遮蔽机制。

## 四、未修的静态证据

- master 的 `gcc/cp/error.cc` 中 `aggr_printing_guard`/`printing_aggr_types`/
  `printing_aggr_depth` 命中数 = 0。我 12-07 加的 56 行守卫从未进 trunk，
  HEAD blob = `c2c56b8f`。
- 崩溃是 `announce_function`（`toplev.cc`，仅 `!quiet_flag` 时调用）路径，
  与 a.C/p99505 的 pretty-print 递归栈（4 帧循环 `t=0x7ffff7743e70`）是**两条不同路径**。

## 五、初版报告的错在哪（诚实记录）

初版声称"PR102624 三通道全 rc=139、无限递归、gdb 4 帧循环"——
那组数据来自 `a.C`，是 **p99505** 的实测结果，被错误地归到 PR102624 名下。
两者的/rc 与 quiet 敏感度完全相反：
- PR102624：cc1plus 4 / -quiet 0 / driver 0（可遮蔽）
- p99505：cc1plus 139 / -quiet 139 / driver 139（不可遮蔽）

修正后结论回到早先记录：`findings/p99505-root-cause.md` §4.2 的对照表是对的，
初版 A3 报告与之矛盾是**我的用例张冠李戴**，不是那份表错。

## 六、待续
- trunk 仍崩 → 不触发 git bisect（无修复点可找）。
- 上游材料按 GCC 官方流程（gcc-patches 邮件列表 + ChangeLog + dg 测试）整理，
  由任务 01a251c5-83df 承接；但要注明"这是 2021 年 operator 本人报的 bug 的后续"。
