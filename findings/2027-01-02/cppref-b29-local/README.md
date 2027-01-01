# batch29 本地备（cppref 被 block 期间只备不提交）

8 个候选页（全部来自只读扫描 EMPTY 占位页），`matrix.tsv` = 8 编译器矩阵实测（-fsyntax-only；gcc16_run 为运行 rc）：

| # | 页 | std | gcc11 | gcc12 | gcc16 | clang13 | clang14 | clang15 | clang16 | clang17 | clang22 | 可提 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| ex01 | cpp/error/error_code/category | c++23 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | ✔ |
| ex02 | cpp/error/error_code/clear | c++23 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | ✔ |
| ex03 | cpp/error/error_code/message | c++23 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | ✔ |
| ex04 | cpp/error/error_code/operator_bool | c++23 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | ✔ |
| ex05 | cpp/error/error_code/value | c++23 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | ✔ |
| ex06 | cpp/atomic/atomic/fetch_fmaximum | c++26 | 1 | 1 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | ✘ 仅 gcc16 |
| ex07 | cpp/atomic/atomic/fetch_fminimum | c++26 | 1 | 1 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | ✘ 仅 gcc16 |
| ex08 | cpp/atomic/atomic/fetch_fminimum_num | c++26 | 1 | 1 | 0 | 1 | 1 | 1 | 1 | 1 | 1 | ✘ 仅 gcc16 |

- 5/8 过全矩阵（error_code 五页）→ 解封后可提；
- 3 个 atomic fetch_fmax/fmin 是 C++26 特性（P0493R5），libstdc++ 16.2 才有，clang11..22 均无 → 留待日后或不用（不能过矩阵闸）。
- 未做任何 cppref 写入（block 期间）。
