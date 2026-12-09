<!-- doc-class: memo -->
# GCC 16.2.0 搬移构建树的 check 修复（2026-12-09 实测）

对象：`/mnt/sda1/gccdev/build`（GCC 16.2.0 构建树）。src 树 `/mnt/sda1/gccdev/gcc-16.2.0`。
结论先行：**这棵树是已删目录 `/home/nick/workspace/gcc16demo` 的搬移副本**，生成文件里烤死了旧绝对路径。
gcc / g++ 两条通道只需重生成 `gcc/site.exp` 就能真跑；**libstdc++ 子树仍是阻断态**（89 个生成文件带旧前缀）。

## 0. 搬移的事实证据

```
$ ls -ld /home/nick/workspace/gcc16demo
ls: cannot access '/home/nick/workspace/gcc16demo': No such file or directory

$ grep -m1 'ac_cs_config=' /mnt/sda1/gccdev/build/config.log
  $ ../gcc-16.2.0/configure --prefix=/home/nick/workspace/gcc16demo/install \
      --enable-languages=c,c++ --disable-multilib --disable-bootstrap --disable-werror
```

即构建树当前在 `/mnt/sda1/gccdev/build`，但它的 `--prefix` 与全部生成时刻路径都指向已删的
`/home/nick/workspace/gcc16demo`。编译器本身没坏：

```
$ /mnt/sda1/gccdev/build/gcc/xgcc --version | head -1
xgcc (GCC) 16.2.0
```

## 1. 第一次冒烟失败的样子（不要把它当「套件没问题」）

直接跑：

```
$ cd /mnt/sda1/gccdev/build/gcc
$ make check-c RUNTESTFLAGS="dg.exp=20000108-1.c" TESTSUITEDIR=testsuite-smoke
```

退出码 0，但 `.sum` 是**空的汇总**：

```
WARNING: Couldn't find tool init file
...
WARNING: Couldn't find tool config file for unix, using default.
		=== gcc Summary ===
```

`# of` 一行都没有。原因不是测试挂了，是 `site.exp` 的 `srcdir` 指向不存在的目录：

```
$ grep -n '^set srcdir' /mnt/sda1/gccdev/build/gcc/site.exp
5:set srcdir "/home/nick/workspace/gcc16demo/gcc-16.2.0/gcc"      # 旧目录已删
26:set srcdir "${srcdir}/testsuite"
```

同一个旧前缀还在 `gcc/testsuite/gcc/site.exp` 与 `gcc/testsuite/g++/site.exp` 里（它们是 check 时从
`gcc/site.exp` 派生出来的，改源头即可）。

## 2. 修复：重生成 gcc/site.exp（实测有效）

```
$ mv /mnt/sda1/gccdev/build/gcc/site.exp /tmp/site.exp.stale-16.2      # 先移走陈旧件
$ make -C /mnt/sda1/gccdev/build/gcc site.exp
Making a new config file...
echo "set tmpdir /mnt/sda1/gccdev/build/gcc/testsuite" >> ./site.tmp

$ grep -nE '^set (srcdir|target_alias)' /mnt/sda1/gccdev/build/gcc/site.exp
5:set srcdir "/mnt/sda1/gccdev/gcc-16.2.0/gcc"
9:set target_alias x86_64-pc-linux-gnu
26:set srcdir "${srcdir}/testsuite"
```

要点：`gcc/site.exp` 是 `make site.exp` 的产物，删掉即由 `Makefile` 按**当前** `srcdir` 重新生成；
不要手写 sed 替换绝对路径（`objdir`/`target_alias`/`tmpdir` 也在里面，手改易漏）。

## 3. 修复后两条冒烟：PASS + 版本行（本轮实测）

```
$ cd /mnt/sda1/gccdev/build/gcc
$ make check-c RUNTESTFLAGS="dg.exp=20000108-1.c" TESTSUITEDIR=testsuite-smoke2
$ grep -E '^# of|version 16' testsuite-smoke2/gcc/gcc.sum
# of expected passes		2
/mnt/sda1/gccdev/build/gcc/xgcc  version 16.2.0 (GCC)

$ make check-c++ RUNTESTFLAGS="dg.exp=20090107-1.C" TESTSUITEDIR=testsuite-smoke3
$ grep -E '^# of|version 16' testsuite-smoke3/g++/g++.sum
# of expected passes		6
/mnt/sda1/gccdev/build/gcc/xg++  version 16.2.0 (GCC)
```

版本行才是价值所在：它证明跑的是**构建树的 xgcc**（`/mnt/sda1/gccdev/build/gcc/xgcc`），
不是 PATH 里的系统 gcc 11.4.0。

## 4. libstdc++ 仍是阻断态（如实记录，未修）

```
$ make check-target-libstdc++-v3 RUNTESTFLAGS="conformance.exp=1.cc"
make[2]: *** No rule to make target \
  '/home/nick/workspace/gcc16demo/gcc-16.2.0/libstdc++-v3/include/bits/algorithmfwd.h', \
  needed by 'stamp-bits'.  Stop.
make[2]: Leaving directory '/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3/include'
make[1]: *** [Makefile:580: check-recursive] Error 1
make[1]: Leaving directory '/mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3'
make: *** [Makefile:14238: check-target-libstdc++-v3] Error 2
```

带旧前缀的生成文件（不是源码）：

```
$ grep -rl gcc16demo /mnt/sda1/gccdev/build/x86_64-pc-linux-gnu/libstdc++-v3 | wc -l
89
```

关键几处：

- `include/Makefile`：`AR = ar --plugin ... --plugin /home/nick/workspace/gcc16demo/build/./gcc/liblto_plugin.so`、
  `AS = /home/nick/workspace/gcc16demo/build/./gcc/as`
- `testsuite/site.exp`：`set baseline_dir "/home/nick/workspace/gcc16demo/gcc-16.2.0/libstdc++-v3/config/abi/..."`、
  `set TEST_GCC_EXEC_PREFIX "/home/nick/workspace/gcc16demo/install/lib/gcc/"`
- `config.status`：`srcdir='../../../gcc-16.2.0/libstdc++-v3'` —— 这个相对路径在旧位置解析到
  `/home/nick/workspace/gcc16demo/build/../../../gcc-16.2.0`，搬到 `/mnt/sda1/gccdev/build` 后
  解析成 `/mnt/sda1/gccdev/build/gcc-16.2.0`（不存在）。
- 另有 `.gch` 预编译头与若干 `.o` 二进制里带旧路径字符串（grep 命中属正常，不是必须重编的理由）。

修法（下一轮任务执行，本轮不动手）：在该子树重跑 configure —— 删掉
`x86_64-pc-linux-gnu/libstdc++-v3/config.status` 与 `include/Makefile` 等生成件后，
`make -C /mnt/sda1/gccdev/build configure-target-libstdc++-v3`，或在该目录用 `./config.status --recheck`；
目标是让 `site.exp` 的 `srcdir` / `baseline_dir` / `TEST_GCC_EXEC_PREFIX` 全部指向
`/mnt/sda1/gccdev/gcc-16.2.0` 与 `/mnt/sda1/gccdev/install`。之后用
`RUNTESTFLAGS="conformance.exp=1.cc"` 冒烟，拿到 PASS 行再投全量。

## 5. 陈旧 .sum 必须先移走（半截/别处结果）

树里存着**旧目录**跑出来的两份 .sum（`gcc16demo` 时期的，不是本轮结果）：

| 文件 | mtime | `# of` |
|---|---|---|
| `gcc/testsuite/gcc/gcc.sum` | 2026-12-05 06:11:52 | expected passes 42178 / expected failures 585 / unsupported 180 |
| `gcc/testsuite/g++/g++.sum` | 2026-12-05 08:30:17 | expected passes 162837 / expected failures 978 / unsupported 780 |

它们的版本行仍写旧路径：

```
/home/nick/workspace/gcc16demo/build/gcc/xgcc  version 16.2.0 (GCC)
```

`x86_64-pc-linux-gnu/libstdc++-v3/testsuite/libstdc++.sum`（201 字节）只有表头、无任何 `# of`，
`libstdc++.log` 末行 `runtest completed at Sat Dec  5 08:30:18 2026` —— 那是 libstdc++ 从来就没跑起来过的
残留（当时也是旧路径下的空汇总），不能当结果引用。

投全量前必须把这三份连同 `.log` 移出构建树留档，否则「收口判据」会被陈旧文件骗过。

## 6. 脱离 session 与预算

```
$ loginctl show-user nick -p Linger    # 修复前
Linger=no
$ loginctl enable-linger nick
$ loginctl show-user nick -p Linger    # 修复后（本轮实测）
Linger=yes
```

量级：GCC 15.3.0 实测全量 **22759 秒（6h19m）**，GCC 14.4.0 `-j4` 实测 **926 PASS/min**。
单 session 60 分钟拿不到收口 ⇒ 起跑与读回必须是两个任务。
串行三件套（`-j4` 只是单层并行度，不叠加），`systemd-run --user --unit=gopi-gcc16-check` 起跑。
