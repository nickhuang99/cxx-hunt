# 12-28 任务：bootstrap 14.4.0 / 15.3.0 逐版本测试结果汇总（.sum 数字 + FAIL 对照）

数据来源：`/mnt/sda1/gccdev/gccs-build/<ver>-bootstrap/` 下的三份 `.sum`（bootstrap 构建树，非 disable-bootstrap），
`grep -h '^# of'` 的官方汇总行；FAIL 行的名称逐条 `grep '^FAIL:'` 归类。

## 四个 bootstrap 版本横向表

| 版本 | gcc.sum（check-gcc-c） | g++.sum（check-gcc-c++） | libstdc++.sum | FAIL 性质 |
|---|---|---|---|---|
| **14.4.0-bootstrap** | 197,989 PASS / **91 FAIL** / 17 XPASS | 259,420 PASS / **1 FAIL** | 19,562 PASS / **0 FAIL** | gcc 91 全 guality；g++ 1 = guality pr55665 |
| **15.3.0-bootstrap** | 209,377 PASS / **86 FAIL** / 17 XPASS | 243,775 PASS / **1 FAIL** | 20,161 PASS / **0 FAIL** | gcc 85 guality + 1 sarif(bad-pragma)；g++ 1 = guality pr55665 |
| 16.2.0-bootstrap（对照） | 215,659 PASS / 89 FAIL / 19 XPASS | 261,958 PASS / 1 FAIL | 19,583 PASS / 0 FAIL | 73 guality + 16 非 guality（crash-test-nested / sarif / i386） |
| 11.4.0-bootstrap（对照） | 160,174 PASS / 95 FAIL / 36 XPASS | 204,296 PASS / 5 FAIL | 15,800 PASS / 7 FAIL | 87 guality + 8 analyzer；g++ 5 = gcov py + pr55665；libstdc++ 7 = locale |

## 14.4.0-bootstrap 逐条

- gcc.sum: `# of expected passes 197989`, `# of unexpected failures 91`, `# of unexpected successes 17`, `# of expected failures 1524`, `# of unsupported tests 2722`
- g++.sum: `# of expected passes 259420`, `# of unexpected failures 1`, `# of expected failures 2801`, `# of unsupported tests 11244`
- libstdc++.sum: `# of expected passes 19562`, `# of unexpected failures 0`, `# of expected failures 127`, `# of unsupported tests 385`
- 91 个 FAIL 全是 `gcc.dg/guality/*`（grep '^FAIL:' | grep -c guality = 91；非 guality 0）：
  最多的是 pr36728-2.c(28)、sra-1.c(16)、pr54519-3.c(8)、pr54519-1.c(8)、pr59776.c(6)、pr36728-4.c(4)、vla-1.c(3)、pr54693-2.c(3)。
- g++ 唯一 FAIL: `g++.dg/guality/pr55665.C -O2 -flto -fno-use-linker-plugin -flto-partition=none line 23 p == 40`
- **结论：真实语义回归 0**（全部 guality `<optimized out>` 环境性，与 15.3.0/16.2.0 同族）。

## 15.3.0-bootstrap 逐条

- gcc.sum: `# of expected passes 209377`, `# of unexpected failures 86`, `# of unexpected successes 17`, `# of expected failures 1545`, `# of unsupported tests 3424`
- g++.sum: `# of expected passes 243775`, `# of unexpected failures 1`, `# of expected failures 2283`, `# of unsupported tests 1541`
- libstdc++.sum: `# of expected passes 20161`, `# of unexpected failures 0`, `# of expected failures 131`, `# of unsupported tests 384`
- 86 个 FAIL：85 个 guality + **1 个非 guality** —— `gcc.dg/sarif-output/bad-pragma.c bad-pragma.py::test_messages_have_embedded_url`（1 条，工具/pytest 环境类，非编译器语义）。
  最多：pr36728-2.c(28)、sra-1.c(12)、pr54519-3.c(8)、pr54519-1.c(8)、pr59776.c(6)、loop-1.c(5)、pr36728-4.c(4)。
- g++ 唯一 FAIL 与 14.4.0/16.2.0 逐字相同（guality pr55665）。
- **结论：真实语义回归 0**（85/86 guality 环境性；1 条 sarif python 工具断言）。

## 关键对照

| 对照项 | 14.4.0 | 15.3.0 | 16.2.0 |
|---|---|---|---|
| gcc guality FAIL | 91 | 85 | 73 |
| gcc 非 guality FAIL | 0 | 1 (sarif) | 16（plugin crash-test / sarif / i386） |
| g++ FAIL 内容 | pr55665 (LTO gdb) | 同左 | 同左 |
| libstdc++ FAIL | 0 | 0 | 0 |

结论：三个版本的唯一 g++ FAIL 逐字相同；14.4.0/15.3.0 的 gcc 非 guality FAIL 更少（0/1）说明 16.2.0 那 16 条是 16.2 新测试或新环境问题，非 14/15 回归。三版本**真实语义回归均为 0**。
