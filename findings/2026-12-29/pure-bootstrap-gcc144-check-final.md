# GCC 14.4.0 纯 bootstrap + make -k check 最终结果（2026-12-29，/mnt/sda2 新树）

## 构建（已完成）
- configure 06:02:54 rc=0（--enable-bootstrap 默认，无 --disable-bootstrap、无 -isystem c++/11）
- `make -j3` 06:03:00 → 08:33:17（**2h30m17s**），BUILD_RC=0
- stage1→stage2→stage3；`stage_current`=`stage_final`=stage3；**Comparing stages 2 and 3 → Comparison successful**（build.log 行 18284-18285）
- `make install` 09:46:21 → 09:46:49 rc=0；prefix `/mnt/sda2/clangdev/gccdev-bootstrap/install/gcc-14.4.0`；`g++ (GCC) 14.4.0`
- 日志：`/mnt/sda2/clangdev/gccdev-bootstrap/log/gcc-14.4.0-build.log`

## check（已完成）
- unit `gopi-pure-gcc144-check` MainPID 1735257，09:4x → **16:07:17**（CHECK_RC=0，Result=success，ActiveState=inactive）
- `make -j3 -k check`，日志 `/mnt/sda2/clangdev/gccdev-bootstrap/log/gcc-14.4.0-check.log`

### 三份 .sum（原样汇总行）
| 套件 | expected passes | unexpected failures | expected failures | unsupported | unexpected successes | unresolved |
|---|---|---|---|---|---|---|
| gcc.sum | **197989** | **91** | 1524 | 2722 | 17 | 0 |
| g++.sum | **259420** | **1** | 2801 | 11244 | 0 | 0 |
| libstdc++.sum | **19562** | **0** | 127 | 385 | 0 | 0 |

（grep 独立复核：gcc FAIL=91 / g++ FAIL=1 / libstdc++ FAIL=0；UNRESOLVED 三份全 0）

### 91 个 gcc FAIL 分类（全部 guality 调试信息类，逐条可查）
- pr36728-2.c 28 / sra-1.c 16 / pr54519-3.c 8 / pr54519-1.c 8 / pr59776.c 6 / pr36728-4.c 4 / vla-1.c 3 / pr54693-2.c 3 / pr90074.c 2 / pr54519-5.c 2（其余零散）—— **100% 为 `gcc.dg/guality/*`**（各优化档 -O2/-O3/-Os/-flto 下 gdb 读不到变量，`<optimized out>`），非语义回归
- 唯一 g++ FAIL：`g++.dg/guality/pr55665.C -O2 -flto -fno-use-linker-plugin -flto-partition=none line 23 p == 40` —— 与 14.4/15.3/16.2 三棵树逐字同族（guality 环境性）
- **与 12-15 同树 14.4 disable-bootstrap 的 91/1 集合一致 → 新 FAIL = 0**

## 自验（PM 16:30 知会要求：最纯 bootstrap 的 g++ 14.4.0 编 cppref 例子）
- `g++ -std=c++20 t2.cpp`（std::ranges::sort + vector + iostream）编译通过、运行 `123`
- 运行时坑：新 libstdc++ 3.4.32 未进系统路径 → `/tmp/t2: version GLIBCXX_3.4.32 not found`；设 `LD_LIBRARY_PATH=/mnt/sda2/clangdev/gccdev-bootstrap/install/gcc-14.4.0/lib64` 后 rc=0 —— 已知 GCC install 目录 relocatable/运行期需 LD_LIBRARY_PATH，非构建缺陷
- `-std=c++23 -fsyntax-only` rc=0
