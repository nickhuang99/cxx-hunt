<!-- doc-class: normative -->
# GCC bootstrap 进展（2026-12-15/16）

## GCC 16.2.0 bootstrap —— 完成 + install 成功

- build 树 `/mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap`
  - configure: `--prefix=/mnt/sda1/gccdev/gccs-install/16.2.0-bootstrap --enable-languages=c,c++,lto --disable-multilib --disable-werror --with-system-zlib --disable-nls --disable-libsanitizer ...`
  - `stage_final=stage3`；journal: `Comparing stages 2 and 3` / `Comparison successful.`
  - systemd unit `gcc-162-bootstrap`: `Result=success`, `ExecMainStatus=0`, Consumed 17h42m CPU
- **install（12-15 20:30 起，第一次 make install 失败一次）**：
  - 失败：`build/genmodes.o: relocation R_X86_64_32S ... can not be used when making a PIE object`（ld 错误，install 阶段重链 genmodes）
  - 修：在 `gcc/` 子目录 `make build/genmodes` 重链成功（179408 B，Dec 15 20:32）
  - 第二次 `make install`（unit `gcc-162-install2`）完成：`/mnt/sda1/gccdev/gccs-install/16.2.0-bootstrap/bin/g++`
- **实测**（install 产物）：
  - `g++ --version` → `g++ (GCC) 16.2.0`
  - `int main(){return 42;}` 编译运行 → rc=42 ✓
  - `#include <vector>` C++20 → rc=3 ✓
  - `libexec/gcc/x86_64-pc-linux-gnu/16.2.0/cc1plus` 存在

## GCC 14.4.0 bootstrap —— 进行中

- build 树 `/mnt/sda1/gccdev/gccs-build/14.4.0-bootstrap`（configure rc=0，参数同 16.2）
- systemd unit `gcc-144-bootstrap`，MainPID 2320116，`make -j4 > build.log`
- 等 `stage_final=stage3` + `Comparison successful` + `make install`

## GCC 15.3.0 bootstrap —— 待排（14.4 之后串行）

- `/mnt/sda1/gccdev/gccs/gcc-15.3.0` 源码在位；旧 build 树 `/mnt/sda1/gccdev/gccs-build/15.3.0` 是 disable-bootstrap 版

## GCC 16.2.0 bootstrap 的 g++ cpp23 套件（12-15 20:47）

```
cd /mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap/gcc
make check-c++ RUNTESTFLAGS="dg.exp=cpp23/*"
```

结果（g++.sum = `/mnt/sda1/gccdev/gccs-build/16.2.0-bootstrap/gcc/testsuite/g++/g++.sum`，
418928 B）：
```
# of expected passes		4943
# of expected failures		113
# of unsupported tests		19
```
**0 FAIL**（`grep -c '^FAIL:'` = 0）。`xg++ version 16.2.0 (GCC)`
—— 即 16.2.0 bootstrap 的 cc1plus 在官方 cpp23 全目录上 0 回归。

## GCC 14.4.0 bootstrap —— 完成（12-15 22:52）

- build 树 `/mnt/sda1/gccdev/gccs-build/14.4.0-bootstrap`（configure 同 16.2 参数）
- systemd unit `gcc-144-bootstrap`: Result=success, ExecMainStatus=0；22:52 退出
- `Comparing stages 2 and 3` → **Comparison successful.**；stage_final=stage3
- install（unit `gcc-144-install`，一次成功）：
  `/mnt/sda1/gccdev/gccs-install/14.4.0-bootstrap/bin/g++` → `g++ (GCC) 14.4.0`
  实测 `return 42` → rc=42；C++20 `<vector>` → rc=3
- g++ cpp23 套件：`make check-c++ RUNTESTFLAGS="dg.exp=cpp23/*"` →
  **4101 PASS / 107 XFAIL / 146 UNSUPPORTED / 0 FAIL**（g++.sum 360192 B，grep -c '^FAIL:'=0）

## GCC 15.3.0 bootstrap —— 已起跑（12-15 22:53，串行）

- build 树 `/mnt/sda1/gccdev/gccs-build/15.3.0-bootstrap`，configure rc=0
- unit `gcc-153-bootstrap` MainPID 2558784 active，make -j4 → build.log

## GCC 15.3.0 bootstrap —— 完成（12-16 01:22）

- build 树 `/mnt/sda1/gccdev/gccs-build/15.3.0-bootstrap`
- unit `gcc-153-bootstrap`: Result=success, ExecMainStatus=0；01:22 退出（8883s ≈ 2h28m）
- `Comparing stages 2 and 3` → **Comparison successful.**；stage_final=stage3
- install（unit `gcc-153-install`，一次成功）：
  `/mnt/sda1/gccdev/gccs-install/15.3.0-bootstrap/bin/g++` → `g++ (GCC) 15.3.0`
  实测 `return 42` → rc=42；C++20 `<vector>` → rc=3
- g++ cpp23 套件：**4766 PASS / 113 XFAIL / 16 UNSUPPORTED / 0 FAIL**
  （g++.sum 405744 B，grep -c '^FAIL:'=0）

## 三版本 bootstrap 汇总（全部 stage1→2→3 + Comparison successful + install + 实测）

| 版本 | build 树 | stage_final | Comparison | install g++ | `return 42` | C++20 `<vector>` | g++ cpp23（PASS/XFAIL/UNSUP/FAIL） |
|---|---|---|---|---|---|---|---|
| 16.2.0 | gccs-build/16.2.0-bootstrap | stage3 | successful | gccs-install/16.2.0-bootstrap | rc=42 | rc=3 | 4943 / 113 / 19 / **0** |
| 14.4.0 | gccs-build/14.4.0-bootstrap | stage3 | successful | gccs-install/14.4.0-bootstrap | rc=42 | rc=3 | 4101 / 107 / 146 / **0** |
| 15.3.0 | gccs-build/15.3.0-bootstrap | stage3 | successful | gccs-install/15.3.0-bootstrap | rc=42 | rc=3 | 4766 / 113 / 16 / **0** |

三套 `grep -c '^FAIL:'` 全 = 0。
