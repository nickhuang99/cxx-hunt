<!-- doc-class: normative -->
# 12-17 DejaGnu 子目录回归：GCC 16.2.0 bootstrap（非 cpp23）

**口径**：对 `/mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap` 的 xg++ 16.2.0（bootstrap 产物）跑
`make check-c++`，用 `RUNTESTFLAGS="dg.exp=<子目录>/*"` 只跑 g++.dg 下指定子目录
（12-15 已跑过 cpp23 = 245 文件/4766 PASS/0 FAIL，故今天换别的子目录，不重复）。

## 子目录 1：g++.dg/concepts（147 文件）

```
cd /mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap/gcc
make check-c++ RUNTESTFLAGS="dg.exp=concepts/*"
```

实测（12-16 06:49）：
```
=== g++ Summary ===
# of expected passes		1215
# of unsupported tests		32
```
- `grep -c '^FAIL:' g++.sum` = 0；`grep -c '^PASS:'` = 1215
- `concepts` 在 .sum 中出现 1247 行
- 判读：**concepts/ 全子目录 0 FAIL**（1215 PASS / 32 UNSUPPORTED）。

## 子目录 2：g++.dg/template

```
cd /mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap/gcc
make check-c++ RUNTESTFLAGS="dg.exp=template/*"
```

实测（06:49 起，约 5 分钟跑完）：
```
=== g++ Summary ===
# of expected passes		9823
# of expected failures		23
# of unsupported tests		2
```
- `grep -c '^FAIL:'` = 0；PASS 9823 / XFAIL 23 / UNSUPPORTED 2
- 判读：**template/ 全子目录 0 FAIL**。

## 汇总

| 子目录 | 文件数 | PASS | XFAIL | UNSUPPORTED | FAIL |
|---|---|---|---|---|---|
| g++.dg/cpp23（12-15 已跑） | 245 | 4766 | 113 | 16 | 0 |
| g++.dg/concepts（今天） | 147 | 1215 | — | 32 | 0 |
| g++.dg/template（今天） | — | 9823 | 23 | 2 | 0 |

**三个子目录共 0 FAIL**。
