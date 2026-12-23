<!-- doc-class: normative -->
# 12-23 笔记 05：GCC 11.4.0 bootstrap 顶层全量 check 结果（跨夜收口，3h37m）

- 树：`/mnt/sda1/gccdev/gccs-build/11.4.0-bootstrap`（3-stage bootstrap，`Comparison successful`，见 04 笔记）
- 命令：unit `gopi-gcc114-bootstrap-check`，`LD_LIBRARY_PATH=/mnt/sda1/gccdev/gccs-install/11.4.0-bootstrap/lib64 make -j4 -k check`
- 起止：START 2026-12-23T10:17:14 CST → END 13:54:24 CST，**rc=0**，墙钟 3h37m

## 一、三份（+三套运行时）`.sum` 汇总行原样
```
gcc/testsuite/gcc/gcc.sum
# of expected passes		160174
# of unexpected failures	95
# of unexpected successes	36
# of expected failures		938
# of unsupported tests		2180

gcc/testsuite/g++/g++.sum
# of expected passes		204296
# of unexpected failures	5
# of expected failures		1101
# of unsupported tests		9105

x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum
# of expected passes		15800
# of unexpected failures	7
# of expected failures		127
# of unsupported tests		348

libgomp.sum: # of expected passes 2919 / # of expected failures 4 / # of unsupported tests 308
libitm.sum:  # of expected passes 44   / # of expected failures 3 / # of unsupported tests 1
libatomic.sum: # of expected passes 54
```
三份 .sum 的 UNRESOLVED 计数均为 0。

## 二、FAIL 逐类（共 95+5+7 = 107）
### gcc.sum 95 = 87 guality + 8 analyzer
- **guality 87**：与 14.4(91)/15.3(85)/16.2(73) 同类（gcc.dg/guality，调试信息质量，`<optimized out>`），历史已定性环境性。
- **analyzer 8（新面类，14.4/15.3/16.2 均为 0 条）**：`gcc.dg/analyzer/{analyzer-verbosity-2a, analyzer-verbosity-3a, edges-1, file-1, file-2, file-paths-1, file-pr58237, pr99716-1}`，全部 `(test for excess errors)`，实测内容为多出来的 `-Wanalyzer-malloc-leak` / `-Wanalyzer-double-free` / `-Wanalyzer-null-dereference` 警告。**实测：系统 /usr/bin/gcc-11 与 bootstrap 树的 xgcc 对 edges-1.c 都输出 6 条 warning（逐字一致），而 11.4 的 dg-expected 未覆盖该输出** → 属 11.4 测试期望与 11.4 实际行为不一致（或被 14+ 修掉的 analyzer 行为漂移）；**不是 bootstrap 引入的差异**（两者行为一致）。是否上游缺陷需另判，本笔记不下合格结论。

### g++.sum 5 = 4 gcov-pytest + 1 guality
- **4 gcov-pytest（新面类）**：`g++.dg/gcov/gcov-17.C`（test_basic/test_line）与 `g++.dg/gcov/pr98273.C`（test_basic/test_line），日志显示 pytest ERROR `KeyError: 'GCOV_PATH'` → `FileNotFoundError: 'gcov-17.C.gcov.json.gz'`。
  - **根因（实测）**：11.4 的 `gcc/testsuite/g++.dg/gcov/gcov.py` 用 `GCOV_PATH + '.gcov.json.gz'` 拼文件名，但 11.4 的 gcov 生成的是 `gcov-17.gcov.json.gz`（无 `.C`）；14.4 起该 helper 改为去扩展名再拼 `.gcov.json.gz`（`diff gcc-11.4.0/…/gcov.py gcc-14.4.0/…/gcov.py` 见 8c8 行）。我把 `gcov-17.gcov.json.gz` 复制成 `gcov-17.C.gcov.json.gz`、设 `GCOV_PATH=gcov-17.C` 跑 pytest → **2/2 PASSED**（pr98273 同样 2/2 PASSED）。→ 属 11.4 测试脚本命名 bug，非编译/运行期缺陷（未自行判合格，供 PM 定）。
- **guality 1**：`g++.dg/guality/pr55665.C -O2 -flto … line 23 p == 40` — 与 14.4/15.3/16.2 逐字相同的那 1 条。

### libstdc++.sum 7（新面类，14.4/15.3/16.2 均 0 FAIL）
`22_locale/time_get/get_time/{char/2, char/wrapped_env, char/wrapped_locale, wchar_t/2, wchar_t/wrapped_env, wchar_t/wrapped_locale}.cc` 与 `22_locale/numpunct/members/char/3.cc`，均 execution test，断言失败（如 numpunct `Assertion 'g == ""' failed`、time_get `errorstate == ios_base::eofbit`）。**实测：把 numpunct 用例用系统 g++-11 直接编译运行 → 同样 abort rc=134 同一断言** → 与 11.4 行为/本机 glibc locale 有关（glibc nl_NL 的 grouping 现已非空），非 bootstrap 构建引入。

## 三、对照口径（如实标注）
- 本机**无系统 g++-11.4.0 的 .sum 基线**（系统包从未跑过 DejaGnu）。对照用的是 14.4/15.3/16.2 bootstrap 树的 FAIL 类（其 gcc/g++ 的 guality 环境性失败已定性；libstdc++ 0 FAIL）。
- 与 14.4/15.3/16.2 相比，11.4 多出 **3 类新面 FAIL**：analyzer 8、gcov-pytest 4、libstdc++ locale 7。三类我都做了最小实测（见上）并发现"系统 gcc-11 / 系统 g++-11 复现同样行为"或"测试脚本自身命名 bug"，但因 PM 要求不自行判合格与否，**只标记、等 PM 定**。

## 四、证据文件
- `evidence/gcc114-summary.txt`（六份 .sum 的 # of 行）
- `evidence/gcc114-gcc-fails.txt`（95 行）/ `gcc114-gxx-fails.txt`（5）/ `gcc114-libstdcxx-fails.txt`（7）
