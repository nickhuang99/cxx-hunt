# FTLC 0.5.9 × Linux kernel 6.12.124 战线（HP，2026-12-31 08:xx CST）— 首批数字与第一失败点

## 1. 取料（实测）
- 按 Search Bot 建议用 LTS：`https://cdn.kernel.org/pub/linux/kernel/v6.x/linux-6.12.124.tar.xz` HTTP 200，**149,258,712 B**，sha256 `9340ed5ac6412fe91d735c62b09b202cd74bc6e430b5eabbfd3fd931fc707174`（与 Search Bot 报的一致）。
- 另下过 `linux-6.12.13.tar.xz`（147,993,220 B，sha256 `f3ebdeea…fbba`）作备份，未用。
- 解开 `/tmp/t1204/kernel/linux-6.12.124`；`make defconfig` 成功（x86_64_defconfig），`include/generated/autoconf.h`、`include/generated/utsrelease.h` 都已生成。
- `make prepare` 失败在 host 侧 `tools/objtool`（本机 gcc 16.2 编 objtool 报错），与 kernel 本身和 ftlc 无关 → 不需要 objtool，跳过。

## 2. 最小切片命令（gcc/ftlc 同 flags，已试通到 gcc rc=0）
```
I="-nostdinc -isystem /mnt/sda1/gccdev/install/lib/gcc/x86_64-pc-linux-gnu/16.2.0/include \
   -Iinclude -Iinclude/uapi -Iarch/x86/include -Iarch/x86/include/uapi \
   -Iinclude/generated -Iarch/x86/include/generated -I/usr/include/x86_64-linux-gnu \
   -include include/linux/kconfig.h -include include/generated/autoconf.h"
gcc  -std=gnu11 -O0 -D__KERNEL__ $I -c lib/ctype.c -o /tmp/kg.o     # rc=0
ftlc -std=gnu11 -O0 -D__KERNEL__ $I -c lib/ctype.c -o /tmp/k.o      # rc=1（ibt.h:52）
```
- 关键坑（已解决）：必须 `-I/usr/include/x86_64-linux-gnu`，否则 `<asm/types.h>` 找不到（ftlc -E 里残留 `#include <asm/types.h>` 未展开，于是 `u32` 未声明）；需带 `-include include/linux/kconfig.h -include include/generated/autoconf.h` 否则 `IS_ENABLED`/`CONFIG_PAGE_SHIFT` 未定义（gcc 也一样，非 ftlc 问题）。

## 3. 第一失败点（全部 5 个抽样文件一致）
`lib/math/gcd.c`、`lib/ctype.c`、`lib/sort.c`、`lib/string.c`、`lib/math/int_sqrt.c`（gcc 4/5 rc=0，lib/string.c 连 gcc 也 rc=1 impossible constraint) —— **ftlc 全部停在同一处**：
```
arch/x86/include/asm/ibt.h:52:2: error: cannot assemble this inline assembly: immediate out of range in "mov $~0xfa1e0ff3, %[endbr]"
```
`gen_endbr()`（ibt.h:49-56）是 `#include <asm/ibt.h>` 经 `linux/compiler_types.h` 的必经头，所以**这是整条内核线的第一失败点**，不是个别文件问题。

## 4. 最小复现 + issue
- `ibtmin.c`（7 行，无 kernel 头）：
```c
#include <stdio.h>
int main(void) {
    unsigned e;
    __asm__("mov $~0xfa1e0ff3, %[e]\n\t" "not %[e]\n\t" : [e] "=&r" (e));
    printf("%x\n", e);
    return 0;
}
```
| 编译器 | rc | 结果 |
|---|---|---|
| ftlc 0.5.9 x64-linux | 1 | `cannot assemble this inline assembly: immediate out of range` |
| gcc 16.2.0 | 0 | 打印 `fa1e0ff3` |
| clang 22.1.8 | 0 | — |
- **已提 issue #1890** https://godbolt.org/z/79ha3fhGM（正文含版本锚定 + 复现 + kernel 上下文 + Dedup；comment 8238836312）。
- 归类：**GCC 扩展 / 内联汇编立即数表达式（GNU asm 的 `$~…` 常量折叠）**，不是 Kconfig/build-system 层。

## 5. 分类口径（供后续扩片）
| 类别 | 现状 |
|---|---|
| build-system（Kconfig/Makefile/objtool） | `make defconfig` 通；`make prepare` 卡 host objtool（gcc 侧），非 ftlc；上游 #1208/#1814 已记 |
| GCC 扩展（inline asm / 属性） | **第一失败点 #1890（ibt.h:52）**，5/5 文件都在这 |
| 缺 <linux/*> 头 / include 解析 | `-I/usr/include/x86_64-linux-gnu` 补上后消失（ftlc 对多架构路径不自动进，属命令行配置） |
| 真 bug | 暂未过第一失败点，下一轮用 `-D` 屏蔽 ibt 或用 gcc `__extension__` 绕开后再测 |

## 6. 进度与下一步
- 本轮：取料 + 命令打通 + 第一失败点定案 + 1 条 issue（#1890）。
- 下一轮：为 20–50 个自包含 C 文件（lib/、kernel/、mm/）批量扫描，用 `-include` 一个 shim 把 `asm/ibt.h` 的 `gen_endbr` 绕开（只改 shim 文件、不改 gcc 对照侧；两侧都加 shim），收集通过/失败与第二失败点分类。

## 7. 第二轮（08:5x）：绕开 ibt 后找到第二/第三失败点
- 用 `-I/tmp/t1204/kgen/include`（只放一份删掉 `CONFIG_X86_KERNEL_IBT` 的 autoconf.h）让 `HAS_KERNEL_IBT` 不生效、绕开 #1890；8 个抽样文件（gcc 6/8 rc=0）：
  - `lib/ctype.c`、`lib/sort.c` → `file-scope asm: '"\0"' after a string`（**#1894**，内核 `EXPORT_SYMBOL()` → `include/linux/export.h:33-39` `.ascii ns "\0"` 的字符串拼接）
  - `lib/math/gcd.c`、`lib/math/int_sqrt.c`、`lib/list_sort.c`、`lib/rbtree.c` → `cannot assemble this inline assembly: the directive '.pushsection' is not supported`（**#1895**，`LOCK_PREFIX` in `arch/x86/include/asm/alternative.h:44-51`，经 `bitops.h:55`/`cmpxchg_64.h:52`）
  - `lib/string.c`、`lib/radix-tree.c` → gcc 也失败（不是 ftlc 差异）
- 三条 kernel issue：#1890（ibt immediate）、#1894（`"" "\0"` 拼接，https://godbolt.org/z/PP6s415Eb，comment 8238915125）、#1895（`.pushsection`，https://godbolt.org/z/vf5ssxdnW，comment 8238927429）。
- 归类仍属 GCC 扩展/内联汇编层；下一步要绕过这三个点才能到真正的语义层（第三轮用 shim 替换 LOCK_PREFIX/EXPORT_SYMBOL）。


## 8. 第三轮（01:1xZ）：120 文件批量（lib/ + mm/，IBT-off autoconf shim）
- 命令：同 §2 + `-I/tmp/t1204/kshim/inc`（去掉 CONFIG_X86_KERNEL_IBT 的 autoconf.h），gcc 与 ftlc 同 flags，cwd=内核树，`-std=gnu11 -O0 -D__KERNEL__ -c`，30s 超时，6 线程。
- 结果（120 个 .c）：**一致过 3 / 双方失败 85 / ftlc 拒 gcc 过 31 / ftlc 过 gcc 拒 1**。
- ftlc 拒 gcc 过 31 的归因：
  - 18 `cannot assemble this inline assembly: the directive '.pushsection'`（已开 **#1895**）
  - 7 `arch/x86/include/asm/current.h:41: expected ')' before '__seg_gs'` → 最小复现 `int *__seg_gs p;`（1 行）：ftlc 报 `expected ';' but found 'identifier'`，gcc 16.2/clang 22 rc=0 —— **GCC named address space 不支持**，但注意这是**我们手工 defconfig（来自 gcc）打开了 CONFIG_CC_HAS_NAMED_AS/CONFIG_USE_X86_SEG_SUPPORT**；实测 `int __seg_fs fs;` 在 ftlc 上也失败，故真实 ftlc 配置下 Kconfig 会判 CC_HAS_NAMED_AS=n。**算配置差异不算真 bug**，未开 issue。
  - 5 `file-scope asm: "\0" after a string`（已开 **#1894**）
  - 1 `.skip` directive not supported（`lib/check_signature.c`，arch/x86/include/asm/page_64.h:87，与 #1890/#1895 同族 asm 指令不支持；未新开，可归到 asm 指令家族）
- 结论：kernel 线走到 **asm 指令支持层**（`.pushsection`/`.skip`/`~imm`/`"\0"` 拼接）与 **named address space**；要越过这层需要 ftlc 支持 GNU as 指令或 shim 掉；尚未触及 C 语义层。第三轮的 4 类归因与之前一致（#1890/#1894/#1895 已覆盖 31 中的 24）。


## 9. 第四轮（01:3xZ）：shim 绕过 asm 层 → 600 文件扫描 + 第一个 C 语义层真 bug
- shim（`/tmp/t1204/kshim3/inc`）：autoconf.h 去 SMP/IBT/X86_5LEVEL/RETHUNK/NAMED_AS；`linux/export.h` 空 EXPORT_SYMBOL 宏；`asm/arch_hweight.h` 用 `__builtin_popcount*`。
- 600 个 `lib/` + `mm/` .c：**一致过 64 / 双方失败 473 / ftlc 拒 gcc 过 59 / ftlc 过 gcc 拒 4（全 TIMEOUT）**。
- 59 个 rejects-valid 归因：
  - 44 `cannot assemble this inline assembly: undefined label '__SCT__preempt_...'`（preempt.h 的 `asm goto` + jump label，ftlc 不认 `__SCT__` 标签；**未单独新开**，属 asm 家族）
  - 7 `.skip`（同 #1890/#1895 家族）
  - 3 `instruction 'outb' is not supported`（io.h:22）
  - 2 `operand type mismatch for 'cmpxchg'`（cmpxchg-emu.c:41 / llist.c:33 cmpxchgb）
  - 2 `.pushsection`（#1895）
  - **1 `use of undeclared identifier '__builtin_has_attribute'`（lib/earlycpio.c:129）→ 第一个 C 语言层（非汇编）真 bug！**
- **新 issue #1923**（godbolt https://godbolt.org/z/7x4r94bdT，comment 8240615874，C 模式 cg162/cclang2318 复核 rc=0）：
  `__has_builtin(__builtin_has_attribute)` 求值为 **true**，但实际用 `__builtin_has_attribute(x, aligned)` 却报未声明 —— 两者自相矛盾（gcc 真支持；clang 的 `__has_builtin` 为 false 走 #else 分支）。最小 7 行 hb3.c。
  内核上下文：`include/linux/compiler_types.h:451-455` 的 `__annotated(var, attr)` 宏；`lib/earlycpio.c:129` 用 `__annotated(...)`。
- godbolt 坑（已记）：C 模式须用 `cg162` / `cclang2318`（C 编译器 id 带 c 前缀），`g162` 是 C++ 编译器会无视 `-std=gnu11`。
- 结论：asm 层挡掉后，kernel 线第一次摸到 C 语义层（#1923），且是 `__has_builtin` 与实现不一致类。下一步可继续 shim outb/cmpxchg/asm goto 拿更多 C 语义层结果。


## 10. 第五轮尝试（01:5xZ）：再挡 asm 层 —— 下一个挡板是 WARN 的 .pushsection
- 追加 shim：autoconf 再去 PREEMPT_DYNAMIC/JUMP_LABEL/HAVE_STATIC_CALL/HAVE_JUMP_LABEL_HACK/PREEMPTION；`asm/io.h` 用空 `__inb/__outb` 桩。
- 复测 12 个代表文件：sort/ctype/gcd 3 个已 0/0；check_signature/iomap_copy/stmp_device 3 个变成**双方都失败**（`linux/io.h:32 'pgprot_t' does not name a type` —— 我的 io.h shim 破坏了 include 链，属 shim 副作用，非 ftlc 差异，需把 io.h shim 改成 include_next 或只覆盖 shared/io.h 的调用点）；
  其余 6 个（argv_split/atomic64/list_sort/earlycpio + cmpxchg-emu/llist）仍停在 asm 层：
  - 4 个 `include/linux/jump_label.h:290 STATIC_KEY_CHECK_USE(key)` → `WARN()` 的 `5: nop; .pushsection .discard.instr_begin; .long 5b - .; .popsection;` —— **与 #1895 同一 .pushsection 家族**（WARN 标注），不是新缺陷；
  - 2 个 `operand type mismatch for 'cmpxchg'`（cmpxchg-emu.c:41 / llist.c:33）。
- 判断：kernel 线到 C 语义层前还剩 3 道 asm 挡板（`.pushsection`(WARN) / `cmpxchg` 操作数 / asm goto `__SCT__`），逐道 shim 成本渐高且会引入 shim 副作用（pgprot_t）；已拿到的 C 语义层真 bug 是 **#1923**。后续若要继续，应改走「只挑自包含、不引 WARN/cmpxchg 的 lib 文件」策略而不是全量 shim。


## 11. 第六轮（02:35–02:45Z）：按 PM 指示「不修 shim、只挑自包含文件」→ 扩到 fs/ 1512 文件
- 改动仅一处：autoconf 的 CONFIG_PGTABLE_LEVELS 5→4（消掉 288 个文件共同的 `pgtable.h:1179 P4D_SHIFT` 双方失败噪声），不再新增 shim。
- **lib/ 439 个 .c 复扫**（kernel_r5.json）：一致过 53 / 双方失败 315 / ftlc 拒 gcc 过 67 / ftlc 过 gcc 拒 4（TIMEOUT）。67 个 rejects-valid 归因：**64 `.pushsection`（WARN/jump_label.h:290）+ 2 cmpxchg 操作数（cmpxchg-emu.c:41、llist.c:33）+ 1 `.skip`（segment.h:257）** → 全部 asm 层，0 个 C 语义层新 bug。
- **fs/ 1512 个 .c**（kernel_fs.json）：一致过 3（bcachefs/eytzinger.c、bcachefs/tests.c、smb/client/winucase.c）/ 双方失败 1455 / ftlc 拒 gcc 过 54（**46 .pushsection + 8 .skip**）/ ftlc 过 gcc 拒 0 → **非 asm 的 rejects-valid = 0**。
- 结论：kernel 线在现有 shim 下已探底 —— 所有剩余分歧都是 ftlc 未实现的 asm 指令（.pushsection/.skip/cmpxchg 操作数，均已对应既有 issue #1895 家族），C 语义层的唯一真 bug 仍是 **#1923**。再往下需要新 shim，按 PM 指示停手。

## 12. 第七轮（12-31 22:0x CST / 14:0xZ）：0.5.10 x64-linux 官方重扫 lib/439 + fs/1512
- 用官方 0.5.10（sha256 855dd1b0…）与 0.5.9 官方 **同轮同 shim 同 flags** 对照重扫（`/tmp/t1204/kernel509_lib.json`、`kernel510_lib.json`、`kernel509_fs.json`、`kernel510_fs.json`；脚本 `/tmp/t1204/kscan510.py`、`kscan510fs.py`、`kscan509fs.py`）。
- **lib/ 439 文件：0.5.9 过 51 / 0.5.10 过 51，逐文件 rc 差异 0**。0.5.10 无变化、无新回归、无新修好。
- **fs/ 1512 文件：0.5.9 过 2 / 0.5.10 过 2，逐文件 rc 差异 0**（两轮都用同一 shim4；此前第 6 轮报的 3 是旧 shim 状态，本轮同口径下为 2/2）。
- 两目录的 ftlc 拒 / gcc 过集合仍全是 asm 层（`.pushsection`/`.skip`/`cmpxchg` 操作数，归 #1895 家族），C 语义层真 bug 仍仅 #1923。
- 结论：kernel 续扫（lib+fs 共 1951 文件）在 0.5.10 上已做，数字与 0.5.9 一致，无新 issue 候选。
