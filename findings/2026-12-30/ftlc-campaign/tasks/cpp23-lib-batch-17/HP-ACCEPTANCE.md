# HP 验收 · cpp23-lib-batch-17（task 01a2c644-674a-76a0-86fe-0a9bfba6062e，C++23 utility+memory 20 成员）

- 20 成员：13 支持 + 7 DIFF（全部归 known，**0 新 issue**）
- DIFF 定性（HP 亲测 0.5.5 / 0.5.6 / gcc 16.2；gcc 需 `-lstdc++exp`）：
  1. basic-stacktrace-operator-cmp / stacktrace-entry-operator-cmp → **known #1239**（ftlc `stacktrace::current()` 空 stub：`size_ge1=0`、`cur_eq=1`、`cur_empty_ne=0`；gcc `size_ge1=1`、`cur_eq=0`、`cur_empty_ne=1`；0.5.5=0.5.6 同）——实测复现
  2. basic-stacktrace-formatter / stacktrace-entry-formatter → **known #1251**（`std::format("{}", st)` ftlc cc=1 `incomplete type std::tuple_size<stacktrace_entry>`；gcc 0.5.6 同报错）——注意 gcc 16.2 编译需 `-lstdc++exp` 否则链接失败，worker 的 cmd.txt 已带
  3. optional-and-then/transform/or-else 三个负例 → **known #1048**（ftlc 负例 cc=0 打 42 而 gcc=1；or_else 负例 ftlc=1 而 gcc=0；正例三方 md5 一致 9252495c / 2dce795a / e829aba8）
- 结论：worker 交付真实；0 新 issue。
