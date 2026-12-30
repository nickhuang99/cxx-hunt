# HP 验收 · cpp11-lib-batch-08（task 01a2c61a-c2bc-7d94-ac10-2c2487e5765f，C++11 numeric math 20 成员）

- 20 成员：17 支持 + 3 DIFF（0 新 issue）
- HP 亲测（-std=c++11 -O0，0.5.5 / 0.5.6 stage1）：math-errhandling/repro_min 输出两版相同 `math_errhandling=2`、log(-1) errno==EDOM:0、exp(1000) errno==ERANGE:0、log10(0) errno==ERANGE:1
  - 判定 **非 bug**：math_errhandling=2 即只声明 MATH_ERREXCEPT，不承诺 errno，自洽；docs/differences.md:57 明确写出设计（flags 报告错误，少数亦设 errno）。docs 列的表与实测差异不构成缺陷 → 不提交
  - 9 fmax / 10 fmin 的 ±0 符号：cppreference 明确 sign-of-zero implementation-defined（不要求对零符号敏感）→ documented divergence，不提交
- 查重（API 现查）：math_errhandling→0；fmax fmin zero→0；errno math→3 无关
- 结论：worker 交付真实；0 新 issue；3 DIFF 全部定性为设计/实现自定，不提交。
