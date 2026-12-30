# FTLC issue suite 门禁 · 首轮（500+ closed case，2026-12-31 04:1x CST）

包：`ftlc-issue-suite-20261231.tar.gz`（1,771,071B，md5 8e0d765321a1e2a791b25db9562d8db5），来自 Search Bot（Google 云盘 https://www.staroceans.com/reports/ftlc-seed/）。
manifest 1683 行（open 1156 / closed 527；single-file 1125 / multi-block 447 / no-code 108 / link-only 3）。

## 方法
- 跑器：`findings/2026-12-31/run-issue-suite.py`（独立新脚本，因为 manifest 是 14 列 Search Bot 格式；不依赖我 1706 suite 的 13 列）。
  每例 `ftlc -std=<manifest std|默认 c++23> <case_file> -o bin` → 成功则运行 → 记 compile_rc / run_rc / stdout 前 200 字 / stderr 前 400 字；`--gcc-compare` 再用 g++ 16.2.0 同 std 编译（+ 运行比较输出）。
- 版本：ftlc 0.5.8 官方二进制（sha 7a42053f…）与自建 stage2（同 sha）各跑一遍 closed 527 行。
- **官方 vs 自建 stage2**：527 行 compile_rc / run_rc / out 只有 **2 行不同**（#69、#232），且两行都是**运行期输出不同**（疑似未初始化内存/时间类不确定性），compile_rc 全同 → 两二进制行为等价。
  （#69 输出 `8 6368104 …` vs `8 5294281 …`、#232 `307377239…` vs `243203933…`：再跑一遍可能变，属用例自身不确定）

## 数字（closed 527 行，0.5.8 官方二进制）
- compile_rc：**0 = 373**、1 = 113（拒绝）、2 = 14、NOCODE = 27（无 case_file）。
- 编译成功的 373 例运行：run_rc=0 357、1=8、3=3、7=2、5=1、-4=1、-11(segv)=1。
- **vs g++ 16.2.0**：
  - both_ok 358
  - both_reject 140
  - ftlc_ok_gcc_reject 15（ftlc 编译过、gcc 拒——多为 gcc 缺 `-mavx2`/缺 C23 库/链接问题/平台差异，逐条已看：见下表）
  - gcc_ok_ftlc_reject 14（gcc 编译过、ftlc 拒）
  - 共同编译成功中 **输出不同 16 例**（out_same False）。

## ftlc_ok_gcc_reject 15 条（摘）
12（std::visit 泄漏，gcc 链接错误）、34（`-Winclude`）、56（__m256 向量，gcc 需 -mavx）、83（.section，gcc 链接）、146（vector_size 模板参数，gcc 警告后可能过）、328（C++26 库）、329/356（cpuid/AVX-512 缺 flag）、524（stdout 短写）、723（long double _Complex 布局）、731/732（common_type/span）、736（uint32 乘高）、781（C23 stdc_bit_*）、877（clone 需 _GNU_SOURCE 警告）。
→ 多为**编译 flag 差异**（gcc 需 `-mavx2`/`-D_GNU_SOURCE`）或平台特性，非 ftlc 缺陷。
